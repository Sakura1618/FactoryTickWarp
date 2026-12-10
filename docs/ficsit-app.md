# Satisfactory Mod Repository listing

| Field | Value |
| --- | --- |
| Name | Factory Tick Warp |
| Mod reference | `FactoryTickWarp` |
| Short description | Fast-forward your factory. Run a timed or continuous warp from the optional panel or in-game chat. |
| Logo | [512 × 512 PNG](branding/factory-tick-warp.png) · [SVG source](branding/factory-tick-warp.svg) |
| Source | [Factory Tick Warp on GitHub](https://github.com/Sakura1618/FactoryTickWarp) |
| Version file | `dist/FactoryTickWarp.zip` |
| Supported setup | Satisfactory 1.2.5.2 (CL 523335), Steam Windows x64, SML 3.12.1 |

Use the `Windows/` archive for the version upload. The version entry uses the changelog for 0.4.1. [Changelog](../CHANGELOG.md#041) · [SMR upload guide](https://docs.ficsit.app/satisfactory-modding/latest/UploadToSMR.html)

## Full description

Fast-forward machines, conveyor belts, pipes, and the power grid. Add one hour, 24 hours, or a custom amount of factory time, or run a continuous warp and stop when you are ready.

![Factory Tick Warp controls in Satisfactory](https://raw.githubusercontent.com/Sakura1618/FactoryTickWarp/v0.4.1/docs/screenshots/warp-controls-en.png)

**Compatibility** · Satisfactory 1.2.5.2 (CL 523335) on Steam for Windows x64 with SML 3.12.1. Run warps in single-player or as the host of a multiplayer game.

- To start from chat, enter `/tick warp 10` to add ten factory minutes, or `/tick warp forever` for a continuous run.
- Check progress with `/tick status`. Press **F7** with the game focused or enter `/tick stop` to stop.
- For on-screen controls, install Factory Mod Panel and open **Factory Tick Warp → Warp controls** with **Alt** + `` ` ``. Enable **Keep the scene visible** to watch your factory. [Factory Mod Panel](https://github.com/Sakura1618/FactoryModPanel)

Guests with SML can join with or without Warp. With any guest who is missing Warp, the host adds up to about 1.65 extra factory seconds per real second. Guests who install Warp can use the same version as the host to catch up conveyor visuals after a faster run.

[Source and manual](https://github.com/Sakura1618/FactoryTickWarp) · [Report an issue](https://github.com/Sakura1618/FactoryTickWarp/issues)

## Network Activity Transparency

Factory Tick Warp’s network activity is confined to the game’s existing multiplayer connection. The host checks for the mod on connected clients and sends a conveyor synchronization signal to them after a fast warp. Timing and status logs are written locally.

## AI Usage Transparency

Generative AI assisted with portions of the mod’s C++ code, build scripts, documentation, Simplified Chinese translation, listing text, release notes, and the SVG code for the listing logo. The screenshots were captured in Satisfactory.
