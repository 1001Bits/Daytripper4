#pragma once

#include "PCH.h"


/*
** TESDataHandler data model
**
**
**
**
**
**
*/


namespace SmallFileLoader
{
    extern RE::TESDataHandler** g_pDataHandler;
    RE::TESDataHandler* GetDataHandler();

    void ConstructSmallFiles(RE::TESDataHandler* a_pDataHandler);
    void DestructSmallFiles(RE::TESDataHandler* a_pDataHandler);
    void CleanUpNormalFiles(RE::TESDataHandler* a_pDataHandler);
    void CleanUpSmallFiles(RE::TESDataHandler* a_pDataHandler);
    bool IsInCollection(RE::TESDataHandler* a_pDataHandler, RE::TESFile* a_pFile);
    uint8_t AddNormalFile(RE::TESDataHandler* a_pDataHandler, RE::TESFile* a_pFile);
    uint16_t AddSmallFile(RE::TESDataHandler* a_pDataHandler, RE::TESFile* a_pFile);
    uint8_t NormalFileCount(RE::TESDataHandler* a_pDataHandler);
    uint16_t SmallFileCount(RE::TESDataHandler* a_pDataHandler);
    RE::TESFile* GetNormalFileAt(RE::TESDataHandler* a_pDataHandler, uint8_t a_normalIndex);
    RE::TESFile* GetSmallFileAt(RE::TESDataHandler* a_pDataHandler, uint16_t a_smallIndex);
    RE::TESFile* GetCompiledFileForFormId(RE::TESDataHandler* a_pDataHandler, RE::TESFormID a_formId);


    inline RE::TESDataHandler* GetDataHandler()
    {
        if (!g_pDataHandler)
            return nullptr;

        return *g_pDataHandler;
    }
}
