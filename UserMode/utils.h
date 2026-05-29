#pragma once
#include "driver_com.h"

#include <dwmapi.h>
#include <d3d11.h>
#include "ImGui/imgui.h"
#include "ImGui/imgui_impl_dx11.h"
#include "ImGui/imgui_impl_win32.h"
#include "SDK/ue4/UE4.h"

#include <string>
#include <vector>
#include <iostream>
#include <stdexcept>
#include <cstdint>
#include <xmmintrin.h>
#include <emmintrin.h>

#define Assert( _exp ) ((void)0)
#define PI 3.14159265358979323846f

inline bool Vector3Equal(const Vector3& a, const Vector3& b, float epsilon = 0.001f)
{
    return (std::fabs(a.x - b.x) < epsilon) &&
        (std::fabs(a.y - b.y) < epsilon) &&
        (std::fabs(a.z - b.z) < epsilon);
}

inline bool WriteFloat(uintptr_t address, float value) {

    unsigned char buffer[sizeof(float)];
    std::memcpy(buffer, &value, sizeof(float));

    void* unmanagedPointer = std::malloc(sizeof(float));
    if (!unmanagedPointer)
        return false;

    std::memcpy(unmanagedPointer, buffer, sizeof(float));

    bool result = comDriver::WriteMemory(
        reinterpret_cast<uintptr_t>(unmanagedPointer),
        address,
        sizeof(float)
    );

    std::free(unmanagedPointer);
    return result;
}

inline bool WriteVector3(uintptr_t address, const Vector3& value)
{
    void* unmanagedPointer = std::malloc(sizeof(Vector3));
    if (!unmanagedPointer)
        return false;

    std::memcpy(unmanagedPointer, &value, sizeof(Vector3));

    bool result = comDriver::WriteMemory(
        reinterpret_cast<uintptr_t>(unmanagedPointer),
        address,
        sizeof(Vector3)
    );

    std::free(unmanagedPointer);
    return result;
}

inline bool WriteByte(uintptr_t address, uint8_t value)
{
    void* unmanagedPointer = std::malloc(sizeof(uint8_t));
    if (!unmanagedPointer)
        return false;

    std::memcpy(unmanagedPointer, &value, sizeof(uint8_t));

    bool result = comDriver::WriteMemory(
        reinterpret_cast<uintptr_t>(unmanagedPointer),
        address,
        sizeof(uint8_t)
    );

    std::free(unmanagedPointer);
    return result;
}

inline uintptr_t ReadUIntPtr(uintptr_t address)
{
    uintptr_t value = 0;

    if (!comDriver::ReadMemory(
        address,
        reinterpret_cast<uintptr_t>(&value),
        sizeof(value)
    ))
    {
        std::cerr << "[-] Failed to read uintptr_t at 0x"
            << std::hex << address << std::dec << std::endl;
        throw std::runtime_error("ReadUIntPtr: DeviceIoControl failed");
    }

    return value;
}

inline float ReadFloat(uintptr_t address)
{
    float value = 0.0f;

    if (!comDriver::ReadMemory(
        address,
        reinterpret_cast<uintptr_t>(&value),
        sizeof(value)
    ))
    {
        std::cerr << "[-] Failed to read float at 0x"
            << std::hex << address << std::dec << std::endl;
        throw std::runtime_error("ReadFloat: DeviceIoControl failed");
    }

    return value;
}

inline uint8_t ReadByte(uintptr_t address)
{
    uint8_t value = 0;

    if (!comDriver::ReadMemory(
        address,
        reinterpret_cast<uintptr_t>(&value),
        sizeof(value)
    ))
    {
        std::cerr << "[-] Failed to read byte at 0x"
            << std::hex << address << std::dec << std::endl;
        throw std::runtime_error("ReadByte: DeviceIoControl failed");
    }

    return value;
}

inline Vector3 ReadVector3(uintptr_t address)
{
    Vector3 value{ 0.f, 0.f, 0.f };

    if (!comDriver::ReadMemory(
        address,
        reinterpret_cast<uintptr_t>(&value),
        sizeof(Vector3)
    ))
    {
        std::cerr << "[-] Failed to read Vector3 at 0x"
            << std::hex << address << std::dec << std::endl;
        throw std::runtime_error("ReadVector3: DeviceIoControl failed");
    }

    return value;
}

inline int ReadInt(uintptr_t address)
{
    int value = 0;

    if (!comDriver::ReadMemory(
        address,
        reinterpret_cast<uintptr_t>(&value),
        sizeof(value)
    ))
    {
        std::cerr << "[-] Failed to read int at 0x"
            << std::hex << address << std::dec << std::endl;
        throw std::runtime_error("ReadInt: DeviceIoControl failed");
    }

    return value;
}

