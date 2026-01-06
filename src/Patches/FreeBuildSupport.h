#pragma once

#include "PCH.h"


namespace FreeBuildSupport
{
    RE::BGSDefaultObject& GetWorkshopAllowFreeBuild_DO();
    bool FreeBuild();
    void InstallHook();

    inline void Install()
    {
        if (!REL::Module::IsVR())
            return;

        InstallHook();

        logger::info("Installed FreeBuildSupport patch");
    }
}
