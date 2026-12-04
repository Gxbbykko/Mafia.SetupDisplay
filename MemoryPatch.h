#pragma once
#include "EngineProfile.h"
#include <Windows.h>
namespace Mafia::Patch {
using Profile::u8;
using Profile::u32;
struct PatchOp { u8* dst; const u8* src; u32 n; DWORD old; };
[[nodiscard]] bool same(const u8* a, const u8* b, u32 n) noexcept;
[[nodiscard]] bool apply_all(PatchOp* ops, int count) noexcept;
void put32(u8* p, u32 x) noexcept;
}