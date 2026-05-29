#include "cheat.h"
#include "SDK/sdk.h"
#include "features.h"
#include "overlay.h"

#include <dwmapi.h>
#include <d3d11.h>
#include "ImGui/imgui.h"
#include "ImGui/imgui_impl_dx11.h"
#include "ImGui/imgui_impl_win32.h"
#include "directx.h"

#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>

uintptr_t Cheat::BaseAddress = 0;
uintptr_t Cheat::GWorldAddress = 0;
uintptr_t Cheat::GNamesAddress = 0;
uintptr_t Cheat::GObjectsAddress = 0;

void Cheat::InitCheat() {
    std::wstring targetName = L"SotGame.exe";

    comDriver::pid = static_cast<ULONG>(GetProcessIdByName(targetName));
    if (comDriver::pid == 0) {
        MessageBoxA(nullptr, "Make sure the game is running", "Error", MB_ICONERROR);
        std::exit(EXIT_FAILURE);
    }

    comDriver::InitDriver();
    if (comDriver::hDriver == INVALID_HANDLE_VALUE) {
        MessageBoxA(nullptr, "Make sure the driver is mapped", "Error", MB_ICONERROR);
        std::exit(EXIT_FAILURE);
    }

    BaseAddress = comDriver::GetModuleBase(targetName);
    if (BaseAddress == 0) {
        std::cerr << "base == 0\n";
        return;
    }

    GWorldAddress = ReadUIntPtr(BaseAddress + GWorld);
    if (GWorldAddress == 0) {
        std::cerr << "uWorld == 0\n";
        return;
    }

    GNamesAddress = ReadUIntPtr(BaseAddress + GNames);
    if (GNamesAddress == 0) {
        std::cerr << "gNames == 0\n";
        return;
    }

    GObjectsAddress = ReadUIntPtr(BaseAddress + GObjects);
    if (GObjectsAddress == 0) {
        std::cerr << "gObjects == 0\n";
        return;
    }
}

