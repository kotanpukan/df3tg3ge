#include "cheat.h"
#include "menu.h"
#include "features.h"
#include <windows.h>
#include <dwmapi.h>
#include <d3d11.h>
#include "ImGui/imgui.h"
#include "ImGui/imgui_impl_dx11.h"
#include "ImGui/imgui_impl_win32.h"
#include "directx.h"

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dwmapi.lib")

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

void CreateConsole()
{
    AllocConsole();

    FILE* fp;
    freopen_s(&fp, "CONOUT$", "w", stdout);

    freopen_s(&fp, "CONIN$", "r", stdin);

    freopen_s(&fp, "CONOUT$", "w", stderr);

    std::cout.clear();
    std::cerr.clear();
    std::cin.clear();

    std::cout << "[+] Console allocée !" << std::endl;
}

void ResizeSwapChain(IDXGISwapChain* swapChain, ID3D11Device* device, ID3D11RenderTargetView** renderTargetView, int width, int height) {
    if (*renderTargetView) {
        (*renderTargetView)->Release();
        *renderTargetView = nullptr;
    }

    swapChain->ResizeBuffers(0, width, height, DXGI_FORMAT_UNKNOWN, 0);

    ID3D11Texture2D* backBuffer = nullptr;
    swapChain->GetBuffer(0, IID_PPV_ARGS(&backBuffer));
    device->CreateRenderTargetView(backBuffer, nullptr, renderTargetView);
    backBuffer->Release();
}

bool IsGameInForeground(HWND gameWindow) {
    return GetForegroundWindow() == gameWindow;
}

LRESULT CALLBACK window_procedure(HWND window, UINT message, WPARAM w_param, LPARAM l_param) {
    if (ImGui_ImplWin32_WndProcHandler(window, message, w_param, l_param))
        return 0L;

    switch (message) {
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0L;
    }
    return DefWindowProc(window, message, w_param, l_param);
}

