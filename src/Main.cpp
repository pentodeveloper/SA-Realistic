/*
    SA Realistic - FBI Simulator
    Uses Plugin-SDK: https://github.com/DK22Pac/plugin-sdk
*/
#include "plugin.h"
#include "common.h"
#include "CGame.h"
#include "CStreaming.h"
#include "CTimer.h"
#include "CWorld.h"
#include "CPlayerPed.h"

#include <Windows.h>
#include <fstream>
#include <string>

using namespace plugin;

namespace SARealistic {
    constexpr int kFbiModel = 286;

    // Unused SFPD HQ interior repurposed as a temporary FBI field office.
    constexpr int kOfficeInterior = 10;
    const CVector kOfficeSpawn(246.38f, 109.25f, 1002.28f);
    constexpr float kOfficeHeading = 180.0f;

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

    void Log(const char* message) {
        std::ofstream file(GameDirectory() + "\\SARealistic.log", std::ios::app);
        if (file) file << "[SA Realistic] " << message << "\n";
    }

    void ApplyFbiLook(CPed* player) {
        if (!player || player->m_nModelIndex == kFbiModel) return;

        CStreaming::RequestModel(kFbiModel, 2);
        CStreaming::LoadAllRequestedModels(false);
        if (!CStreaming::HasModelLoaded(kFbiModel)) {
            Log("FBI ped model is not loaded yet.");
            return;
        }

        const unsigned int oldAnimGroup = player->m_nAnimGroup;
        player->DeleteRwObject();
        player->m_nModelIndex = -1;
        player->SetModelIndex(kFbiModel);
        player->m_nAnimGroup = oldAnimGroup;
        CStreaming::SetModelIsDeletable(kFbiModel);
        Log("Applied stock FBI agent model (286).");
    }

    void StartInOffice() {
        if (g_started) return;

        CPed* player = FindPlayerPed();
        if (!player) return;

        if (!CStreaming::HasModelLoaded(kFbiModel)) {
            if (!g_modelRequested) {
                CStreaming::RequestModel(kFbiModel, 2);
                g_modelRequested = true;
            }
            CStreaming::LoadAllRequestedModels(false);
            return;
        }

        ApplyFbiLook(player);

        // Set the interior world before moving the player to its coordinates.
        CGame::currArea = kOfficeInterior;
        player->SetPosition(kOfficeSpawn.x, kOfficeSpawn.y, kOfficeSpawn.z);
        player->SetHeading(DegToRad(kOfficeHeading));
        player->m_fHeadingCurrent = player->m_fHeadingGoal = DegToRad(kOfficeHeading);
        player->GetMatrix().UpdateRW();

        g_started = true;
        Log("Player moved to the temporary FBI field office.");
    }

    struct Main {
        Main() {
            Events::restartGameEvent += [] {
                g_started = false;
                g_modelRequested = false;
                g_startedAt = GetTickCount();
                Log("Game restart detected; FBI start will be applied again.");
            };

            Events::gameProcessEvent += [] {
                if (g_started) return;
                if (g_startedAt == 0) g_startedAt = GetTickCount();

                // Wait briefly for the player and streaming system to initialize.
                if (GetTickCount() - g_startedAt < 1500) return;
                StartInOffice();
            };

            Log("ASI loaded. Waiting for the game world.");
        }
    } g_main;
}