inline FTransform ReadTransform(uintptr_t address)
{
    FTransform value{};

    if (!comDriver::ReadMemory(
        address,
        reinterpret_cast<uintptr_t>(&value),
        sizeof(FTransform)
    ))
    {
        std::cerr << "[-] Failed to read FTransform at 0x"
            << std::hex << address << std::dec << std::endl;
        throw std::runtime_error("ReadTransform: DeviceIoControl failed");
    }

    return value;
}

inline FMatrix ReadFMatrix(uintptr_t address)
{
    FMatrix value{};

    if (!comDriver::ReadMemory(
        address,
        reinterpret_cast<uintptr_t>(&value),
        sizeof(FMatrix)
    ))
    {
        std::cerr << "[-] Failed to read FTransform at 0x"
            << std::hex << address << std::dec << std::endl;
        throw std::runtime_error("ReadTransform: DeviceIoControl failed");
    }

    return value;
}

inline uint64_t ReadUInt64(uintptr_t address)
{
    uint64_t value = 0;

    if (!comDriver::ReadMemory(
        address,
        reinterpret_cast<uintptr_t>(&value),
        sizeof(value)
    ))
    {
        std::cerr << "[-] Failed to read uint32_t at 0x"
            << std::hex << address << std::dec << std::endl;
        throw std::runtime_error("ReadUInt32: DeviceIoControl failed");
    }

    return value;
}

inline bool ReadBuffer(uintptr_t address, void* buffer, size_t size)
{
    if (!comDriver::ReadMemory(
        address,
        reinterpret_cast<uintptr_t>(buffer),
        size
    ))
    {
        std::cerr << "[-] Failed to read buffer at 0x"
            << std::hex << address
            << " (" << std::dec << size << " bytes)" << std::endl;
        return false;
    }

    return true;
}

inline std::string ReadString(uintptr_t address, size_t size)
{
    if (size == 0)
        return std::string();

    std::vector<char> buffer(size + 1, '\0');

    if (!comDriver::ReadMemory(
        address,
        reinterpret_cast<uintptr_t>(buffer.data()),
        size
    ))
    {
        std::cerr << "[-] Failed to read string at 0x"
            << std::hex << address
            << " (" << std::dec << size << " bytes)" << std::endl;

        throw std::runtime_error("ReadString: DeviceIoControl failed");
    }

    return std::string(buffer.data());
}

inline std::string ReadFString(uintptr_t address)
{
    uintptr_t dataPtr = ReadUIntPtr(address);
    if (!dataPtr)
        return std::string();

    int32_t length = ReadInt(address + 0x8);
    if (length <= 0 || length > 256)
        return std::string();

    std::vector<wchar_t> buffer(length + 1, L'\0');
    if (!comDriver::ReadMemory(
        dataPtr,
        reinterpret_cast<uintptr_t>(buffer.data()),
        length * sizeof(wchar_t)
    ))
    {
        std::cerr << "[-] Failed to read FString buffer at 0x"
            << std::hex << dataPtr << std::dec << std::endl;
        return std::string();
    }

    std::wstring wstr(buffer.data());
    std::string result(wstr.begin(), wstr.end());
    return result;
}

inline DWORD GetProcessIdByName(const std::wstring& processName)
{
    DWORD pid = 0;
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE)
        return 0;

    PROCESSENTRY32W pe;
    pe.dwSize = sizeof(pe);

    if (Process32FirstW(snap, &pe)) {
        do {
            if (_wcsicmp(pe.szExeFile, processName.c_str()) == 0) {
                pid = pe.th32ProcessID;
                break;
            }
        } while (Process32NextW(snap, &pe));
    }

    CloseHandle(snap);
    return pid;
}

inline void sendSpaceOnce() {
    INPUT in[2] = {};
    in[0].type = INPUT_KEYBOARD;
    in[0].ki.wVk = VK_SPACE;
    in[1].type = INPUT_KEYBOARD;
    in[1].ki.wVk = VK_SPACE;
    in[1].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(2, in, sizeof(INPUT));
}

inline void LogError(std::string message) {
    std::cerr << "[-] " << message << std::endl;
}

inline void Log(std::string message) {
    std::cerr << "[*] " << message << std::endl;
}

inline void LogSucces(std::string message) {
    std::cerr << "[+] " << message << std::endl;
}

inline std::string GetNameFromId(int ID, uintptr_t GNamesAddress) {
    uintptr_t namePtr = ReadUIntPtr(GNamesAddress + int(ID / 0x4000) * 0x8);
    uintptr_t name = ReadUIntPtr(namePtr + 0x8 * int(ID % 0x4000));
    return ReadString(name + 0xC, 64);
}

