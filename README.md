# SA Realistic

A single-player GTA San Andreas ASI project built around a realistic FBI field-agent career.

## Current prototype

- Loads configuration from `SARealistic.ini`.
- Requests stock FBI agent ped model **286** through Plugin-SDK streaming.
- Applies the FBI model once it is available.
- Moves CJ to a provisional interior spawn after the game world initializes.
- Writes startup diagnostics to `SARealistic.log` beside `gta_sa.exe`.

The temporary office is currently configured as interior 10. Its location is provisional and must be checked in-game before it is treated as final.

**The airport intro is not yet skipped.** Completely bypassing the opening sequence is a separate startup-flow task; the current prototype only applies the FBI start after the player/world objects become available.

## Build

See [docs/BUILD.md](docs/BUILD.md) for the Plugin-SDK and Visual Studio setup. No compiled or game-tested `.asi` binary is being claimed yet.

- Target: classic 32-bit GTA San Andreas PC
- Language: C++
- SDK: [DK22Pac/plugin-sdk](https://github.com/DK22Pac/plugin-sdk)
- Config: `SARealistic.ini`

The exact game executable version must be confirmed before building and testing. Plugin-SDK game addresses and layouts are version-dependent.

## Roadmap

1. **0.1 — FBI start:** reliable intro bypass, verified office spawn, FBI model, config and startup log.
2. **0.2 — Daily service:** duty toggle, dispatch calls, call locations and incident types.
3. **0.3 — Field work:** suspect identification, arrests, evidence and case outcomes.
4. **0.4 — Immersion:** FBI vehicles, colleagues, office interactions, career progression and saves.

## Credits

This project uses Plugin-SDK. Preserve its license and attribution when distributing SDK-derived code.
