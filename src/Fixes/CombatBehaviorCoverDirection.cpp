#include "PCH.h"

#include <Windows.h>
#include <TlHelp32.h>

#include "CombatBehaviorCoverDirection.h"
#include "Settings.h"

using namespace std;
using namespace RE;
using namespace REL;


namespace CombatBehaviorCoverDirection
{
    // XXX Status: unchecked
    // Fixes runtime corruption of instruction at function+0xDB
    // Original: 48 8b 5c 24 58 = MOV RBX, [RSP+0x58]  
    // Corrupted: FE 8b 5c 24 58 = dec byte ptr [rbx+0x4858245C] -> crash when rbx=0
    // Something at runtime corrupts the first byte from 0x48 to 0xFE
    // We force-write 0x48 and optionally set a hardware watchpoint to catch the corruptor

    static uintptr_t g_corruptibleAddr = 0;
    static bool g_watchpointSet = false;

    // Dump bytes around the target address for forensic analysis
    static void DumpMemoryRegion()
    {
        if (!g_corruptibleAddr) return;
        
        uint8_t* base = reinterpret_cast<uint8_t*>(g_corruptibleAddr - 4);
        logger::info("CombatBehaviorCoverDirection: Memory dump at {:X}:", g_corruptibleAddr);
        logger::info("  -4: {:02X} {:02X} {:02X} {:02X} [{:02X}] {:02X} {:02X} {:02X} {:02X} {:02X}",
                     base[0], base[1], base[2], base[3], 
                     base[4],  // This is the target byte
                     base[5], base[6], base[7], base[8], base[9]);
    }

    // Set hardware write watchpoint using x86 debug registers on ALL threads
    static bool SetWriteWatchpointAllThreads(uintptr_t addr)
    {
        DWORD currentPid = GetCurrentProcessId();
        HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
        if (snapshot == INVALID_HANDLE_VALUE) {
            logger::warn("CombatBehaviorCoverDirection: CreateToolhelp32Snapshot failed");
            return false;
        }

        THREADENTRY32 te32 = {};
        te32.dwSize = sizeof(te32);
        
        int count = 0;
        if (Thread32First(snapshot, &te32)) {
            do {
                if (te32.th32OwnerProcessID == currentPid) {
                    HANDLE hThread = OpenThread(THREAD_GET_CONTEXT | THREAD_SET_CONTEXT | THREAD_SUSPEND_RESUME, FALSE, te32.th32ThreadID);
                    if (hThread) {
                        SuspendThread(hThread);
                        
                        CONTEXT ctx = {};
                        ctx.ContextFlags = CONTEXT_DEBUG_REGISTERS;
                        
                        if (GetThreadContext(hThread, &ctx)) {
                            ctx.Dr0 = addr;
                            ctx.Dr7 = (ctx.Dr7 & ~0x000F0003ULL) | 0x00010001ULL;
                            SetThreadContext(hThread, &ctx);
                            count++;
                        }
                        
                        ResumeThread(hThread);
                        CloseHandle(hThread);
                    }
                }
            } while (Thread32Next(snapshot, &te32));
        }
        
        CloseHandle(snapshot);
        logger::info("CombatBehaviorCoverDirection: Hardware watchpoint set on {} threads", count);
        return count > 0;
    }

    static void RepairCorruptedByte()
    {
        if (g_corruptibleAddr) {
            uint8_t* pByte = reinterpret_cast<uint8_t*>(g_corruptibleAddr);
            if (*pByte != 0x48) {
                logger::debug("CombatBehaviorCoverDirection: Repaired corruption (0x{:02X}->0x48)", *pByte);
                REL::safe_write(g_corruptibleAddr, static_cast<uint8_t>(0x48));
            }
        }
    }

    void Install()
    {
        // VR address 0x1244610, corruption at offset 0xDB
        g_corruptibleAddr = Offset(0x1244610).address() + 0xDB;
        
        // Initial repair
        RepairCorruptedByte();
        
        logger::info("Installed CombatBehaviorCoverDirection fix");
    }

    void OnUpdate()
    {
        RepairCorruptedByte();
    }
    
    void EnableWatchpoint()
    {
        if (!g_watchpointSet && g_corruptibleAddr) {
            g_watchpointSet = SetWriteWatchpointAllThreads(g_corruptibleAddr);
        }
    }
    
    void DebugDump()
    {
        DumpMemoryRegion();
    }
}
