# Building SA Realistic

The repository contains the plugin source, but a compiled `.asi` is not produced by GitHub file commits alone. Plugin-SDK must first be installed and its GTA-SA libraries built for Win32.

## Requirements

- Windows 10/11
- Visual Studio 2022 or newer
- Desktop development with C++ workload
- Windows 10/11 SDK
- Git
- GTA San Andreas PC executable supported by Plugin-SDK (the classic 32-bit game)

## Prepare Plugin-SDK

1. Clone https://github.com/DK22Pac/plugin-sdk.
2. Run `installer-launcher.exe` in the Plugin-SDK folder.
3. Set the Plugin-SDK directory and the GTA San Andreas game directory.
4. Generate the Plugin-SDK solution/workspace.
5. Build the GTA-SA Win32 Release libraries.

Follow the upstream setup guide: https://github.com/DK22Pac/plugin-sdk/wiki/Set-up-plugin-sdk

## Generate a project

Use the Plugin-SDK project generator to create a GTA San Andreas ASI project named `SARealistic`. The upstream guide is here:

https://github.com/DK22Pac/plugin-sdk/wiki/Creating-a-new-plugin-in-plugin-sdk

Copy this repository's `src/Main.cpp` into the generated project's source folder, preserving the generated project settings and Plugin-SDK include/library paths.

## Output

The generated Visual Studio project should produce an x86 ASI plugin. Keep the output name `SARealistic.SA.asi` or rename the final file to `SARealistic.asi`.

Install the ASI beside `gta_sa.exe` (or in the ASI loader's supported plugin folder). Keep `SARealistic.ini` beside the game executable.

## Important compatibility note

Plugin-SDK game addresses are version-specific. Confirm the target executable before testing or distributing the plugin. Do not assume a Definitive Edition executable is compatible with the classic 32-bit ASI.

## Current prototype limitations

- The startup code currently changes the player model and moves the player to a temporary interior after the game world initializes.
- The airport intro is **not yet reliably skipped**; that requires a separate startup/mission-flow implementation.
- Interior 10 and the configured coordinates are provisional and must be verified in-game.
- No compiled binary has been validated yet.
