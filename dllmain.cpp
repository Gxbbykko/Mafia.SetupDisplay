#include "pch.h"
#include "Initialization.h"
// Preserve the tested reference's early initialization timing for this port.
BOOL APIENTRY DllMain(HMODULE, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) Mafia::Initialize();
    return TRUE;
}