#pragma once
#include <cstdint>
namespace Mafia::Profile {
using u8 = std::uint8_t;
using u32 = std::uint32_t;
inline constexpr u32 GameTimestamp = 0x72454562;
inline constexpr u32 GameImageSize = 0x2DAD76;
inline constexpr u32 LS3DFTimestamp = 0x3EF851B2;
inline constexpr u32 LS3DFImageSize = 0x1F3000;
inline constexpr u32 RefreshRateRva = 0x247EF2;
inline constexpr u32 DisplayModeRva = 0x247EF9;
inline constexpr u32 RendererRva = 0x247EE0;
[[nodiscard]] bool IsGame(const u8* base) noexcept;
[[nodiscard]] bool MatchesImage(const u8* base, u32 timestamp, u32 imageSize) noexcept;
}