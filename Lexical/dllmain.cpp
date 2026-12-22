#include <Windows.h>
#include "Client/Client.h"
#include "Renderer/D2D.h"
#include "Renderer/MCR.h"
#ifdef _DEBUG
#include <cstdio>
#endif

void setWindowTitle(const std::wstring& title) {
    HWND hwnd = FindWindowW(L"Bedrock", nullptr);
    if (!hwnd) {
        hwnd = FindWindowW(nullptr, L"Minecraft");
    }
    if (hwnd) {
        SetWindowTextW(hwnd, title.empty() ? L"Minecraft" : title.c_str());
    }
}

DWORD WINAPI initClient(LPVOID lpParameter) {
#ifdef _DEBUG
    AllocConsole();
    FILE* fOut = nullptr;
    FILE* fErr = nullptr;
    FILE* fIn = nullptr;
    freopen_s(&fOut, "CONOUT$", "w", stdout);
    freopen_s(&fErr, "CONOUT$", "w", stderr);
    freopen_s(&fIn, "CONIN$", "r", stdin);
    SetConsoleTitleA("Lexical Debug");
#endif
    setWindowTitle(L"");

    Client::init();

    setWindowTitle(L"Lexical Client");

    while (Client::isInitialized()) {
        ModuleManager::onClientTick();
        Sleep(50);
    }

    Sleep(25);

#ifdef _DEBUG
    FreeConsole();
#endif

    FreeLibraryAndExitThread((HMODULE)lpParameter, 1);
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved) {
    switch (ul_reason_for_call) {
    case DLL_PROCESS_ATTACH:
        CreateThread(0, 0, (LPTHREAD_START_ROUTINE)initClient, hModule, 0, 0);
        break;
    case DLL_PROCESS_DETACH:
        HookManager::shutdown();
        ModuleManager::shutdown();
        CommandManager::shutdown();
        D2D::Clean();

        Client::DisplayClientMessage("%sEjected", MCTF::RED);
        break;
    }
    return TRUE;
}

