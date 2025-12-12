/**
 * UnlockJobPoints - Ashita v4 Plugin
 * 
 * Patches two specific addresses to enable the Job Points menu at level 75.
 * This is a compiled plugin version to prevent code modification.
 *
 * Copyright (c) 2024 - FFXI Ashita
 */

#ifndef __ASHITA_UnlockJobPoints_H_INCLUDED__
#define __ASHITA_UnlockJobPoints_H_INCLUDED__

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include "Ashita.h"
#include <string>
#include <vector>

// Constants
constexpr uint8_t TARGET_LEVEL = 0x4B;   // 75 in hex
constexpr uint8_t ORIGINAL_LEVEL = 0x63; // 99 in hex

// Patch information structure
struct PatchInfo
{
    uintptr_t Address;
    uint8_t OriginalByte;
    std::string Name;
    bool Applied;

    PatchInfo(uintptr_t addr, const std::string& name)
        : Address(addr)
        , OriginalByte(0)
        , Name(name)
        , Applied(false)
    {}
};

/**
 * Main Plugin Class
 */
class UnlockJobPoints : public IPlugin
{
private:
    IAshitaCore* m_AshitaCore;
    ILogManager* m_LogManager;
    uint32_t m_PluginId;

    std::vector<PatchInfo> m_Patches;
    bool m_Debug;

public:
    UnlockJobPoints(void);
    virtual ~UnlockJobPoints(void);

public:
    // IPlugin Interface
    const char* GetName(void) const override;
    const char* GetAuthor(void) const override;
    const char* GetDescription(void) const override;
    const char* GetLink(void) const override;
    double GetVersion(void) const override;
    int32_t GetPriority(void) const override;
    uint32_t GetFlags(void) const override;

    bool Initialize(IAshitaCore* core, ILogManager* logger, const uint32_t id) override;
    void Release(void) override;
    bool HandleCommand(int32_t mode, const char* command, bool injected) override;

private:
    // Helper methods
    void PrintMessage(const char* message);
    void PrintError(const char* message);
    void PrintSuccess(const char* message);

    int ApplyPatches(void);
    int RestorePatches(void);
    void ShowStatus(void);
};

#endif // __ASHITA_UnlockJobPoints_H_INCLUDED__
