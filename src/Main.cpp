/*
    SA Realistic - FBI Simulator
    Uses Plugin-SDK: https://github.com/DK22Pac/plugin-sdk
*/
#include "plugin.h"
#include "common.h"
#include "CGame.h"
#include "CStreaming.h"
#include "CPlayerPed.h"

#include <Windows.h>
#include <fstream>
#include <string>
#include <cstdio>
#include <cstdlib>

using namespace plugin;

namespace SARealistic {
    struct Settings {
        bool enabled = true;
        bool showStartupMessage = true;
        int fbiModel = 286;
        int officeInterior = 10;
        CVector officeSpawn = CVector(246.38f, 109.25f, 1002.28f);
        float officeHeading = 180.0f;
    } g_settings;

    bool g_started = false;
    bool g_modelRequested = false;
    DWORD g_startedAt = 0;

    std::string GameDirectory() {
        char path[MAX_PATH]{};
        GetModuleFileNameA(nullptr, path, MAX_PATH);
        std::string result(path);
        const auto slash = result.find_last_of("\\/");
        if (slash != std::string::npos) result.resize(slash);
        return result;
    }

    std::string ConfigPath() {
        return GameDirectory() + "\\SARealistic.ini";
    }

    void Log(const char* message) {
        std::ofstream file(GameDirectory() + "\\SARealistic.log", std::ios::app);
        if (file) file << "[SA Realistic] " << message << "\n";
    }

    void LoadSettings() {
        const std::string path = ConfigPath();
        g_settings.enabled = GetPrivateProfileIntA("Startup", "Enabled", 1, path.c_str()) != 0;
        g_settings.showStartupMessage = GetPrivateProfileIntA("Startup", "ShowStartupMessage", 1, path.c_str()) != 0;
        g_settings.fbiModel = GetPrivateProfileIntA("Startup", "FbiModel", 286, path.c_str());
        g_settings.officeInterior = GetPrivateProfileIntA("Startup", "OfficeInterior", 10, path.c_str());

        char position[128]{};
        GetPrivateProfileStringA("Startup", "OfficePosition", "246.38,109.25,1002.28",
            position, sizeof(position), path.c_str());
        float x = 246.38f, y = 109.25f, z = 1002.28f;
        if (std::sscanf(position, "%f,%f,%f", &x, &y, &z) == 3)
            g_settings.officeSpawn = CVector(x, y, z);

        char heading[32]{};
        GetPrivateProfileStringA("Startup", "OfficeHeading", "180.0",
            heading, sizeof(heading), path.c_str());
        g_settings.officeHeading = static_cast<float>(std::atof(heading));

        Log("Configuration loaded.");
    }

    bool ApplyFbiLook(CPed* player) {
        if (!player) return false;
        if (player->m_nModelIndex == g_settings.fbiModel) return true;
        if (!CStreaming::HasModelLoaded(g_settings.fbiModel)) return false;

        const unsigned int oldAnimGroup = player->m_nAnimGroup;
        player->DeleteRwObject();
        player->m_nModelIndex = -1;
        player->SetModelIndex(g_settings.fbiModel);
        player->m_nAnimGroup = oldAnimGroup;
        CStreaming::SetModelIsDeletable(g_settings.fbiModel);
        Log("Applied FBI agent ped model.");
        return true;
    }

    void StartInOffice() {
        if (g_started || !g_settings.enabled) return;

        CPed* player = FindPlayerPed();
        if (!player) return;

        if (!g_modelRequested) {
            CStreaming::RequestModel(g_settings.fbiModel, 2);
            g_modelRequested = true;
            Log("Requested FBI agent model.");
        }

        // Let the game's streaming loop load the model; do not force-load
        // every requested asset on every game frame.
        if (!CStreaming::HasModelLoaded(g_settings.fbiModel)) return;
        if (!ApplyFbiLook(player)) return;

        CGame::currArea = g_settings.officeInterior;
        player->SetPosition(
            g_settings.officeSpawn.x,
            g_settings.officeSpawn.y,
            g_settings.officeSpawn.z
        );
        const float heading = DegToRad(g_settings.officeHeading);
        player->SetHeading(heading);
        player->m_fHeadingCurrent = heading;
        player->m_fHeadingGoal = heading;
        player->GetMatrix().UpdateRW();

        g_started = true;
        Log("FBI office start applied.");
    }

    struct Main {
        Main() {
            LoadSettings();

            Events::restartGameEvent += [] {
                g_started = false;
                g_modelRequested = false;
                g_startedAt = GetTickCount();
                Log("Game restart detected.");
            };

            Events::gameProcessEvent += [] {
                if (g_started || !g_settings.enabled) return;
                if (g_startedAt == 0) g_startedAt = GetTickCount();

                // Wait for the initial game world/player objects to initialize.
                if (GetTickCount() - g_startedAt < 1800) return;
                StartInOffice();
            };

            Log("ASI loaded; waiting for the game world.");
        }
    } g_main;
}

// CI rebuild trigger: quote SDK generator path containing spaces.
