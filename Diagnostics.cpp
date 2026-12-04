#include "pch.h"
#include "Diagnostics.h"
namespace Mafia::Diagnostics {
void Log(const char* message) noexcept { OutputDebugStringA(message); }
}