# ExternalSoT

An external cheat/trainer for **Sea of Thieves** built in C/C++ using a kernel-mode driver and a DirectX 11 overlay. Two-component architecture: a Windows kernel driver handles raw memory read/write via IOCTLs, and a usermode client renders an ImGui overlay on top of the game with features like ESP, aimbot, crosshair, FOV tweaks, and freecam.

> **Disclaimer** — For educational and experimental purposes only.

---

## Stack

- **Driver**: C, WDK (Windows Driver Kit), IOCTL-based kernel ↔ usermode bridge
- **Usermode**: C++, DirectX 11, Dear ImGui, Unreal Engine 4 SDK headers
- **Build**: Visual Studio / MSVC

---

## Features
(its shitty some might wont work at all XD)
- ESP (actors, players)
- Aimbot
- Custom crosshair
- FOV changer
- Freecam
- Weapon tweaks

---

## Honest take on the code quality

The usermode side is, frankly, a mess. Everything is crammed together — window creation, DX11 init, ImGui setup, game reading, and feature rendering all live in the same files with no real separation. Global booleans act as a feature system. Offsets are hardcoded everywhere. Error handling is basically `exit()` or a thrown exception that crashes the whole thing. There are memory leaks in hot paths and dead commented-out code scattered around.

It works. But only barely, and only on the exact game version it was tuned for.

**This is perfectly fine as a first project or a quick experiment.** It's a legitimate way to get hands-on with kernel drivers, Windows internals, DirectX overlays, and Unreal Engine memory layouts — all at once, in a real context. That's valuable. Just don't expect to build anything maintainable on top of this foundation without a significant rewrite.

---

## If you want to take it further

A few things worth fixing if this project goes anywhere serious:

**Architecture**
- Split into proper layers: `driver/` → `memory/` → `sdk/` → `features/` → `ui/`
- No more global state — use a proper config/context struct passed around
- Each feature should be its own self-contained module

**Code quality**
- Replace scattered hardcoded offsets with a centralized, versioned offset table
- Add real error handling — driver comm failures should degrade gracefully, not crash
- Fix the memory leaks in `utils.h` (reuse buffers instead of malloc/free per call)
- Delete commented-out dead code

**Driver side**
- Add proper input validation in the kernel driver (bounds checking, null checks)
- The IOCTL handlers do the bare minimum — one bad pointer and it's a BSOD

**Build & dependencies**
- Move ImGui to a git submodule instead of embedding the full source
- Same for the UE4 SDK headers — keep them out of the main tree

**Portability**
- The window title (`L"Sea of Thieves"`) and driver device name are hardcoded strings — parameterize them
- Offset updates currently require a full recode hunt — a config file or pattern scanner would save a lot of pain
