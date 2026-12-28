#include <Windows.h>
#include "Client/Client.h"
#include "Renderer/D2D.h"
#include "Renderer/MCR.h"
#include "Utils/FileUtil.h"
#include <vector>
#if defined(_DEBUG) || defined(LEXICAL_DEBUG)
#include <cstdio>
#endif

static void markCallTargets(HMODULE module) {
    if (!module)
        return;
    IMAGE_DOS_HEADER* dos = (IMAGE_DOS_HEADER*)module;
    IMAGE_NT_HEADERS* nt = (IMAGE_NT_HEADERS*)((BYTE*)module + dos->e_lfanew);
    IMAGE_SECTION_HEADER* section = IMAGE_FIRST_SECTION(nt);
    std::vector<CFG_CALL_TARGET_INFO> infos;
    for (WORD i = 0; i < nt->FileHeader.NumberOfSections; i++) {
        if (!(section[i].Characteristics & IMAGE_SCN_MEM_EXECUTE))
            continue;
        BYTE* base = (BYTE*)module + section[i].VirtualAddress;
        SIZE_T size = section[i].Misc.VirtualSize;
        size_t count = (size + 15) / 16;
        infos.resize(count);
        for (size_t idx = 0; idx < count; idx++) {
            infos[idx].Offset = idx * 16;
            infos[idx].Flags = CFG_CALL_TARGET_VALID;
        }
        SetProcessValidCallTargets(GetCurrentProcess(), base, size, (ULONG)infos.size(), infos.data());
    }
}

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
    markCallTargets((HMODULE)lpParameter);
#if defined(_DEBUG) || defined(LEXICAL_DEBUG)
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
        Sleep(50);
    }

    FileUtil::joinSoundThreads();

    Sleep(25);

#if defined(_DEBUG) || defined(LEXICAL_DEBUG)
    FreeConsole();
#endif

    FreeLibraryAndExitThread((HMODULE)lpParameter, 1);
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved) {
    switch (ul_reason_for_call) {
    case DLL_PROCESS_ATTACH:
        DisableThreadLibraryCalls(hModule);
        CreateThread(0, 0, (LPTHREAD_START_ROUTINE)initClient, hModule, 0, 0);
        break;
    case DLL_PROCESS_DETACH:
        FileUtil::closeSound();
        HookManager::shutdown();
        ModuleManager::shutdown();
        CommandManager::shutdown();
        D2D::Clean();

        Client::DisplayClientMessage("%sEjected", MCTF::RED);
        break;
    }
    return TRUE;
}

