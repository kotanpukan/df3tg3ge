#pragma once
#include <Windows.h>

//3.5.2

static const uintptr_t GWorld = 0x8C6EB90;
static const uintptr_t GNames = 0x8B92D68;
static const uintptr_t GObjects = 0x8B96EF0 - 0x8;
static const uintptr_t ComponentToWorld = 0x140;
static const uintptr_t BoneArray = 0x5C8;

struct UWorld
{
    static const uintptr_t PersistentLevel = 0x60;
    static const uintptr_t OwningGameInstance = 0x250;
    static const uintptr_t GameState = 0x40;
};

struct ULevel
{
    static const uintptr_t Actors = 0xa0;
};

struct AActor
{
    static const uintptr_t RootComponent = 0x160;
    static const uintptr_t Children = 0x150;
};

struct USceneComponent
{
    static const uintptr_t WorldLocation = 0x11C;
    static const uintptr_t WorldTransform= 0x1C0;
};

struct UGameInstance
{
    static const uintptr_t LocalPlayers = 0x38;
};

struct UPlayer
{
    static const uintptr_t PlayerController = 0x30;
};

struct APlayerController
{
    static const uintptr_t AcknowledgedPawn = 0x410;
    static const uintptr_t PlayerCameraManager = 0x430;
    static const uintptr_t ControlRot = 0x3d0;
};

struct OnlineAthenaPlayerController
{
    static const uintptr_t IdleDisconnectEnabled = 0x1a71;
};

struct APawn
{
    static const uintptr_t PlayerState = 0x3C0;
};

struct APlayerState
{
    static const uintptr_t PlayerName = 0x3A8;
};

struct AAthenaCharacter
{
    static const uintptr_t WieldedItemComponent = 0x870;    
    static const uintptr_t HealthComponent = 0x8A0;
    static const uintptr_t ActionStateCreatorDefinition = 0x7c0;
};

struct UHealthComponent
{
    static const uintptr_t MaxHealth = 0xD0;
    static const uintptr_t CurrentHealthInfo = 0xD4;
};

struct FCurrentHealthInfo
{
    static const uintptr_t Health = 0x0;
};

struct AAthenaPlayerCharacter
{
    static const uintptr_t CameraFOVWhenSprinting = 0xF50;
};

struct UWieldedItemComponent
{
    static const uintptr_t CurrentlyWieldedItem = 0x2E0;
};

struct AProjectileWeapon
{
    static const uintptr_t WeaponParameters = 0x848;
};

struct WeaponParameters
{
    static const uintptr_t InAimFOV = 0x198;
    static const uintptr_t EquipDuration = 0xC;
    static const uintptr_t IntoAimingDuration = 0x10;
    static const uintptr_t RecoilDuration = 0x14;
    static const uintptr_t ReloadDuration = 0x18;
    static const uintptr_t InaccuracySeed = 0x54;
    static const uintptr_t ProjectileDistributionMaxAngle = 0x58;
    static const uintptr_t SecondsUntilZoomStarts = 0x178;
    static const uintptr_t AmmoParams = 0x80;
    static const uintptr_t HipFireProjectileShotParams = 0x1C;
    static const uintptr_t AimDownSightsProjectileShotParams = 0x38;
};

struct AthenaGameState
{
    static const uintptr_t ProjectileCooldownService = 0x808;
    static const uintptr_t StormService = 0x5c8;
};

struct ProjectileCooldownServiceSettings
{
    static const uintptr_t ProjectileCooldownTime = 0x38;
};

struct ProjectileCooldownService
{
    static const uintptr_t ProjectileCooldownServiceSettings = 0x3C8;
};

struct APlayerCameraManager
{
    static const uintptr_t CameraCache = 0x410;
    static const uintptr_t DefaultFOV = 0x3b8;
};

struct FCameraCacheEntry
{
    static const uintptr_t POV = 0x10;
};

struct FMinimalViewInfo
{
    static const uintptr_t Location = 0x0;
    static const uintptr_t Rotation = 0xC;
    static const uintptr_t FOV = 0x28;
};

struct HumanoidActionStateCreatorDefinition
{
    static const uintptr_t LeaveGhostShipParams = 0x920;
    static const uintptr_t DeadParams = 0x870;
};

struct DeadActionStateParams
{
    static const uintptr_t FadeColour = 0x10;
    static const uintptr_t DeathCameraBlackFadeColour = 0x34;
};

struct LeaveGhostShipActionStateParams
{
    static const uintptr_t FadeColour = 0x10;
};

struct LinearColor
{
    static const uintptr_t R = 0x0;
    static const uintptr_t G = 0x4;
    static const uintptr_t B = 0x8;
    static const uintptr_t A = 0xc;
};

struct LightingController
{
    static const uintptr_t Fog = 0x778;
    static const uintptr_t UnderwaterFog = 0x780;
};