INT WINAPI WinMain(HINSTANCE instance, HINSTANCE, PSTR, int cmd_show) {

    HANDLE hMutex = CreateMutexA(nullptr, TRUE, "Global\\SotExt");
    if (GetLastError() == ERROR_ALREADY_EXISTS) {
        CloseHandle(hMutex);
        MessageBoxA(nullptr, "SotExt is alrady running", "Error", MB_ICONERROR);
        return 0;
    }

    CreateConsole();

    HWND gameWindow = FindWindow(NULL, L"Sea of Thieves");

    if (!gameWindow) {
        MessageBoxA(NULL, "Sea of Thieves not found", "error", MB_ICONERROR);
        return 1;
    }

    //Cheat::InitCheat();

    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(WNDCLASSEXW);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = window_procedure;
    wc.hInstance = instance;
    wc.lpszClassName = L"SotExt Overlay Class";
    RegisterClassExW(&wc);

    RECT gameRect;
    GetWindowRect(gameWindow, &gameRect);
    int screenWidth = gameRect.right - gameRect.left;
    int screenHeight = gameRect.bottom - gameRect.top;


    HWND window = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_LAYERED | WS_EX_TRANSPARENT,
        wc.lpszClassName,
        L"Overlay",
        WS_POPUP,
        gameRect.left, gameRect.top,
        screenWidth, screenHeight,
        nullptr,
        nullptr,
        wc.hInstance,
        nullptr
    );


    SetLayeredWindowAttributes(window, RGB(0, 0, 0), 255, LWA_ALPHA);

    RECT client_area{};
    GetClientRect(window, &client_area);
    RECT window_area{};
    GetWindowRect(window, &window_area);
    POINT diff{};
    ClientToScreen(window, &diff);
    const MARGINS margins{
        window_area.left + (diff.x - window_area.left),
        window_area.top + (diff.y - window_area.top),
        client_area.right,
        client_area.bottom
    };
    DwmExtendFrameIntoClientArea(window, &margins);

    DXGI_SWAP_CHAIN_DESC sd{};
    sd.BufferDesc.RefreshRate.Numerator = 60U;
    sd.BufferDesc.RefreshRate.Denominator = 1U;
    sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    sd.SampleDesc.Count = 1U;
    sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.BufferCount = 2U;
    sd.OutputWindow = window;
    sd.Windowed = TRUE;
    sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;
    sd.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;

    constexpr D3D_FEATURE_LEVEL levels[2]{ D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_0 };
    ID3D11Device* device{ nullptr };
    ID3D11DeviceContext* device_context{ nullptr };
    IDXGISwapChain* swap_chain{ nullptr };
    ID3D11RenderTargetView* render_target_view{ nullptr };
    D3D_FEATURE_LEVEL level{};

    g_Renderer.Init(device, device_context);

    D3D11CreateDeviceAndSwapChain(
        nullptr,
        D3D_DRIVER_TYPE_HARDWARE,
        nullptr,
        0U,
        levels,
        2U,
        D3D11_SDK_VERSION,
        &sd,
        &swap_chain,
        &device,
        &level,
        &device_context
    );

    ID3D11Texture2D* back_buffer{ nullptr };
    swap_chain->GetBuffer(0, IID_PPV_ARGS(&back_buffer));
    device->CreateRenderTargetView(back_buffer, nullptr, &render_target_view);
    back_buffer->Release();

    ShowWindow(window, cmd_show);
    UpdateWindow(window);

    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = nullptr;
    ImGui::StyleColorsDark();
    ImGui_ImplWin32_Init(window);
    ImGui_ImplDX11_Init(device, device_context);

    bool running = true;
    RECT lastRect = { 0 };
    bool wasIconic = false;

    while (running) {

        if (!IsWindow(gameWindow)) {
            std::cout << "[!] Sea of Thieves closed. Cheat will stop..." << std::endl;
            running = false;
            continue;
        }

        MSG msg;
        while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
            if (msg.message == WM_QUIT)
                running = false;
        }

        if (GetAsyncKeyState(VK_INSERT) & 1) {
            Menu::isOpen = !Menu::isOpen;

            LONG ex = GetWindowLong(window, GWL_EXSTYLE);
            if (Menu::isOpen) {
                LONG ex = GetWindowLong(window, GWL_EXSTYLE);
                ex &= ~WS_EX_TRANSPARENT;
                SetWindowLong(window, GWL_EXSTYLE, ex);

                ShowWindow(window, SW_SHOW);
                SetWindowPos(window, HWND_TOPMOST, 0, 0, 0, 0,
                    SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
            }
            else {
                LONG ex = GetWindowLong(window, GWL_EXSTYLE);
                ex |= WS_EX_TRANSPARENT;
                SetWindowLong(window, GWL_EXSTYLE, ex);
            }

            RECT overlayRect;
            GetWindowRect(window, &overlayRect);
            int centerX = (overlayRect.left + overlayRect.right) / 2;
            int centerY = (overlayRect.top + overlayRect.bottom) / 2;

            SetCursorPos(centerX, centerY);

            INPUT input[2] = { 0 };
            input[0].type = INPUT_MOUSE;
            input[0].mi.dwFlags = MOUSEEVENTF_LEFTDOWN;
            input[1].type = INPUT_MOUSE;
            input[1].mi.dwFlags = MOUSEEVENTF_LEFTUP;
            SendInput(2, input, sizeof(INPUT));

        }

        RECT currentRect;
        if (GetWindowRect(gameWindow, &currentRect)) {
            RECT clientRect;
            GetClientRect(gameWindow, &clientRect);

            POINT topLeft = { clientRect.left, clientRect.top };
            ClientToScreen(gameWindow, &topLeft);

            int overlayWidth = clientRect.right - clientRect.left;
            int overlayHeight = clientRect.bottom - clientRect.top;

            RECT newRect = {
                topLeft.x,
                topLeft.y,
                topLeft.x + overlayWidth,
                topLeft.y + overlayHeight
            };

            if (memcmp(&newRect, &lastRect, sizeof(RECT)) != 0) {
                MoveWindow(window, topLeft.x, topLeft.y, overlayWidth, overlayHeight, TRUE);
                ResizeSwapChain(swap_chain, device, &render_target_view, overlayWidth, overlayHeight);
                lastRect = newRect;
            }

            bool isIconic = IsIconic(gameWindow);
            if (isIconic != wasIconic) {
                ShowWindow(window, isIconic ? SW_HIDE : SW_SHOW);
                wasIconic = isIconic;
            }

            bool isGameForeground = IsGameInForeground(gameWindow);
            if (isGameForeground) {
                SetWindowPos(window, HWND_TOPMOST, 0, 0, 0, 0,
                    SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
            }
            else {
                SetWindowPos(window, HWND_NOTOPMOST, 0, 0, 0, 0,
                    SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
            }
        }

        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();

        //Cheat::RefreshCheat();
        Menu::RenderHUD();
        Menu::RenderCrosshair();
        Menu::RenderMenu();        

        ImGui::Render();
        const float clearColor[4]{ 0, 0, 0, 0 };
        D3D11_VIEWPORT vp{};
        vp.Width = static_cast<FLOAT>(lastRect.right - lastRect.left);
        vp.Height = static_cast<FLOAT>(lastRect.bottom - lastRect.top);
        vp.MinDepth = 0.0f;
        vp.MaxDepth = 1.0f;
        vp.TopLeftX = 0;
        vp.TopLeftY = 0;
        device_context->RSSetViewports(1, &vp);
        device_context->OMSetRenderTargets(1, &render_target_view, nullptr);
        device_context->ClearRenderTargetView(render_target_view, clearColor);
        ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
        swap_chain->Present(1, 0);
    }

    ImGui_ImplWin32_Shutdown();
    ImGui_ImplDX11_Shutdown();
    ImGui::DestroyContext();
    render_target_view->Release();
    swap_chain->Release();
    device_context->Release();
    device->Release();
    DestroyWindow(window);
    UnregisterClassW(wc.lpszClassName, wc.hInstance);
    return 0;
}