struct vMatrix
{
    vMatrix() {}
    vMatrix(
        float m00, float m01, float m02, float m03,
        float m10, float m11, float m12, float m13,
        float m20, float m21, float m22, float m23)
    {
        m_flMatVal[0][0] = m00;	m_flMatVal[0][1] = m01; m_flMatVal[0][2] = m02; m_flMatVal[0][3] = m03;
        m_flMatVal[1][0] = m10;	m_flMatVal[1][1] = m11; m_flMatVal[1][2] = m12; m_flMatVal[1][3] = m13;
        m_flMatVal[2][0] = m20;	m_flMatVal[2][1] = m21; m_flMatVal[2][2] = m22; m_flMatVal[2][3] = m23;
    }

    float* operator[](int i) { Assert((i >= 0) && (i < 3)); return m_flMatVal[i]; }
    const float* operator[](int i) const { Assert((i >= 0) && (i < 3)); return m_flMatVal[i]; }
    float* Base() { return &m_flMatVal[0][0]; }
    const float* Base() const { return &m_flMatVal[0][0]; }

    float m_flMatVal[3][4];
};

inline vMatrix Matrix(Vector3 rot, Vector3 origin)
{
    origin = Vector3(0, 0, 0);
    float radPitch = (rot.x * float(PI) / 180.f);
    float radYaw = (rot.y * float(PI) / 180.f);
    float radRoll = (rot.z * float(PI) / 180.f);

    float SP = sinf(radPitch);
    float CP = cosf(radPitch);
    float SY = sinf(radYaw);
    float CY = cosf(radYaw);
    float SR = sinf(radRoll);
    float CR = cosf(radRoll);

    vMatrix matrix;
    matrix[0][0] = CP * CY;
    matrix[0][1] = CP * SY;
    matrix[0][2] = SP;
    matrix[0][3] = 0.f;

    matrix[1][0] = SR * SP * CY - CR * SY;
    matrix[1][1] = SR * SP * SY + CR * CY;
    matrix[1][2] = -SR * CP;
    matrix[1][3] = 0.f;

    matrix[2][0] = -(CR * SP * CY + SR * SY);
    matrix[2][1] = CY * SR - CR * SP * SY;
    matrix[2][2] = CR * CP;
    matrix[2][3] = 0.f;



    return matrix;
}

inline bool WorldToScreen(Vector3 origin, Vector2* out, const Vector3 cameraLocation, const Vector3 cameraRotation, const float fov) {
    Vector3 Screenlocation = Vector3(0, 0, 0);
    Vector3 Rotation = Vector3(cameraRotation.x, cameraRotation.y, cameraRotation.z);
    Vector3 Location = Vector3(cameraLocation.x, cameraLocation.y, cameraLocation.z);

    vMatrix tempMatrix = Matrix(Rotation, Vector3(0, 0, 0));

    Vector3 vAxisX, vAxisY, vAxisZ;

    vAxisX = Vector3(tempMatrix[0][0], tempMatrix[0][1], tempMatrix[0][2]);
    vAxisY = Vector3(tempMatrix[1][0], tempMatrix[1][1], tempMatrix[1][2]);
    vAxisZ = Vector3(tempMatrix[2][0], tempMatrix[2][1], tempMatrix[2][2]);

    Vector3 vDelta = origin - Location;
    Vector3 vTransformed = Vector3(vDelta.Dot(vAxisY), vDelta.Dot(vAxisZ), vDelta.Dot(vAxisX));

    if (vTransformed.z < 1.f)
        vTransformed.z = 1.f;

    auto& io = ImGui::GetIO();
    float FovAngle = fov;
    float ScreenCenterX = io.DisplaySize.x * 0.5f;
    float ScreenCenterY = io.DisplaySize.y * 0.5f;

    out->x = ScreenCenterX + vTransformed.x * (ScreenCenterX / tanf(FovAngle * static_cast<float>(PI) / 360.f)) / vTransformed.z;
    out->y = ScreenCenterY - vTransformed.y * (ScreenCenterX / tanf(FovAngle * static_cast<float>(PI) / 360.f)) / vTransformed.z;


    return true;
}

inline void DrawBox2D_ImGui(float x, float y, float w, float h, ImColor color, float thickness = 1.5f) {
    ImDrawList* drawList = ImGui::GetForegroundDrawList();
    drawList->AddRect(
        ImVec2(x, y),
        ImVec2(x + w, y + h),
        color,
        0.0f,
        0,
        thickness
    );
}

