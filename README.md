# Factory Tick Warp

<img src="docs/branding/factory-tick-warp.png" alt="Factory Tick Warp logo" width="96" height="96" align="right">

[简体中文](README.zh-CN.md) · [Downloads](https://github.com/Sakura1618/FactoryTickWarp/releases) · [Changelog](CHANGELOG.md)

Fast-forward machines, conveyor belts, pipes, and the power grid in Satisfactory. Add a specific amount of factory time, or start a continuous warp that you can pause and resume.

![Factory Tick Warp controls and settings in a single Factory Mod Panel page](docs/screenshots/warp-controls-en.png)

## Install

The Windows x64 package for **Satisfactory CL 523335** includes separate Steam and Epic Games Store modules. Steam has been tested in single-player and on a listen server. The Epic module has been compiled and checked at the package level. Dedicated servers are outside this release.

1. Install SML 3.12.1 and Factory Mod Panel 0.1.9 or later. Panel 0.2.0 adds direct recording of keyboard shortcuts. [Satisfactory Mod Manager](https://smm.ficsit.app/) · [Factory Mod Panel](https://ficsit.app/mod/FactoryModPanel)
2. For a manual upgrade, close the game and move the old `FactoryTickWarp` folder outside `Mods`. Extract `FactoryTickWarp-<version>-Windows.zip` into `FactoryGame/Mods`. Keep both storefront modules and the complete `Content` directory. The descriptor should be at `FactoryGame/Mods/FactoryTickWarp/FactoryTickWarp.uplugin`. [GitHub Releases](https://github.com/Sakura1618/FactoryTickWarp/releases)
3. Load a save and press **Alt** + `` ` `` to open Factory Mod Panel.

To uninstall a manual copy, close the game and remove the `FactoryTickWarp` folder from `FactoryGame/Mods`.

## Warp in-game

In Factory Mod Panel, open **Factory Tick Warp → Warp controls** and click **Start** to begin the default continuous warp. Switch to **Timed** to enter a custom duration. The **1 hour** and **24 hours** presets add 60 or 1,440 factory minutes in one click. While a warp runs, real time and average extra speed appear side by side.

With the game focused, press **F7** to start a continuous warp. Press it again to pause and return to the scene. Press it once more to resume the same run. During a timed warp, the shortcut stops the run early. The controls page also offers **Pause**, **Resume**, and **Stop**.

Under **Warp settings**, enable **Keep scene rendering** to watch the factory during a warp. The note beneath the checkbox explains why rendering slows while the game advances the factory. The default loading screen displays progress and the current shortcut.

Under that note, click **Warp shortcut** and press a single key or a modifier chord in Panel 0.2.0. **Esc** cancels recording. Panel 0.1.9 offers **F1–F12**.

The control page and loading screen use the effective Factory Mod Panel language, with translations for all 13 bundled languages. Page content updates immediately when the panel language changes. Navigation titles pick up the selected language on the next launch.

![Continuous warp showing elapsed time and F7 to pause](docs/screenshots/warp-loading-en.png)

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

When there are no guests, Warp can submit two native substeps of up to 33 ms each. Machines, belts, and pipes still take the native substeps, and power updates once per submission. The game owns the order and parallel execution of machine groups. [Satisfactory factory ticks](https://docs.ficsit.app/satisfactory-modding/latest/Development/Satisfactory/FactoryTick.html)

Without guests, the loading screen budgets 180–340 ms of real time for each batch. Slate handles keys between batches. Progress and inputs can take longer to update on large saves. Enable **Keep scene rendering** to target about 20 FPS during a solo warp. If vehicles or drones are important to your factory, watch the world clock. A long frame can slow travel while production continues to advance.

For speed comparisons, use the same save, rendering mode, and duration. The panel reports extra factory seconds per elapsed second. Regular factory updates can run below 1× on large saves. Factory Tick HUD can measure the combined simulation rate.

## Build from source

Use the [SML 3.12.1 Starter](https://github.com/satisfactorymodding/SatisfactoryModLoader/releases/tag/v3.12.1), Coffee Stain's **5.6.1-css-87** editor, Wwise **2025.1.6.9117**, VS 2022 C++ tools, Windows SDK and PowerShell 7.2+. Place the [Factory Mod Panel 0.2.0 source](https://github.com/Sakura1618/FactoryModPanel/tree/v0.2.0) in the Starter's `Mods/FactoryModPanel` directory so UBT can link the panel and use the v4 headers. The runtime client also supports the panel's v3 API from 0.1.9. Close the editor before building. [Set up a modding environment](https://docs.ficsit.app/satisfactory-modding/latest/Development/BeginnersGuide/dependencies.html)

```powershell
pwsh -File .\build.ps1 -Project 'D:\Modding\Starter\FactoryGame.uproject' -EngineRoot 'D:\Modding\CSS-87'
```

The script mounts this checkout's `Source` and `Config` under `Mods/FactoryTickWarp`, or uses a checkout already at that path. It builds FactoryEditor, runs Alpakit `PackagePlugin -merge`, and checks both module manifests, import tables and content containers. Look under `dist/<version>/` for the manual archive, SMR `FactoryTickWarp.zip`, source snapshot and hash receipt. [Release checklist](docs/ficsit-app.md) · [Alpakit release targets](https://docs.ficsit.app/satisfactory-modding/latest/Development/BeginnersGuide/ReleaseMod.html)

The entry point is an Unreal module. SML registers the factory tick callback and the guest refresh handler. Two [Access Transformers](https://docs.ficsit.app/satisfactory-modding/latest/Development/ModLoader/AccessTransformers.html) grant a small C++ helper named access to the pipe simulation and the game's conveyor refresh queues. Input uses Slate. The viewport owns the game's native UMG loading screen.

Run `Automation RunTests FactoryTickWarp.Timing` in the editor to test step limits and timed tails. From a VS 2022 x64 Developer Command Prompt, `cl /std:c++20 /EHsc /W4 /WX tests\WarpBudget.cpp && WarpBudget.exe` checks the frame budgets independently.

Look for `LogFactoryTickWarp` in the game log. Use `-FactoryTickWarpLog="<path>"` for a separate diagnostic file. Please include the game CL, SML version and relevant log lines in [issue reports](https://github.com/Sakura1618/FactoryTickWarp/issues).

## License and credits

[MIT License](LICENSE) · [Factory Mod Panel API](https://github.com/Sakura1618/FactoryModPanel/tree/v0.2.0/Source/FactoryModPanel/Public). Screenshots show Satisfactory by Coffee Stain Studios.
