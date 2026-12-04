#include "pch.h"
#include "Initialization.h"
#include "EngineProfile.h"
#include "Diagnostics.h"
#include "RefreshRate.h"
#include "DisplayModes.h"
#include "LoadingScreens.h"
namespace Mafia {
void Initialize() noexcept {
    using namespace Profile;
    auto* g = reinterpret_cast<u8*>(GetModuleHandleW(nullptr));
    if (!IsGame(g)) return;
    if (!MatchesImage(g, GameTimestamp, GameImageSize)) {
        Diagnostics::Log("Mafia.SetupDisplay: unsupported Game.exe; skipped\n");
        return;
    }
    auto* l = reinterpret_cast<u8*>(GetModuleHandleW(L"LS3DF.dll"));
    if (MatchesImage(l, LS3DFTimestamp, LS3DFImageSize)) {
        RefreshRate::Install(g, l);
        DisplayModes::Install(g, l);
    } else {
        Diagnostics::Log("Mafia.SetupDisplay: LS3DF absent or unsupported; display patches skipped\n");
    }
    LoadingScreens::Install(g);
}
}