inline void PrintTransform(const FTransform& transform)
{
    std::cout << std::fixed;
    std::cout << "[FTransform]\n";
    std::cout << "  Rotation  (x,y,z,w): "
        << transform.Rotation.X << ", "
        << transform.Rotation.Y << ", "
        << transform.Rotation.Z << ", "
        << transform.Rotation.W << "\n";
    std::cout << "  Translation (x,y,z): "
        << transform.Translation.X << ", "
        << transform.Translation.Y << ", "
        << transform.Translation.Z << "\n";
    std::cout << "  Scale       (x,y,z): "
        << transform.Scale3D.X << ", "
        << transform.Scale3D.Y << ", "
        << transform.Scale3D.Z << "\n";
}

inline void MoveMouse(int x, int y)
{
    INPUT input = { 0 };
    input.type = INPUT_MOUSE;
    input.mi.dx = x;
    input.mi.dy = y;
    input.mi.dwFlags = MOUSEEVENTF_MOVE;
    SendInput(1, &input, sizeof(INPUT));
}

inline float NormalizeAngle(float angle)
{
    while (angle > 180.0f) angle -= 360.0f;
    while (angle < -180.0f) angle += 360.0f;
    return angle;
}

inline uintptr_t GetClosestActorToCrosshair(const std::vector<uintptr_t>& actors, Vector3 camLoc, Vector3 camRot, float fov)
{
    if (actors.empty())
        return 0;

    auto& io = ImGui::GetIO();
    float screenCenterX = io.DisplaySize.x * 0.5f;
    float screenCenterY = io.DisplaySize.y * 0.5f;

    uintptr_t closestActor = 0;
    float bestDistance = FLT_MAX;

    for (uintptr_t actor : actors)
    {
        if (!actor) continue;

        uintptr_t rootComponent = ReadUIntPtr(actor + AActor::RootComponent);
        if (!rootComponent) continue;

        Vector3 worldPos = ReadVector3(rootComponent + USceneComponent::WorldLocation);
        if (worldPos.IsZero()) continue;

        Vector2 screenPos;
        if (!WorldToScreen(worldPos, &screenPos, camLoc, camRot, fov +15 ))
            continue;

        uintptr_t healthComponent = ReadUIntPtr(actor + AAthenaCharacter::HealthComponent);
        if (!healthComponent)
            continue;

        float health = ReadFloat(healthComponent + UHealthComponent::CurrentHealthInfo);
        if (health <= 0.0f)
            continue;

        float dx = screenPos.x - screenCenterX;
        float dy = screenPos.y - screenCenterY;
        float distanceToCrosshair = sqrtf(dx * dx + dy * dy);

        if (distanceToCrosshair < bestDistance)
        {
            bestDistance = distanceToCrosshair;
            closestActor = actor;
        }
    }

    return closestActor;
}

inline Vector3 GetSocketWorldPos(uint64_t meshComponent, int boneIndex)
{
    uintptr_t boneArray = ReadUIntPtr(meshComponent + 0x5C8);
    if (!boneArray)
        boneArray = ReadUIntPtr(meshComponent + 0x5C8 + 0x10);
    if (!boneArray)
        return { 0.f, 0.f, 0.f };

    FTransform boneTransform = ReadTransform(boneArray + boneIndex * sizeof(FTransform));
    FTransform compToWorld = ReadTransform(meshComponent + 0x140);

    /*compToWorld.Scale3D.X *= 0.8;
    compToWorld.Scale3D.Y *= 0.8;
    compToWorld.Scale3D.Z *= 0.8;

    compToWorld.Translation.Z += 30.f;*/

    FMatrix boneM = boneTransform.ToMatrixWithScale();
    FMatrix compM = compToWorld.ToMatrixWithScale();
    FMatrix worldMatrix = boneM * compM;


    Vector3 worldPos;
    worldPos.x = worldMatrix.M[3][0];
    worldPos.y = worldMatrix.M[3][1];
    worldPos.z = worldMatrix.M[3][2];

    return worldPos;
}

const BYTE bodyHead[] = { 4, 5, 6, 51, 7, 6, 80, 7, 8, 9 };
const BYTE neckHandR[] = { 80, 81, 82, 83, 84 };
const BYTE neckHandL[] = { 51, 52, 53, 54, 55 };
const BYTE bodyFootR[] = { 4, 111, 112, 113, 114 };
const BYTE bodyFootL[] = { 4, 106, 107, 108, 109 };

const std::pair<const BYTE*, const BYTE> skeleton[] = {
    { bodyHead,  10 },
    { neckHandR,  5 },
    { neckHandL,  5 },
    { bodyFootR,  5 },
    { bodyFootL,  5 }
};