# Mafia.SetupDisplay

![Version](https://img.shields.io/badge/version-1.1.9-blue)
![Status](https://img.shields.io/badge/status-EOL-orange)
![Platform](https://img.shields.io/badge/platform-Win32-lightgrey)
![Language](https://img.shields.io/badge/language-C%2B%2B23-blue)

Native display enhancements for Mafia: The City of Lost Heaven (2002).

An independent ASI plugin designed to operate alongside Mafia FusionFix,
correcting native display limitations and extending Setup.exe.

## Features

- Native refresh-rate support above 255 Hz.
- Corrected Setup.exe refresh-rate serialization.
- Corrected LS3DF.dll refresh-rate handling.
- Validated 280 Hz exclusive fullscreen operation.
- Restored intro movie playback in the tested configuration.
- Automatic widescreen loading screens.
- Native Borderless Fullscreen.
- Native Borderless Windowed.
- Persistent native display settings.
- Automatic FusionFix configuration adjustment.
- Hardware-independent calculations.
- Native executable signature verification.

## Display modes

| Mode | Fullscreen | Borderless Fullscreen | Borderless Windowed |
| --- | --- | --- | --- |
| Windowed | Off | Off | Off |
| Exclusive Fullscreen | On | Off | Disabled |
| Borderless Fullscreen | On | On | Disabled |
| Borderless Windowed | Off | Off | On |

Both borderless modes inherit the desktop refresh rate.

## Requirements

- Mafia (2002).
- Supported Steam/Mafia 1.2 executable signatures.
- Compatible Mafia FusionFix installation.
- Ultimate ASI Loader or compatible ASI loader.

Compatibility with untested executable versions and newer FusionFix
WindowMode implementations is not guaranteed.

## Installation

1. Download the release archive.
2. Close Mafia and Setup.exe.
3. Extract the archive into the Mafia game directory.
4. Execute Install.Setup.bat.
5. Open Setup.exe.
6. Configure the desired display mode.
7. Select Save & Exit.
8. Launch Mafia normally.

The installer verifies and patches Setup.exe locally, creates backups,
and validates the matching ASI checksum.

It also adjusts the following FusionFix configuration:

    [MAIN]
    BorderlessWindowed = 0

Do not re-enable FusionFix's legacy BorderlessWindowed option while
using the native display-mode controls.

## Release contents

    Mafia.SetupDisplay.v1.1.9.zip
    |-- Install.Setup.bat
    |-- scripts/
        |-- Mafia.SetupDisplay.asi

No original game executables are distributed.
Python is not required by end users.

## Building from source

Requirements:

- Visual Studio 2026.
- MSVC v145.
- Windows SDK.
- C++23.
- Python 3 with the Windows py launcher.

Open Mafia.SetupDisplay.slnx.

Select Release and x86 (Win32), then rebuild the solution.

The post-build process automatically generates:

- Mafia.SetupDisplay.asi
- Install.Setup.bat
- Mafia.SetupDisplay.Test.zip

See [INSTALLER.md](INSTALLER.md) for additional information.

## Technical overview

Two independent native refresh-rate truncation operations are corrected
without expanding the original settings structure.

Loading-screen geometry is temporarily transformed during rendering
and restored afterward.

The additional display modes use the existing native settings record.

Intro movie playback recovered during corrected fullscreen testing.
No independent FMV decoder replacement is included.

## Validation

- 2560 x 1440 at 280 Hz.
- Exclusive fullscreen stability.
- Intro movie playback.
- Full-width loading screens.
- All four native display modes.
- Display settings persistence.
- Coexistence with the tested FusionFix installation.

Additional hardware and executable revisions may require validation.

## Investigation

The reference directory contains the original investigation,
reference implementation and regression tests.

The active runtime implementation is maintained in C++23.

## Development status

**Version 1.1.9 - EOL**

Active feature development has concluded.

Maintenance may resume if confirmed bugs or compatibility regressions
require further updates.

## Credits

- Gxbbykko - Investigation, development and runtime validation.
- ThirteenAG - Mafia FusionFix and Ultimate ASI Loader.
- Illusion Softworks - Original Mafia game and engine.

Mafia.SetupDisplay is an independent community modification,
not an official FusionFix release.

## License

See [LICENSE](LICENSE).