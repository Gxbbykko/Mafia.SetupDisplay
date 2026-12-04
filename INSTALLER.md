# Setup.exe installer integration

Build the supplied solution in **Release | x86** (project Release | Win32). The post-build event invokes Python 3 through the Windows `py` launcher and uses the actual MSBuild `$(TargetPath)` and `$(TargetDir)`. Install Python 3 with the launcher available to Visual Studio if `py -3 --version` fails. No third-party Python packages are needed.

Every successful link and post-build packaging produces these three files in the actual ASI output directory (normally `Release\`):

- `Mafia.SetupDisplay.asi` — the compiled plugin.
- `Install.Setup.bat` — checksum-bound native Setup.exe installer.
- `Mafia.SetupDisplay.Test.zip` — distributable two-file archive, containing `Install.Setup.bat` and `scripts/Mafia.SetupDisplay.asi`.

The loose BAT is a build artifact, not intended to be executed in the build directory. Extract the test ZIP into the game directory before running the installer there, after Windows validation. Python is a build-time dependency only. End users need no Python or proprietary executable download.

The packaging utility validates the x86 PE32 DLL, hashes its exact bytes, generates the matching installer from the original unchanged template, verifies the ZIP and loose BAT, and replaces the previous generated files. A packaging failure fails the post-build event; do not distribute artifacts from a failed build. An up-to-date build may skip the post-build event: use Rebuild Solution to regenerate missing outputs.

Manual equivalent (adjust the example path to your actual output directory):

```powershell
py -3 .\tools\build_release.py .\Release\Mafia.SetupDisplay.asi --installer .\Release\Install.Setup.bat --output .\Release\Mafia.SetupDisplay.Test.zip --replace
```

The original manual command with no options remains supported and creates `dist/Mafia.SetupDisplay.Test.zip` without overwriting an existing archive.

The installer reconstructs the verified four-mode Setup.exe locally from a recognized stock or prior Setup.exe, validates hashes, preserves backups, and sets `[MAIN] BorderlessWindowed = 0` in `scripts/Mafia.FusionFix.ini` while preserving unrelated settings. The existing target Setup.exe is accepted. Close Game.exe and Setup.exe before installation. This is the original legacy FusionFix INI contract, not verified support for newer WindowMode configurations.

The original Setup.exe generator and assembly sources remain in `reference/source/`. Only the Release|Win32 post-build event was added to the project file. No runtime source, filters, toolset, compiler or linker settings were changed. No new Windows binary or runtime validation is supplied here.
