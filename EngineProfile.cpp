#include "pch.h"
#include "EngineProfile.h"
namespace Mafia::Profile {
static_assert(sizeof(void*) == 4, "Mafia.SetupDisplay requires Win32/x86.");
bool MatchesImage(const u8* base, u32 timestamp, u32 imageSize) noexcept {
    if (!base) return false;
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
    if (dos->e_magic != IMAGE_DOS_SIGNATURE || dos->e_lfanew < static_cast<LONG>(sizeof(IMAGE_DOS_HEADER)) || dos->e_lfanew > 0x1000) return false;
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS32*>(base + dos->e_lfanew);
    return nt->Signature == IMAGE_NT_SIGNATURE &&
        nt->FileHeader.Machine == IMAGE_FILE_MACHINE_I386 &&
        nt->OptionalHeader.Magic == IMAGE_NT_OPTIONAL_HDR32_MAGIC &&
        nt->FileHeader.TimeDateStamp == timestamp && nt->OptionalHeader.SizeOfImage == imageSize;
}
bool IsGame(const u8* base) noexcept {
    if (!base) return false;
    wchar_t path[1024]{};
    constexpr DWORD capacity = static_cast<DWORD>(sizeof(path) / sizeof(path[0]));
    const DWORD n = GetModuleFileNameW(reinterpret_cast<HMODULE>(const_cast<u8*>(base)), path, capacity);
    if (!n || n >= capacity) return false;
    const wchar_t* name = path;
    for (DWORD i = 0; i < n; ++i) if (path[i] == L'\\' || path[i] == L'/') name = path + i + 1;
    return CompareStringOrdinal(name, -1, L"Game.exe", -1, TRUE) == CSTR_EQUAL;
}
}