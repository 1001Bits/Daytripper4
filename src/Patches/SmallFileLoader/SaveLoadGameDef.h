#pragma once

#include "PCH.h"


namespace SmallFileLoader
{
    class BGSSaveLoadGame;

    extern BGSSaveLoadGame** g_pSaveLoadGame;
    BGSSaveLoadGame* GetSaveLoadGame();

    void ConstructNormalFiles(BGSSaveLoadGame* a_pSaveLoadGame);
    void ConstructSmallFiles(BGSSaveLoadGame* a_pSaveLoadGame);
    void DestructNormalFiles(BGSSaveLoadGame* a_pSaveLoadGame);
    void DestructSmallFiles(BGSSaveLoadGame* a_pSaveLoadGame);
    void CleanUpNormalFiles(BGSSaveLoadGame* a_pSaveLoadGame);
    void CleanUpSmallFiles(BGSSaveLoadGame* a_pSaveLoadGame);
    bool IsInCollection(BGSSaveLoadGame* a_pSaveLoadGame, RE::TESFile* a_pFile);
    uint8_t AddNormalFile(BGSSaveLoadGame* a_pSaveLoadGame, RE::TESFile* a_pFile);
    uint16_t AddSmallFile(BGSSaveLoadGame* a_pSaveLoadGame, RE::TESFile* a_pFile);
    uint8_t NormalFileCount(BGSSaveLoadGame* a_pSaveLoadGame);
    uint16_t SmallFileCount(BGSSaveLoadGame* a_pSaveLoadGame);
    RE::TESFile* GetNormalFileAt(BGSSaveLoadGame* a_pSaveLoadGame, uint8_t a_normalIndex);
    RE::TESFile* GetSmallFileAt(BGSSaveLoadGame* a_pSaveLoadGame, uint16_t a_smallIndex);
    RE::TESFormID GetConvertedFormId(BGSSaveLoadGame* a_pSaveLoadGame, RE::TESFormID a_formId);


    inline BGSSaveLoadGame* GetSaveLoadGame()
    {
        if (!g_pSaveLoadGame)
            return nullptr;

        return *g_pSaveLoadGame;
    }
}