void Cheat::RefreshCheat() {
    try {

        uintptr_t gameInstance = ReadUIntPtr(GWorldAddress + UWorld::OwningGameInstance);
        if (!gameInstance) { LogError("gameInstance == 0\n"); return; }

        uintptr_t gameState = ReadUIntPtr(GWorldAddress + UWorld::GameState);
        if (!gameState) { LogError("gameState == 0\n"); return; }

        uintptr_t localPlayersArray = ReadUIntPtr(gameInstance + UGameInstance::LocalPlayers);
        if (!localPlayersArray) { LogError("localPlayersArray == 0\n"); return; }

        uintptr_t localPlayer = ReadUIntPtr(localPlayersArray);
        if (!localPlayer) { LogError("localPlayer == 0\n"); return; }

        uintptr_t playerController = ReadUIntPtr(localPlayer + UPlayer::PlayerController);
        if (!playerController) { LogError("playerController == 0\n"); return; }

        uintptr_t acknowledgedPawn = ReadUIntPtr(playerController + APlayerController::AcknowledgedPawn);
        if (!acknowledgedPawn) { LogError("acknowledgedPawn == 0\n"); return; }

        uintptr_t cameraManager = ReadUIntPtr(playerController + APlayerController::PlayerCameraManager);
        if (!cameraManager) { LogError("cameraManager == 0\n"); return; }

        Vector3 playerRot = ReadVector3(playerController + APlayerController::ControlRot);

        infos::playerRot = playerRot.y + 90;

        //fov force (bad)
        WriteFloat(cameraManager + APlayerCameraManager::DefaultFOV + 0x4, features::fov_value);

        //nosprint
        WriteFloat(acknowledgedPawn + AAthenaPlayerCharacter::CameraFOVWhenSprinting, features::noSprint ? 83.0f : 90.5f);

        uintptr_t wieldedItemComponent = ReadUIntPtr(acknowledgedPawn + AAthenaCharacter::WieldedItemComponent);
        if (!wieldedItemComponent) return;

        uintptr_t currentlyWieldedItem = ReadUIntPtr(wieldedItemComponent + UWieldedItemComponent::CurrentlyWieldedItem);
        if (!currentlyWieldedItem) return;

        uintptr_t weaponParams = ReadUIntPtr(currentlyWieldedItem + AProjectileWeapon::WeaponParameters);
        if (!weaponParams) return;

        float reloadDuration = ReadFloat(currentlyWieldedItem + AProjectileWeapon::WeaponParameters + WeaponParameters::ReloadDuration);
        if (!reloadDuration) return;

        //when got weapon
        if (std::fabs(reloadDuration - 2.1f) < 0.05f ||
            std::fabs(reloadDuration - 2.3f) < 0.05f ||
            std::fabs(reloadDuration - 1.7f) < 0.05f)
        {
            //no zoom
            float aimFov = features::noZoom ? (std::fabs(reloadDuration - 2.3f) < 0.05f ? 58.0f : 78.0f) : (std::fabs(reloadDuration - 2.3f) < 0.05f ? 30.0f : 60.0f);
            WriteFloat(currentlyWieldedItem + AProjectileWeapon::WeaponParameters + WeaponParameters::InAimFOV, aimFov);

            uintptr_t ProjectileCooldownService = ReadUIntPtr(gameState + AthenaGameState::ProjectileCooldownService);
            if (!ProjectileCooldownService) { LogError("ProjectileCooldownService == 0\n"); return; }

            uintptr_t ProjectileCooldownServiceSettings = ReadUIntPtr(ProjectileCooldownService + ProjectileCooldownService::ProjectileCooldownServiceSettings);
            if (!ProjectileCooldownServiceSettings) { LogError("ProjectileCooldownServiceSettings == 0\n"); return; }

            acknowledgedPawn = ReadUIntPtr(playerController + APlayerController::AcknowledgedPawn);
            if (!acknowledgedPawn) { LogError("acknowledgedPawn == 0\n"); return; }

            //QS
            WriteFloat(currentlyWieldedItem + AProjectileWeapon::WeaponParameters + WeaponParameters::IntoAimingDuration, features::fastScope ? 0.0f : 0.2f);
            WriteFloat(currentlyWieldedItem + AProjectileWeapon::WeaponParameters + WeaponParameters::RecoilDuration, features::fastReload ? 0.0f : 0.6f);
            WriteFloat(currentlyWieldedItem + AProjectileWeapon::WeaponParameters + WeaponParameters::EquipDuration, features::QS ? 0.0f : 1.0f);
            WriteFloat(ProjectileCooldownServiceSettings + ProjectileCooldownServiceSettings::ProjectileCooldownTime, features::fastShoot ? 0.0001f : 1.0f);
            WriteFloat(currentlyWieldedItem + AProjectileWeapon::WeaponParameters + WeaponParameters::SecondsUntilZoomStarts, features::fastZoom ? 0.0f : 0.2f);
        }

        uintptr_t persistentLevel = ReadUIntPtr(GWorldAddress + 0x1a0);
        if (!persistentLevel) { LogError("persistentLevel == 0\n"); return; }

        int32_t ActorCount = ReadInt(persistentLevel + ULevel::Actors + 0x8);
        if (!ActorCount) { LogError("ActorCount == 0\n"); return; }

        uintptr_t ActorList = ReadUIntPtr(persistentLevel + ULevel::Actors);
        if (!ActorList) { LogError("ActorList == 0\n"); return; }

        static std::vector<uintptr_t> TargetsListCache;
        TargetsListCache.clear();
        

        //YOU WANT TO LOOP THROUGHT ALL LEVELS USE THE TARRAY OF LEVEL IN UWORLD
        //TO OPTIMISE THIS LOOP YOU JUST WANA LOOP THROUGHT THE 2/3 FIRST LEVEL
        for (int i = 0; i < ActorCount; i++)
        {
            uintptr_t Actor = ReadUIntPtr(ActorList + (i * 0x8));
            if (!Actor) continue;

            uint64_t ActorId = ReadUInt64(Actor + 0x24);
            if (!ActorId) continue;

            std::string ActorName = GetNameFromId(ActorId, GNamesAddress);

            uintptr_t ActorClass = ReadUIntPtr(Actor + 0x08);
            if (!ActorClass) continue;
			uint32_t ClassNameId = ReadUInt64(ActorClass + 0x24);
            std::string ClassName = GetNameFromId(ClassNameId, GNamesAddress);

            if (ActorName.find("bp_lightingcontroller_c") != std::string::npos)
            {
				std::cout << "FOUND\n";
			}

            if (ActorName.find("BP_PlayerPirate_C") != std::string::npos)
            {
                if (Actor != acknowledgedPawn)
                {

                    TargetsListCache.push_back(Actor);

                    if (features::ESP)
                    {
                        acknowledgedPawn = ReadUIntPtr(playerController + APlayerController::AcknowledgedPawn);
                        if (!acknowledgedPawn) { LogError("acknowledgedPawn == 0\n"); return; }

                        uintptr_t rootComponent = ReadUIntPtr(Actor + AActor::RootComponent);
                        if (!rootComponent)
                            continue;

                        Vector3 worldPos = ReadVector3(rootComponent + USceneComponent::WorldLocation);
                        if (worldPos.IsZero())
                            continue;

                        Vector3 camRot = ReadVector3(
                            cameraManager +
                            APlayerCameraManager::CameraCache +
                            FCameraCacheEntry::POV +
                            FMinimalViewInfo::Rotation
                        );

                        Vector3 camLoc = ReadVector3(
                            cameraManager +
                            APlayerCameraManager::CameraCache +
                            FCameraCacheEntry::POV +
                            FMinimalViewInfo::Location
                        );

                        Actor = ReadUIntPtr(ActorList + (i * 0x8));
                        if (!Actor) continue;

                        uintptr_t healthComponent = ReadUIntPtr(Actor + AAthenaCharacter::HealthComponent);
                        if (!healthComponent)
                            continue;

                        float health = ReadFloat(healthComponent + UHealthComponent::CurrentHealthInfo);
                        float maxHealth = ReadFloat(healthComponent + UHealthComponent::MaxHealth);
                        if (maxHealth <= 0.0f || health <= 0.0f)
                            continue;

                        Vector2 screenPos;
                        if (!WorldToScreen(worldPos, &screenPos, camLoc, camRot, features::fov_value + 15))
                            continue;

                        float distance = (worldPos - camLoc).Length();
                        float scale = 1000.0f / distance;
                        float boxHeight = 220.0f * scale;
                        float boxWidth = 90.0f * scale;

                        float x = screenPos.x - (boxWidth / 2);
                        float y = screenPos.y - (boxHeight / 2);

                        ImDrawList* drawList = ImGui::GetBackgroundDrawList();

                        ImVec2 topLeft(x, y);
                        ImVec2 bottomRight(x + boxWidth, y + boxHeight);

                        drawList->AddRect(topLeft, bottomRight, IM_COL32(255, 0, 0, 255), 0.0f, 0, 1.0f);

                        drawList->PushClipRect(topLeft, bottomRight, true);

                        const float spacing = 10.0f * scale;
                        const ImU32 hatchColor = IM_COL32(128, 128, 128, 100);
                        const float thickness = 10.0f * scale;

                        float extra = 100.0f;
                        float totalHeight = boxHeight + extra * 2;
                        float startX = x - totalHeight;
                        float endX = x + boxWidth;

                        acknowledgedPawn = ReadUIntPtr(playerController + APlayerController::AcknowledgedPawn);
                        if (!acknowledgedPawn) { LogError("acknowledgedPawn == 0\n"); return; }

                        for (float hatchX = startX; hatchX < endX + totalHeight; hatchX += spacing)
                        {
                            ImVec2 p1(hatchX, y - extra);
                            ImVec2 p2(hatchX + totalHeight, y + boxHeight + extra);
                            drawList->AddLine(p1, p2, hatchColor, thickness);
                        }

                        drawList->PopClipRect();

                        Actor = ReadUIntPtr(ActorList + (i * 0x8));
                        if (!Actor) continue;

                        healthComponent = ReadUIntPtr(Actor + AAthenaCharacter::HealthComponent);
                        if (!healthComponent)
                            continue;

                        health = ReadFloat(healthComponent + UHealthComponent::CurrentHealthInfo);
                        maxHealth = ReadFloat(healthComponent + UHealthComponent::MaxHealth);
                        if (maxHealth <= 0.0f || health <= 0.0f)
                            continue;

                        float barWidth = 5.0f * scale;
                        float barPadding = 6.0f * scale;
                        float barX = x - barWidth - barPadding;
                        float barY = y;
                        float barHeight = boxHeight;

                        float healthPercent = 0.0f;
                        if (maxHealth > 0.0f)
                            healthPercent = std::clamp(health / maxHealth, 0.0f, 1.0f);

                        drawList->AddRectFilled(
                            ImVec2(barX, barY),
                            ImVec2(barX + barWidth, barY + barHeight),
                            IM_COL32(80, 80, 80, 200)
                        );

                        float filledHeight = barHeight * healthPercent;
                        drawList->AddRectFilled(
                            ImVec2(barX, barY + barHeight - filledHeight),
                            ImVec2(barX + barWidth, barY + barHeight),
                            IM_COL32(0, 255, 0, 220)
                        );

                        Actor = ReadUIntPtr(ActorList + (i * 0x8));
                        if (!Actor) continue;

                        healthComponent = ReadUIntPtr(Actor + AAthenaCharacter::HealthComponent);
                        if (!healthComponent)
                            continue;

                        health = ReadFloat(healthComponent + UHealthComponent::CurrentHealthInfo);
                        maxHealth = ReadFloat(healthComponent + UHealthComponent::MaxHealth);
                        if (maxHealth <= 0.0f || health <= 0.0f)
                            continue;

                        uintptr_t mesh = ReadUIntPtr(Actor + 0x418);
                        if (!mesh) continue;

                        camLoc = ReadVector3(
                            cameraManager +
                            APlayerCameraManager::CameraCache +
                            FCameraCacheEntry::POV +
                            FMinimalViewInfo::Location
                        );

                        camRot = ReadVector3(
                            cameraManager +
                            APlayerCameraManager::CameraCache +
                            FCameraCacheEntry::POV +
                            FMinimalViewInfo::Rotation
                        );

                        try{
                            Vector2 boneScreen[125];
                            bool boneVisible[125] = { false };

                            for (int boneIndex = 0; boneIndex < 114; boneIndex++)
                            {
                                acknowledgedPawn = ReadUIntPtr(playerController + APlayerController::AcknowledgedPawn);
                                if (!acknowledgedPawn) { LogError("acknowledgedPawn == 0\n"); return; }

                                Actor = ReadUIntPtr(ActorList + (i * 0x8));
                                if (!Actor) continue;

                                healthComponent = ReadUIntPtr(Actor + AAthenaCharacter::HealthComponent);
                                if (!healthComponent)
                                    break;

                                health = ReadFloat(healthComponent + UHealthComponent::CurrentHealthInfo);
                                maxHealth = ReadFloat(healthComponent + UHealthComponent::MaxHealth);
                                if (maxHealth <= 0.0f || health <= 0.0f)
                                    break;

                                Vector3 boneWorld = GetSocketWorldPos(mesh, boneIndex);
                                if (boneWorld.IsZero()) continue;

                                Vector2 screen;
                                if (!WorldToScreen(boneWorld, &screen, camLoc, camRot, features::fov_value + 15))
                                    continue;

                                boneScreen[boneIndex] = screen;
                                boneVisible[boneIndex] = true;
                            }

                            for (const auto& chain : skeleton)
                            {
                                acknowledgedPawn = ReadUIntPtr(playerController + APlayerController::AcknowledgedPawn);
                                if (!acknowledgedPawn) { LogError("acknowledgedPawn == 0\n"); return; }

                                Actor = ReadUIntPtr(ActorList + (i * 0x8));
                                if (!Actor) continue;

                                healthComponent = ReadUIntPtr(Actor + AAthenaCharacter::HealthComponent);
                                if (!healthComponent)
                                    break;

                                health = ReadFloat(healthComponent + UHealthComponent::CurrentHealthInfo);
                                maxHealth = ReadFloat(healthComponent + UHealthComponent::MaxHealth);
                                if (maxHealth <= 0.0f || health <= 0.0f)
                                    break;

                                const BYTE* chainBones = chain.first;
                                int chainLength = chain.second;

                                for (int J = 0; J < chainLength - 1; J++)
                                {
                                    Actor = ReadUIntPtr(ActorList + (i * 0x8));
                                    if (!Actor) continue;

                                    acknowledgedPawn = ReadUIntPtr(playerController + APlayerController::AcknowledgedPawn);
                                    if (!acknowledgedPawn) { LogError("acknowledgedPawn == 0\n"); return; }

                                    Actor = ReadUIntPtr(ActorList + (i * 0x8));
                                    if (!Actor) continue;

                                    healthComponent = ReadUIntPtr(Actor + AAthenaCharacter::HealthComponent);
                                    if (!healthComponent)
                                        break;

                                    health = ReadFloat(healthComponent + UHealthComponent::CurrentHealthInfo);
                                    maxHealth = ReadFloat(healthComponent + UHealthComponent::MaxHealth);
                                    if (maxHealth <= 0.0f || health <= 0.0f)
                                        break;

                                    int boneA = chainBones[J];
                                    int boneB = chainBones[J + 1];

                                    if (boneA < 0 || boneB < 0 || boneA >= 125 || boneB >= 125)
                                        continue;

                                    if (!boneVisible[boneA] || !boneVisible[boneB])
                                        continue;

                                    drawList->AddLine(
                                        ImVec2(boneScreen[boneA].x, boneScreen[boneA].y),
                                        ImVec2(boneScreen[boneB].x, boneScreen[boneB].y),
                                        IM_COL32(255, 0, 0, 255),
                                        2.0f
                                    );
                                }
                            }
                        }
                        catch (...)
                        {
                            continue;
                        }
                    }
                }
            }
        }

        
        
        if (features::aimbot)
        {
            if (GetAsyncKeyState(VK_RBUTTON) & 0x8000)
            {
                Vector3 camRot = ReadVector3(cameraManager + APlayerCameraManager::CameraCache + FCameraCacheEntry::POV + FMinimalViewInfo::Rotation);
                Vector3 camLoc = ReadVector3(cameraManager + APlayerCameraManager::CameraCache + FCameraCacheEntry::POV + FMinimalViewInfo::Location);
                uintptr_t bestTarget = GetClosestActorToCrosshair(TargetsListCache, camLoc, camRot, features::fov_value);

                if (bestTarget)
                {
                    uintptr_t targetRoot = ReadUIntPtr(bestTarget + AActor::RootComponent);
                    Vector3 targetPos = ReadVector3(targetRoot + USceneComponent::WorldLocation);
                    Vector3 camLoc = ReadVector3(
                        cameraManager +
                        APlayerCameraManager::CameraCache +
                        FCameraCacheEntry::POV +
                        FMinimalViewInfo::Location
                    );

                    Vector3 delta = targetPos - camLoc;

                    float hyp = sqrtf(delta.x * delta.x + delta.y * delta.y);

                    Vector3 desiredRot;
                    desiredRot.x = atan2f(delta.z, hyp) * (180.0f / PI);
                    desiredRot.y = atan2f(delta.y, delta.x) * (180.0f / PI);
                    desiredRot.z = 0.0f;

                    Vector3 currentRot = ReadVector3(playerController + APlayerController::ControlRot);
                    Vector3 aimDelta;
                    aimDelta.x = NormalizeAngle(desiredRot.x - currentRot.x);
                    aimDelta.y = NormalizeAngle(desiredRot.y - currentRot.y);

                    float gameSens = 1.2f;
                    float baseSens = 25.0f;

                    float sensFactor = baseSens / gameSens;

                    int mouseX = static_cast<int>(aimDelta.y * sensFactor);
                    int mouseY = static_cast<int>(-aimDelta.x * sensFactor);

                    mouseX = std::clamp(mouseX, -1000, 1000);
                    mouseY = std::clamp(mouseY, -1000, 1000);

                    MoveMouse(mouseX, mouseY);
                }
            }
        }
    }
    catch (const std::exception& e) {
        LogError(std::string("Exception: ") + e.what());
    };
}