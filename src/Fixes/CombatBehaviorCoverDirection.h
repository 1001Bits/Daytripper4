#pragma once

#include "PCH.h"


namespace CombatBehaviorCoverDirection
{
    void Install();
    void OnUpdate();          // Call periodically to repair byte corruption
    void EnableWatchpoint();  // Set DR0 hardware breakpoint to catch writer
    void DebugDump();         // Dump bytes around target to log
}
