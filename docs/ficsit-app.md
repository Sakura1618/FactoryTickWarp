# Satisfactory Mod Repository listing

| Field | Value |
| --- | --- |
| Name | Factory Tick Warp |
| Mod reference | `FactoryTickWarp` |
| Short description | Fast-forward your factory. Start, pause, or resume continuous warp with a configurable key, or run a timed warp. |
| Logo | [512 × 512 PNG](branding/factory-tick-warp.png) · [SVG source](branding/factory-tick-warp.svg) |
| Source | [Factory Tick Warp on GitHub](https://github.com/Sakura1618/FactoryTickWarp) |
| Version file | `dist/FactoryTickWarp.zip` |
| Supported setup | Satisfactory CL 523335, Windows x64 (Steam and Epic Games Store), SML 3.12.1 |
| Required dependencies | SML 3.12.1, Factory Mod Panel 0.1.9 or later |

Use the `Windows/` archive for the version upload. [0.7.0 changelog](../CHANGELOG.md#070) · [SMR upload guide](https://docs.ficsit.app/satisfactory-modding/latest/UploadToSMR.html)

## Full description

Fast-forward machines, conveyor belts, pipes, and the power grid. Add one hour, 24 hours, or a custom amount of factory time. Pause and resume continuous warp whenever you need to return to the factory.

![Factory Tick Warp controls in Satisfactory](https://raw.githubusercontent.com/Sakura1618/FactoryTickWarp/v0.7.0/docs/screenshots/warp-controls-en.png)

## Get started

**Compatibility** · Satisfactory CL 523335 on **Windows x64**, with **SML 3.12.1** and **Factory Mod Panel 0.1.9 or later**. The package includes Steam and Epic client modules. Steam was tested in single-player and player-hosted multiplayer. Epic was checked at build and package level. Dedicated servers are outside this release.

- In chat, enter `/tick warp 10` to add ten factory minutes, or `/tick warp forever` for a continuous run. Use `/tick status` for progress and `/tick stop` to finish early.
- Press **F7** in gameplay to start, pause or resume continuous warp. During a timed warp, the shortcut stops the run.
- Open **Factory Tick Warp → Warp controls** in Factory Mod Panel for presets, live progress and settings. The note below **Keep scene rendering** explains why the frame rate may fall. Under the note, click **Warp shortcut** and press a key or modifier chord on Panel 0.2.0. Panel 0.1.9 offers the F1–F12 list. [Factory Mod Panel](https://ficsit.app/mod/FactoryModPanel)

## What changed in 0.7.0

Factory Tick Warp now uses UnrealBuildTool, Alpakit and SML's native interfaces. The game handles machine groups. The loading screen lets the factory run in batches of up to 340 ms. With the scene visible and no guests connected, Warp targets about 20 FPS. Speed depends on the factory, hardware and display mode.

For a manual upgrade, close the game and move the old FactoryTickWarp folder outside Mods before extracting the new Windows archive. Your settings carry over.

## Multiplayer

Guests with SML can join with or without Warp. When a guest does not have Warp, the host adds up to about 1.65 extra factory seconds per real second. Guests with the same Warp version as the host can catch up conveyor visuals after a faster run. Synchronization uses the game's existing multiplayer connection.

[Source and manual](https://github.com/Sakura1618/FactoryTickWarp/blob/v0.7.0/README.md) · [简体中文](https://github.com/Sakura1618/FactoryTickWarp/blob/v0.7.0/README.zh-CN.md) · [Report an issue](https://github.com/Sakura1618/FactoryTickWarp/issues)

## Network Activity Transparency

Factory Tick Warp’s network activity is confined to the game’s existing multiplayer connection. The host checks for the mod on connected clients and sends a conveyor synchronization signal when a fast warp pauses or ends. Timing and status logs are written locally.

## AI Usage Transparency

Generative AI assisted with portions of the mod’s C++ code, build scripts, documentation, interface translations, listing text, release notes, and the SVG code for the listing logo. The screenshots were captured in Satisfactory.
