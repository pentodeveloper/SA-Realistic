# SA Realistic

A single-player GTA San Andreas ASI project focused on a realistic FBI field-agent career.

## First milestone: FBI field office start

- Replace CJ with the stock FBI agent ped model (ID 286).
- Move the player into an interior used as a temporary FBI field office.
- Start building the game around daily operations, dispatch calls, investigations and arrests.
- Keep gameplay offline and compatible with the original single-player game.

### Current implementation status

The repository is initialized. The first startup prototype is being built against **Plugin-SDK** for 32-bit GTA San Andreas.

The current office prototype uses the unused SFPD HQ interior (interior 10) as a temporary FBI field office. This is a deliberate placeholder: a dedicated FBI office interior can replace it later.

**Important:** the first prototype currently relocates the player after the game world becomes available. Skipping the opening airport cutscene completely is a separate startup-flow task and is not claimed as completed yet.

## Build target

- Windows x86 (32-bit)
- GTA San Andreas PC
- C++ ASI plugin
- Plugin-SDK: https://github.com/DK22Pac/plugin-sdk

The exact GTA executable version must be confirmed before distributing a binary. Game addresses and layouts are version-dependent.

## Planned milestones

1. **0.1 — FBI start:** FBI model, field-office spawn, skip-intro flow, config and startup log.
2. **0.2 — Daily service:** duty toggle, dispatch calls, call locations and basic incident types.
3. **0.3 — Field work:** suspect identification, arrests, evidence and mission outcomes.
4. **0.4 — Immersion:** FBI vehicles, colleagues, office interactions, career progression and saves.

## Configuration

Settings are stored in `SARealistic.ini` beside the game executable. The first prototype uses the office location and ped model defined in the config.

## Credits and licensing

This project uses the open-source Plugin-SDK. Preserve its license and attribution when distributing SDK-derived code.
