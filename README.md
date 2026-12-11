# Factory Tick Warp

<img src="docs/branding/factory-tick-warp.png" alt="Factory Tick Warp logo" width="96" height="96" align="right">

[简体中文](README.zh-CN.md) · [Downloads](https://github.com/Sakura1618/FactoryTickWarp/releases) · [Changelog](CHANGELOG.md)

Fast-forward machines, conveyor belts, pipes, and the power grid in Satisfactory. Add a specific amount of factory time, or start a continuous warp that you can pause and resume.

![Factory Tick Warp controls and settings in a single Factory Mod Panel page](docs/screenshots/warp-controls-en.png)

## Install

**Supported setup** · Satisfactory **1.2.5.2 (CL 523335)** on **Steam for Windows x64**, with **SML 3.12.1** and **Factory Mod Panel 0.1.9 or later**. Use this build for single-player or player-hosted multiplayer.

1. Install SML 3.12.1 and Factory Mod Panel 0.1.9 or later. Panel 0.2.0 adds direct recording of keyboard shortcuts. [Satisfactory Mod Manager](https://smm.ficsit.app/) · [Factory Mod Panel](https://ficsit.app/mod/FactoryModPanel)
2. Download `FactoryTickWarp-<version>-Steam-523335.zip` and extract it into `FactoryGame/Mods`. The descriptor should be at `FactoryGame/Mods/FactoryTickWarp/FactoryTickWarp.uplugin`. [GitHub Releases](https://github.com/Sakura1618/FactoryTickWarp/releases)
3. Load a save and press **Alt** + `` ` `` to open Factory Mod Panel.

To uninstall a manual copy, close the game and remove the `FactoryTickWarp` folder from `FactoryGame/Mods`.

## Warp in-game

In Factory Mod Panel, open **Factory Tick Warp → Warp controls** and click **Start** to begin the default continuous warp. Switch to **Timed** to enter a custom duration. The **1 hour** and **24 hours** presets add 60 or 1,440 factory minutes in one click. While a warp runs, real time and average extra speed appear side by side.

With the game focused, press **F7** to start a continuous warp. Press it again to pause and return to the scene. Press it once more to resume the same run. During a timed warp, the shortcut stops the run early. The controls page also offers **Pause**, **Resume**, and **Stop**.

Under **Warp settings**, enable **Keep scene rendering** to watch the factory during a warp. The note beneath the checkbox explains why rendering slows while the game advances the factory. The default loading screen displays progress and the current shortcut.

Under that note, click **Warp shortcut** and press a single key or a modifier chord in Panel 0.2.0. **Esc** cancels recording. Panel 0.1.9 offers **F1–F12**.

The control page and loading screen use the effective Factory Mod Panel language, with translations for all 13 bundled languages. Page content updates immediately when the panel language changes. Navigation titles pick up the selected language on the next launch.

![English timed-warp loading screen showing the added factory time and F7 shortcut](docs/screenshots/warp-loading-en.png)

### Chat commands

Enter these in the in-game chat as the solo player or the host.

| Command | Effect |
| --- | --- |
| `/tick warp 10` | Add 10 factory minutes and stop automatically. |
| `/tick warp 10 visible` | Add 10 factory minutes with scene rendering enabled for this warp. |
| `/tick warp forever` | Run continuously. `/tick warp` is shorthand. |
| `/tick status` | Check the current run. |
| `/tick stop` | Stop and keep the factory time already added. |

Use a dot for decimals. The minimum timed duration is **0.001 factory minutes**. The target counts the extra simulated time added by the mod. The game also advances factory time during regular world updates. A warp waits while the game is paused or a save is in progress, and ends when you leave the world.

Warp saves its preferences under `[Warp]` in `%LOCALAPPDATA%\FactoryGame\Saved\Config\Windows\FactoryTickWarp.ini`. The defaults are `Shortcut=F7` and `RenderScene=0`. You can edit the file with the game closed or use `-FactoryTickWarpConfig="<path>"` to select a separate file for testing.

## Multiplayer

The local host starts and stops warps. Guests using SML can join with or without Factory Tick Warp. Use the same Warp version on the host and on guests that install it.

- While a guest without Warp is connected or joining, extra factory time is capped at about **+1.65×**. At the game's usual rate, that gives roughly **2.65×** total factory speed.
- With Warp on every connected guest, the host can use the full simulation budget. Conveyor visuals can lag during a run. The guest mod catches them up through the game's existing conveyor synchronization after the warp.

## What speeds up

Warp advances the game's factory simulation for machines, belts, pipes, and power. Player and vehicle movement, drone flight, and world timers follow the regular world tick. Actual speed depends on factory size, hardware, and the display mode. The loading-screen mode pauses 3D scene draws and gives the factory more time per frame.

When there are no guests, Warp can submit two native substeps of up to 33 ms each. Machines, belts, and pipes still take the native substeps, and power updates once per submission. For larger factories, Warp measures native machine groups and schedules the slower groups earlier on the game's worker threads. [Satisfactory Factory Tick documentation](https://docs.ficsit.app/satisfactory-modding/latest/Development/Satisfactory/FactoryTick.html)

When playing alone, including on a listen server with no guests, Warp uses recent substep timings to decide when to balance machine groups. The loading screen allows 180–480 ms of simulation work per batch. Progress may refresh less often under load. Warp still checks the shortcut during a batch. With the scene visible, Warp targets about 20 FPS and rounds the available time to the nearest estimated substep. Once the host detects a guest joining or connected, it returns to the previous multiplayer frame budget and single substeps.

**If production depends on vehicles or drones, watch the world clock.** On large saves, loading-screen batches can slow travel and world timers. In one large factory test, world time advanced at about 0.8× with the loading screen and about 1× with scene rendering enabled.

For speed comparisons, use the same save, rendering mode, and duration. The panel reports extra factory seconds per elapsed second. Regular factory updates can run below 1× on large saves. Factory Tick HUD can measure the combined simulation rate.

## Build from source

Use PowerShell 7, Visual Studio 2022 x64 C++ Build Tools with a Windows SDK, and an installed copy of Steam CL 523335 with SML 3.12.1. The repository includes the Factory Mod Panel public API headers. Its runtime dependency range is `>=0.1.9`.

```powershell
pwsh -File .\build.ps1 -GameRoot '<Satisfactory install directory>'
```

The build checks the installed DLLs against the SHA-256 values in `profiles/steam-523335.json`. At startup the module checks the binary identities before installing its native hooks. `dist/` contains the manual-install ZIP and `FactoryTickWarp.zip`, the Windows-target archive for Satisfactory Mod Repository. [SMR listing and release details](docs/ficsit-app.md)

From a VS 2022 x64 Developer Command Prompt, run `cl /std:c++20 /EHsc /W4 /WX tests\WarpBudget.cpp && WarpBudget.exe` to check solo and multiplayer scheduling boundaries without launching the game.

For troubleshooting, check `FactoryTickWarp.log` in the mod directory. Game launch option `-FactoryTickWarpLog="<path>"` redirects the log. Include the game build, SML version, and relevant log lines when reporting an issue. [Report an issue](https://github.com/Sakura1618/FactoryTickWarp/issues)

## License and credits

Factory Tick Warp source and documentation are available under MIT. The vendored MinHook 1.3.4 sources include separate BSD notices. [MIT License](LICENSE) · [MinHook notices](vendor/minhook/LICENSE.txt)

The bundled headers adapt Factory Mod Panel’s MIT-licensed API for the Steam module. The screenshots show Satisfactory by Coffee Stain Studios. [Panel API source](https://github.com/Sakura1618/FactoryModPanel/tree/v0.2.0/Source/FactoryModPanel/Public) · [Panel license](vendor/FactoryModPanel/LICENSE)
