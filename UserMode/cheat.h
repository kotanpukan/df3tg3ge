#pragma once
#include "SDK/SDK.h"
#include "utils.h"

class Cheat {
public:
	static void InitCheat();
	static void RefreshCheat();

	static uintptr_t BaseAddress;
	static uintptr_t GWorldAddress;
	static uintptr_t GNamesAddress;
	static uintptr_t GObjectsAddress;
};