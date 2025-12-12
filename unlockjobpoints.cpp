/**
 * UnlockJobPoints - Ashita v4 Plugin
 * 
 * Patches two specific addresses to enable the Job Points menu at level 75.
 * This is a compiled plugin version to prevent code modification.
 *
 * Copyright (c) 2024 - FFXI Ashita
 */

#include "UnlockJobPoints.h"

// Required plugin exports
__declspec(dllexport) IPlugin* __stdcall expCreatePlugin(const char* args)
{
    UNREFERENCED_PARAMETER(args);
    return new UnlockJobPoints();
}

__declspec(dllexport) void __stdcall expDestroyPlugin(void* instance)
{
    delete static_cast<UnlockJobPoints*>(instance);
}

__declspec(dllexport) double __stdcall expGetInterfaceVersion(void)
{
    return ASHITA_INTERFACE_VERSION;
}

/**
 * Constructor
 */
UnlockJobPoints::UnlockJobPoints(void)
    : m_AshitaCore(nullptr)
    , m_LogManager(nullptr)
    , m_PluginId(0)
    , m_Debug(false)
{
}

/**
 * Destructor
 */
UnlockJobPoints::~UnlockJobPoints(void)
{
}

/**
 * Plugin Information
 */
const char* UnlockJobPoints::GetName(void) const
{
    return "UnlockJobPoints";
}

const char* UnlockJobPoints::GetAuthor(void) const
{
    return "FFXI-Ashita";
}

const char* UnlockJobPoints::GetDescription(void) const
{
    return "Unlocks the Job Points menu at level 75";
}

const char* UnlockJobPoints::GetLink(void) const
{
    return "https://github.com/kchang4/unlockjobpoints";
}

double UnlockJobPoints::GetVersion(void) const
{
    return 3.0;
}

int32_t UnlockJobPoints::GetPriority(void) const
{
    return 0;
}

uint32_t UnlockJobPoints::GetFlags(void) const
{
    return (uint32_t)Ashita::PluginFlags::UseCommands;
}

/**
 * Print message helpers
 */
void UnlockJobPoints::PrintMessage(const char* message)
{
    if (m_AshitaCore)
    {
        m_AshitaCore->GetChatManager()->Writef(1, false, 
            "%s[%sUnlockJobPoints%s] %s%s", 
            Ashita::Chat::Colors::DarkOrchid,
            Ashita::Chat::Colors::Cyan, 
            Ashita::Chat::Colors::DarkOrchid,
            Ashita::Chat::Colors::White, 
            message);
    }
}

void UnlockJobPoints::PrintError(const char* message)
{
    if (m_AshitaCore)
    {
        m_AshitaCore->GetChatManager()->Writef(1, false, 
            "%s[%sUnlockJobPoints%s] %s%s", 
            Ashita::Chat::Colors::DarkOrchid,
            Ashita::Chat::Colors::Cyan, 
            Ashita::Chat::Colors::DarkOrchid,
            Ashita::Chat::Colors::Coral, 
            message);
    }
}

void UnlockJobPoints::PrintSuccess(const char* message)
{
    if (m_AshitaCore)
    {
        m_AshitaCore->GetChatManager()->Writef(1, false, 
            "%s[%sUnlockJobPoints%s] %s%s", 
            Ashita::Chat::Colors::DarkOrchid,
            Ashita::Chat::Colors::Cyan, 
            Ashita::Chat::Colors::DarkOrchid,
            Ashita::Chat::Colors::LawnGreen, 
            message);
    }
}

/**
 * Apply memory patches to enable JP menu at level 75
 */
int UnlockJobPoints::ApplyPatches(void)
{
    int applied = 0;

    for (auto& patch : m_Patches)
    {
        uint8_t currentByte = *(uint8_t*)patch.Address;

        if (currentByte == ORIGINAL_LEVEL)
        {
            // Store original and patch
            patch.OriginalByte = currentByte;
            
            // Temporarily change memory protection
            DWORD oldProtect = 0;
            if (VirtualProtect((LPVOID)patch.Address, 1, PAGE_EXECUTE_READWRITE, &oldProtect))
            {
                *(uint8_t*)patch.Address = TARGET_LEVEL;
                VirtualProtect((LPVOID)patch.Address, 1, oldProtect, &oldProtect);
                patch.Applied = true;
                applied++;

                if (m_Debug)
                {
                    char buffer[256];
                    sprintf_s(buffer, sizeof(buffer), "  Patched %s (0x%08X): 0x63 -> 0x4B", 
                        patch.Name.c_str(), (uint32_t)patch.Address);
                    PrintMessage(buffer);
                }
            }
            else
            {
                char buffer[256];
                sprintf_s(buffer, sizeof(buffer), "  Failed to patch %s (0x%08X): VirtualProtect failed", 
                    patch.Name.c_str(), (uint32_t)patch.Address);
                PrintError(buffer);
            }
        }
        else if (currentByte == TARGET_LEVEL)
        {
            // Already patched
            patch.OriginalByte = ORIGINAL_LEVEL;
            patch.Applied = true;

            if (m_Debug)
            {
                char buffer[256];
                sprintf_s(buffer, sizeof(buffer), "  %s (0x%08X): already patched", 
                    patch.Name.c_str(), (uint32_t)patch.Address);
                PrintMessage(buffer);
            }
        }
        else
        {
            char buffer[256];
            sprintf_s(buffer, sizeof(buffer), "  %s (0x%08X): unexpected value 0x%02X", 
                patch.Name.c_str(), (uint32_t)patch.Address, currentByte);
            PrintError(buffer);
        }
    }

    return applied;
}

