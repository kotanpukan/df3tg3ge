#pragma once
#include "ioctl.h"

#include <string>
#include <iostream>
#include <cassert>

#define NT_SUCCESS(Status) ((NTSTATUS)(Status) >= 0)

namespace comDriver {

    inline ULONG pid;
    inline HANDLE hDriver;
    inline const wchar_t* driverName = L"\\\\.\\{XorExt}";

    inline bool InitDriver() {
		hDriver = CreateFileW(driverName, 0xC0000000, 3, nullptr, 3, 0, nullptr);
        if (comDriver::hDriver == INVALID_HANDLE_VALUE) {
            std::wcout << L"CreateFileW failed, err = " << GetLastError() << std::endl;
        }
		return hDriver != INVALID_HANDLE_VALUE;
	};

    inline bool CloseDriver() {
		if (hDriver && hDriver != INVALID_HANDLE_VALUE) {
			CloseHandle(hDriver);
			hDriver = nullptr;
			return true;
		}
		return false;
	};

    inline bool ReadMemory(uintptr_t source, uintptr_t destination, uintptr_t size) {

        if (hDriver == nullptr || hDriver == INVALID_HANDLE_VALUE) {
            std::cerr << "ReadMemory: driver handle invalide\n";
            return false;
        }

        if (size == 0) {
            std::cerr << "ReadMemory: taille nulle\n";
            return false;
        }

        KRwRequest req{};
        req.pid = pid;
        req.src = static_cast<ULONGLONG>(source);
        req.dst = static_cast<ULONGLONG>(destination);
        req.size = static_cast<ULONGLONG>(size);

        DWORD bytesReturned = 0;
        BOOL ok = DeviceIoControl(
            hDriver,
            ioctl_read_memory,
            &req,
            static_cast<DWORD>(sizeof(req)),
            nullptr,
            0,
            &bytesReturned,
            nullptr
        );

        if (!ok) {
            DWORD err = GetLastError();
            std::cerr << "DeviceIoControl(IOCTL_ReadMemory) failed. GetLastError() = " << err << "\n";
            return false;
        }

        return true;
    }

    inline bool WriteMemory(uintptr_t source, uintptr_t destination, uintptr_t size) {

        if (hDriver == nullptr || hDriver == INVALID_HANDLE_VALUE) {
            std::cerr << "WriteMemory: driver handle invalide\n";
            return false;
        }

        if (size == 0) {
            std::cerr << "WriteMemory: taille nulle\n";
            return false;
        }

        KRwRequest req{};
        req.pid = pid;
        req.src = static_cast<ULONGLONG>(source);
        req.dst = static_cast<ULONGLONG>(destination);
        req.size = static_cast<ULONGLONG>(size);

        DWORD bytesReturned = 0;
        BOOL ok = DeviceIoControl(
            hDriver,
            ioctl_write_memory,
            &req,
            static_cast<DWORD>(sizeof(req)),
            nullptr,
            0,
            &bytesReturned,
            nullptr
        );

        if (!ok) {
            DWORD err = GetLastError();
            std::cerr << "DeviceIoControl(IOCTL_WriteMemory) failed. GetLastError() = " << err << "\n";
            return false;
        }

        return true;
    }

    inline ULONGLONG GetModuleBase(const std::wstring& moduleName) {
        if (hDriver == nullptr || hDriver == INVALID_HANDLE_VALUE) {
            std::cerr << "GetModuleBase: driver handle invalide\n";
            return 0;
        }

        KGetBaseModuleRequest req{};
        req.pid = pid;
        req.handle = 0;

        if (!moduleName.empty()) {
            wcsncpy_s(req.name, moduleName.c_str(), _TRUNCATE);
        }
        else {
            req.name[0] = L'\0';
        }

        DWORD bytesReturned = 0;
        BOOL ok = DeviceIoControl(hDriver, ioctl_get_module_base, &req, static_cast<DWORD>(sizeof(req)), &req, static_cast<DWORD>(sizeof(req)), &bytesReturned, nullptr);

        if (!ok) {
            DWORD err = GetLastError();
            std::cerr << "DeviceIoControl(IOCTL_GetModuleBase) failed. GetLastError() = " << err << "\n";
            return 0;
        }

        return req.handle;
    }
};