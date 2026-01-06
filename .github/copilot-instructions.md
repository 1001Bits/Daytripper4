# Daytripper4 - Copilot Instructions

F4SE plugin providing engine fixes and patches for Fallout 4 VR. Built using CommonLibF4 (VR-enabled fork).

## Architecture

### Module Organization
- **Fixes/** - Runtime bug fixes (mostly VR-specific), e.g., `ProjectileDownwardAiming`, `BookMenuText`
- **Patches/** - Game behavior modifications, e.g., `SmallFileLoader/`, `CreationClubSupport`
- **Warnings/** - Diagnostic warnings, e.g., `ReferenceHandleCap`

Each module follows a consistent pattern:
1. Header + implementation pair (`ModuleName.h`, `ModuleName.cpp`)
2. Exposes `Install()` function called from parent aggregator
3. Aggregators in `Fixes.cpp`, `Patches.cpp`, `Warnings.cpp` check settings before calling `Install()`

### Hook Installation Pattern
All hooks use Xbyak for x86-64 code generation. See [PatchLib.cpp](src/PatchLib.cpp) for the `InstallPatch()` helper:

```cpp
namespace MyHook {
    static const uintptr_t target = RelocationID(flat_id, ng_id, vr_id).address();
    static const auto patch_begin = target + VariantOffset(flat_off, ng_off, vr_off).offset();
    static const auto patch_end = target + VariantOffset(...).offset();

    struct Patch : Xbyak::CodeGenerator {
        Patch() {
            // Assembly code here
            mov(rax, reinterpret_cast<uintptr_t>(MyCallbackFunction));
            call(rax);
            mov(rcx, patch_end);
            jmp(rcx);
        }
    };

    inline bool InstallHook() {
        Patch p;
        return InstallPatch(p, patch_begin, patch_end);
    }
}
```

### Address Library Integration
- Uses `RelocationID(flat, ng, vr)` for runtime-dependent addresses
- Uses `VariantOffset(flat, ng, vr)` for offsets within functions
- `Module::IsVR()` / `Module::IsNG()` for version branching

## Configuration System
Settings defined in [Settings.h](src/Settings.h) using `MAKE_SETTING` macro. Loaded from `Data/F4SE/Plugins/Daytripper4.toml`. Pattern:
```cpp
MAKE_SETTING(bSetting, "Group", SettingName, defaultValue);
```

## Build Commands
```bash
# Configure (VS2022)
cmake --preset vs2022-windows-vcpkg

# Build
cmake --build build --config Release
```

Requires `external/CommonLibF4` and `external/vcpkg` cloned from respective GitHub repos.

## Key Conventions
- Use `PCH.h` as precompiled header (includes F4SE, RE, spdlog, toml++)
- Namespace `using namespace REL;` for relocation utilities
- Use `logger::debug/info/warn/critical` for logging (spdlog via F4SE)
- VR-specific code gates: `if (Module::IsVR() && *Settings::Feature)`
- Mark hook status with `// XXX Status: verified|unchecked`