/**
 * Restore original bytes
 */
int UnlockJobPoints::RestorePatches(void)
{
    int restored = 0;

    for (auto& patch : m_Patches)
    {
        if (patch.Applied)
        {
            DWORD oldProtect = 0;
            if (VirtualProtect((LPVOID)patch.Address, 1, PAGE_EXECUTE_READWRITE, &oldProtect))
            {
                *(uint8_t*)patch.Address = patch.OriginalByte;
                VirtualProtect((LPVOID)patch.Address, 1, oldProtect, &oldProtect);
                patch.Applied = false;
                restored++;
            }
        }
    }

    return restored;
}

/**
 * Show current patch status
 */
void UnlockJobPoints::ShowStatus(void)
{
    char buffer[256];
    sprintf_s(buffer, sizeof(buffer), "Patches tracked: %zu", m_Patches.size());
    PrintMessage(buffer);

    int i = 1;
    for (const auto& patch : m_Patches)
    {
        uint8_t current = *(uint8_t*)patch.Address;
        const char* status = (current == TARGET_LEVEL) ? "PATCHED" : "ORIGINAL";
        sprintf_s(buffer, sizeof(buffer), "  %d. %s (0x%08X): %s", 
            i++, patch.Name.c_str(), (uint32_t)patch.Address, status);
        PrintMessage(buffer);
    }

    PrintMessage("Target addresses:");
    for (const auto& patch : m_Patches)
    {
        uint8_t current = *(uint8_t*)patch.Address;
        const char* status;
        if (current == TARGET_LEVEL)
            status = "ENABLED (0x4B)";
        else if (current == ORIGINAL_LEVEL)
            status = "DISABLED (0x63)";
        else
        {
            sprintf_s(buffer, sizeof(buffer), "  %s: UNKNOWN (0x%02X)", patch.Name.c_str(), current);
            PrintMessage(buffer);
            continue;
        }
        sprintf_s(buffer, sizeof(buffer), "  %s: %s", patch.Name.c_str(), status);
        PrintMessage(buffer);
    }
}

/**
 * Plugin initialization
 */
bool UnlockJobPoints::Initialize(IAshitaCore* core, ILogManager* logger, const uint32_t id)
{
    m_AshitaCore = core;
    m_LogManager = logger;
    m_PluginId = id;

    // Initialize patch addresses
    // These are the two addresses that unlock Job Points at level 75
    m_Patches.push_back(PatchInfo(0x046D84F7, "JP Menu Main Check"));
    m_Patches.push_back(PatchInfo(0x046D9BA6, "Per-Job Level Check"));

    PrintMessage("v3.0.0 loaded");

    int applied = ApplyPatches();
    if (applied > 0)
    {
        char buffer[128];
        sprintf_s(buffer, sizeof(buffer), "Patched %d address(es). Job Points menu enabled at 75!", applied);
        PrintSuccess(buffer);
    }
    else
    {
        PrintMessage("Patches already applied or addresses not found.");
    }

    return true;
}

/**
 * Plugin release
 */
void UnlockJobPoints::Release(void)
{
    RestorePatches();
    PrintMessage("Patches restored. Plugin unloaded.");
}

/**
 * Command handler
 */
bool UnlockJobPoints::HandleCommand(int32_t mode, const char* command, bool injected)
{
    UNREFERENCED_PARAMETER(mode);
    UNREFERENCED_PARAMETER(injected);

    std::vector<std::string> args;
    int argcount = Ashita::Commands::GetCommandArgs(command, &args);

    if (argcount == 0)
        return false;

    // Convert to lowercase for comparison
    std::string cmd = args[0];
    for (auto& c : cmd)
        c = (char)tolower(c);

    if (cmd != "/ujp")
        return false;

    std::string subcmd = (argcount > 1) ? args[1] : "help";
    for (auto& c : subcmd)
        c = (char)tolower(c);

    if (subcmd == "help")
    {
        PrintMessage("Commands:");
        PrintMessage("  /ujp status  - Show patch status");
        PrintMessage("  /ujp patch   - Apply patches");
        PrintMessage("  /ujp restore - Restore original bytes");
        PrintMessage("  /ujp debug   - Toggle debug mode");
    }
    else if (subcmd == "status")
    {
        ShowStatus();
    }
    else if (subcmd == "patch")
    {
        int applied = ApplyPatches();
        if (applied > 0)
        {
            char buffer[128];
            sprintf_s(buffer, sizeof(buffer), "Applied %d patch(es).", applied);
            PrintSuccess(buffer);
        }
        else
        {
            PrintMessage("Patches already applied.");
        }
    }
    else if (subcmd == "restore")
    {
        int restored = RestorePatches();
        char buffer[128];
        sprintf_s(buffer, sizeof(buffer), "Restored %d patch(es).", restored);
        PrintMessage(buffer);
    }
    else if (subcmd == "debug")
    {
        m_Debug = !m_Debug;
        char buffer[128];
        sprintf_s(buffer, sizeof(buffer), "Debug mode: %s", m_Debug ? "ON" : "OFF");
        PrintMessage(buffer);
    }
    else
    {
        PrintError("Unknown command. Use /ujp help");
    }

    return true;
}
