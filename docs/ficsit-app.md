# Satisfactory Mod Repository listing

| Field | Value |
| --- | --- |
| Name | Factory Tick Warp |
| Mod reference | `FactoryTickWarp` |
| Short description | Fast-forward your factory. Start, pause, or resume continuous warp with a configurable key, or run a timed warp. |
| Logo | [512 × 512 PNG](branding/factory-tick-warp.png) · [SVG source](branding/factory-tick-warp.svg) |
| Source | [Factory Tick Warp on GitHub](https://github.com/Sakura1618/FactoryTickWarp) |
| Version file | `dist/FactoryTickWarp.zip` |
| Supported setup | Satisfactory 1.2.5.2 (CL 523335), Steam Windows x64, SML 3.12.1 |
| Required dependencies | SML 3.12.1, Factory Mod Panel 0.1.9 or later |

Use the `Windows/` archive for the version upload. [0.5.4 changelog](../CHANGELOG.md#054) · [SMR upload guide](https://docs.ficsit.app/satisfactory-modding/latest/UploadToSMR.html)

## Full description

Fast-forward machines, conveyor belts, pipes, and the power grid. Add one hour, 24 hours, or a custom amount of factory time. Pause and resume continuous warp whenever you need to return to the factory.

![Factory Tick Warp controls in Satisfactory](https://raw.githubusercontent.com/Sakura1618/FactoryTickWarp/v0.5.4/docs/screenshots/warp-controls-en.png)

**Compatibility** · Satisfactory 1.2.5.2 (CL 523335) on Steam for Windows x64 with SML 3.12.1 and Factory Mod Panel 0.1.9 or later. Run warps in single-player or as the host of a multiplayer game.

- To start from chat, enter `/tick warp 10` to add ten factory minutes, or `/tick warp forever` for a continuous run.
- Press **F7** with the game focused to start, pause, or resume continuous warp. The same key stops a timed warp. Use `/tick status` to check progress or `/tick stop` to end the run.
- Press **Alt** + `` ` `` and open **Factory Tick Warp → Warp controls** for presets, live progress and settings. The note below **Keep scene rendering** explains the frame-rate tradeoff. Directly below it, **Warp shortcut** records a key or chord on Panel 0.2.0. Panel 0.1.9 offers the F1–F12 list. The interface supports all 13 bundled panel languages. [Factory Mod Panel](https://ficsit.app/mod/FactoryModPanel)

Guests with SML can join with or without Warp. With any guest who is missing Warp, the host adds up to about 1.65 extra factory seconds per real second. Guests who install Warp can use the same version as the host to catch up conveyor visuals after a faster run.

[Source and manual](https://github.com/Sakura1618/FactoryTickWarp) · [Report an issue](https://github.com/Sakura1618/FactoryTickWarp/issues)

## Network Activity Transparency

Factory Tick Warp’s network activity is confined to the game’s existing multiplayer connection. The host checks for the mod on connected clients and sends a conveyor synchronization signal when a fast warp pauses or ends. Timing and status logs are written locally.

## AI Usage Transparency

Generative AI assisted with portions of the mod’s C++ code, build scripts, documentation, interface translations, listing text, release notes, and the SVG code for the listing logo. The screenshots were captured in Satisfactory.
