# Factory Tick Warp

<img src="docs/branding/factory-tick-warp.png" alt="Factory Tick Warp logo" width="96" height="96" align="right">

[简体中文](README.zh-CN.md) · [Downloads](https://github.com/Sakura1618/FactoryTickWarp/releases) · [Changelog](CHANGELOG.md)

Fast-forward machines, conveyor belts, pipes, and the power grid in Satisfactory. Add a specific amount of factory time or keep the warp running until you stop it. Use the faster loading-screen mode or watch your factory keep working in the live scene.

![Factory Tick Warp controls in Factory Mod Panel, with one-hour and 24-hour presets](docs/screenshots/warp-controls-en.png)

## Install

**Supported setup** · Satisfactory **1.2.5.2 (CL 523335)** on **Steam for Windows x64**, with **SML 3.12.1**. Use this build for single-player or player-hosted multiplayer.

1. Install SML 3.12.1 through Satisfactory Mod Manager. [Satisfactory Mod Manager](https://smm.ficsit.app/)
2. Download `FactoryTickWarp-<version>-Steam-523335.zip` and extract it into `FactoryGame/Mods`. The descriptor should be at `FactoryGame/Mods/FactoryTickWarp/FactoryTickWarp.uplugin`. [GitHub Releases](https://github.com/Sakura1618/FactoryTickWarp/releases)
3. Load a save. To open the optional controls, install Factory Mod Panel and press **Alt** + `` ` ``. [Factory Mod Panel](https://github.com/Sakura1618/FactoryModPanel)

To uninstall a manual copy, close the game and remove the `FactoryTickWarp` folder from `FactoryGame/Mods`.

## Warp in-game

In Factory Mod Panel, open **Factory Tick Warp → Warp controls**. **Warp 1 hour** and **Warp 24 hours** add 60 or 1,440 factory minutes in one click. Use **Timed** with a custom duration or **Continuous** and click **Start warp**. Factory Mod Panel 0.1.7 or later shows the presets side by side. The screenshots use 0.1.8.

The default loading screen shows progress, time added, real elapsed time, and average extra speed. Press **F7** with the game focused to stop. Enable **Keep the scene visible** to see the factory and use the panel’s live progress and **Stop** button.

![English timed-warp loading screen showing the added factory time and F7 shortcut](docs/screenshots/warp-loading-en.png)

### Chat commands

Enter these in the in-game chat as the solo player or the host. Chat commands and **F7** also work with a standalone Warp install.

| Command | Effect |
| --- | --- |
| `/tick warp 10` | Add 10 factory minutes and stop automatically. |
| `/tick warp 10 visible` | Add 10 factory minutes while keeping the scene visible. |
| `/tick warp forever` | Run continuously. `/tick warp` is shorthand. |
| `/tick status` | Check the current run. |
| `/tick stop` | Stop and keep the factory time already added. |

Use a dot for decimals. The minimum timed duration is **0.001 factory minutes**. The target counts the extra simulated time added by the mod. The game also advances factory time during regular world updates. A warp waits while the game is paused or a save is in progress, and ends when you leave the world.

## Multiplayer

The local host starts and stops warps. Guests using SML can join with or without Factory Tick Warp. Use the same Warp version on the host and on guests that install it.

- While a guest without Warp is connected or joining, extra factory time is capped at about **+1.65×**. At the game's usual rate, that gives roughly **2.65×** total factory speed.
- With Warp on every connected guest, the host can use the full simulation budget. Conveyor visuals can lag during a run. The guest mod catches them up through the game's existing conveyor synchronization after the warp.

## What speeds up

Warp advances the game's factory simulation for machines, belts, pipes, and power. Player and vehicle movement, drone flight, and world timers follow the regular world tick. Actual speed depends on factory size, hardware, and the display mode. The loading-screen mode pauses 3D scene draws and gives the factory more time per frame.

When there are no guests, Warp can submit two native substeps of up to 33 ms each. Machines, belts, and pipes still take the native substeps, and power updates once per submission. For larger factories, Warp measures native machine groups and schedules the slower groups earlier on the game's worker threads. [Satisfactory Factory Tick documentation](https://docs.ficsit.app/satisfactory-modding/latest/Development/Satisfactory/FactoryTick.html)

## Build from source

Use PowerShell 7, Visual Studio 2022 x64 C++ Build Tools with a Windows SDK, and an installed copy of Steam CL 523335 with SML 3.12.1. The repository includes the optional panel's public API headers.

```powershell
pwsh -File .\build.ps1 -GameRoot '<Satisfactory install directory>'
```

The build checks the installed DLLs against the SHA-256 values in `profiles/steam-523335.json`. At startup the module checks the binary identities before installing its native hooks. `dist/` contains the manual-install ZIP and `FactoryTickWarp.zip`, the Windows-target archive for Satisfactory Mod Repository. [SMR listing and release details](docs/ficsit-app.md)

For troubleshooting, check `FactoryTickWarp.log` in the mod directory. Game launch option `-FactoryTickWarpLog="<path>"` redirects the log. Include the game build, SML version, and relevant log lines when reporting an issue. [Report an issue](https://github.com/Sakura1618/FactoryTickWarp/issues)

## License and credits

Factory Tick Warp source and documentation are available under MIT. The vendored MinHook 1.3.4 sources include separate BSD notices. [MIT License](LICENSE) · [MinHook notices](vendor/minhook/LICENSE.txt)

The MIT-licensed panel headers come from Factory Mod Panel 0.1.8. The screenshots show Satisfactory by Coffee Stain Studios. [Panel header source](https://github.com/Sakura1618/FactoryModPanel/tree/aad13cddb908a978600d0fe4e8bef3460e1e4bef/include) · [Panel license](vendor/FactoryModPanel/LICENSE)
