# Factory Tick Warp

<img src="docs/branding/factory-tick-warp.png" alt="Factory Tick Warp logo" width="92" height="92" align="right">

[Install on Ficsit](https://ficsit.app/mod/FactoryTickWarp) · [Factory Mod Panel](https://ficsit.app/mod/FactoryModPanel) · [简体中文](README.zh-CN.md) · [Benchmarks](docs/Performance.md) · [Downloads](https://github.com/Sakura1618/FactoryTickWarp/releases) · [Changelog](CHANGELOG.md)

**Spend your evening building the next line.** If you need another 120 parts and your line makes two per minute, you can leave the game running for an hour. Or choose **1 hour**, let the factory run, and come back to the result while you still have time to build.

You decide how much of the wait to keep. Warp advances machines, belts, pipes and power using the game’s own simulation. Your layout, inputs and power budget still determine what comes out.

**One extra factory hour in 43.5 real seconds** on our T8 save. That is the median of three runs started from [Factory Mod Panel’s Workbench](https://ficsit.app/mod/FactoryModPanel) in loading-screen mode. A much larger factory needed about 70 seconds for five minutes. [See the conditions and all runs](docs/Performance.md).

![Factory Tick Warp’s one-hour and 24-hour presets, mode, scene rendering and F7 on the Factory Mod Panel Workbench](docs/screenshots/warp-workbench-en.png)

## Start with a short run

1. Install **Factory Tick Warp** through [Satisfactory Mod Manager](https://smm.ficsit.app/). It requires **SML 3.12.1** and **[Factory Mod Panel](https://ficsit.app/mod/FactoryModPanel) 0.1.9 or newer**. Choose **Panel 0.3.1+** for the Workbench shown here.
2. Load a save. Type `/tick warp 10` in **chat** to add ten factory minutes and stop automatically. For a first test, check that your line has material, fuel and free output space.
3. For a longer job, press <kbd>Alt</kbd> + <kbd>&#96;</kbd> (grave accent) and open **Factory Tick Warp → Warp controls**. Pick **1 hour**, **24 hours**, or **Timed** and enter an amount in minutes. Warp works without enabling console cheats.

| For an exact amount | For an open-ended run |
| --- | --- |
| [![Timed mode with the factory minutes field](docs/screenshots/warp-timed-en.png)](docs/screenshots/warp-timed-en.png) | [![Continuous mode with the F7 shortcut and rendering preference](docs/screenshots/warp-controls-en.png)](docs/screenshots/warp-controls-en.png) |
| **Timed** stops at the requested amount of extra factory time. Press **F7** in gameplay to end it early. | **F7** in gameplay starts continuous warp. Press it again to pause and inspect the scene, then again to resume. Choose **Stop** to finish. |

## Give Warp a permanent spot on your Workbench

[**Get Factory Mod Panel**](https://ficsit.app/mod/FactoryModPanel) · [Panel guide](https://github.com/Sakura1618/FactoryModPanel#readme)

In Panel 0.3.1+, bookmark **Quick warp**, **Warp mode**, **Keep scene rendering** and **Warp shortcut**. Press **Ctrl + Home** to return to the Workbench. The two presets share one bookmark. Choosing **1 hour** there starts Warp directly. Turn on **Open on workbench** in the panel’s gear menu to open straight to your pins.

Use **Ctrl + F** to find controls across mods and **Ctrl + P** to pin a result. Keep a link to Smart!’s HUD setting or AutoSort beside Warp. Those mods are optional. If a control disappears during a run, open **Warp controls** for the current pause, resume and stop actions.

| During a one-hour warp | When the target is reached |
| --- | --- |
| [![Loading screen with the active target, added time, elapsed time and F7 stop key](docs/screenshots/warp-loading-en.png)](docs/screenshots/warp-loading-en.png) | [![One-hour Workbench run completed in 0.60 real minutes](docs/screenshots/warp-complete-en.png)](docs/screenshots/warp-complete-en.png) |

The loading screen gives the factory more processing time. Enable **Keep scene rendering** to watch the line or use `/tick warp 10 visible` for one run. Visible mode targets about 20 FPS without guests. A busy factory can take longer to respond.

## Why use Warp instead of Slomo?

[Unreal’s `Slomo`](https://dev.epicgames.com/documentation/unreal-engine/API/Runtime/Engine/UCheatManager/Slomo?application_version=5.6) changes global time dilation. [SML](https://docs.ficsit.app/satisfactory-modding/latest/SMLChatCommands.html) can enable that console command. It is useful when you want movement and other world-driven activity to speed up together. Ordinary factory updates have a time limit per frame. Your world can reach 10× while your factory falls behind.

**Warp adds factory simulation steps.** You choose an amount of production time or run until you decide to stop. Player movement, vehicles, drone flight and world timers keep using ordinary world updates. That makes Warp useful for filling a buffer or testing a new line. Transport that depends on the world clock may still be the bottleneck.

| Same T8 save, no external frame cap | World clock | Factory clock |
| --- | ---: | ---: |
| Normal | 1.00× | 1.00× |
| `Slomo 2` | 2.00× | 1.81× |
| `Slomo 10` | 10.02× | 6.65× |
| **Warp · scene visible** | **1.00×** | **42.90×** |
| **Warp · loading screen** | **0.98×** | **49.35×** |

With the scene visible, the factory clock advanced **6.45 times as fast as with Slomo 10** in this test. With an external 20 FPS limit, the figures were 13.36× for visible Warp and 1.18× for Slomo 10. The table uses total conveyor simulation time per real second, measured over three short windows per condition on a Ryzen 7 9800X3D. The **+×** in the panel counts only the additional time Warp delivers. [Method, larger saves and limitations](docs/Performance.md) · [Raw timings](docs/Measurements.md)

A full output bin, a tripped grid or an empty input belt will still stop production. Fuel and ingredients are consumed as the factory runs. Stop early to keep the time already simulated. Starting another warp while one is active is blocked. Game pause and saving suspend progress. Leaving the world ends the run.

## Chat commands and settings

Use these in chat as the solo player or host.

| Command | Effect |
| --- | --- |
| `/tick warp 10` | Add 10 factory minutes and stop. |
| `/tick warp 10 visible` | Keep the scene visible for this run. |
| `/tick warp forever` or `/tick warp` | Run continuously. |
| `/tick status` | Check progress and average extra speed. |
| `/tick stop` | End the run and keep progress. |

Use a decimal point. Minimum **0.001 factory minutes**. Each timed target counts only the extra simulation. Ordinary factory updates can also advance during that interval.

Click **Warp shortcut** in Panel 0.2.0 or later to record a key or chord. **Esc** cancels recording. Panel 0.1.9 offers F1–F12. The panel and Warp have separate bindings. The control page and loading screen follow the panel’s 13 languages. Restart for updated navigation labels.

Warp saves `Shortcut=F7` and `RenderScene=0` by default in the `[Warp]` section of `%LOCALAPPDATA%\FactoryGame\Saved\Config\Windows\FactoryTickWarp.ini`. Close the game before editing it. Use `-FactoryTickWarpConfig="<path>"` for an isolated profile.

## Multiplayer and manual installation

- **Solo or player-hosted.** The host controls Warp. Guests using SML can join with or without Warp. If a guest is joining or lacks Warp, extra speed is capped near **+1.65×**. That is roughly 2.65× total only when the ordinary factory is maintaining 1×.
- **All guests on the same Warp version.** The host can use the full multiplayer budget. Conveyor visuals can lag and resynchronize after the warp through the game connection. Local Steam listen-server tests covered both guest configurations. Public internet sessions were not tested.
- **Windows x64 · CL 523335.** The release includes Steam and Epic Games Store modules. Gameplay checks used Steam. Epic was built and package-checked. Dedicated servers are unsupported.

For a manual install, close the game and move the old plugin folder outside `Mods`. Extract [FactoryTickWarp-0.7.0-Windows.zip](https://github.com/Sakura1618/FactoryTickWarp/releases/download/v0.7.0/FactoryTickWarp-0.7.0-Windows.zip) into `FactoryGame/Mods`. Keep both storefront modules and the entire `Content` folder. Check for `FactoryGame/Mods/FactoryTickWarp/FactoryTickWarp.uplugin`. Install the [Panel package](https://github.com/Sakura1618/FactoryModPanel/releases) separately, placing the contents of its `Windows/` folder under `FactoryGame/Mods/FactoryModPanel/`. To uninstall Warp, move its folder outside `Mods` while the game is closed.

## Build from source

Use the [SML 3.12.1 Starter](https://github.com/satisfactorymodding/SatisfactoryModLoader/releases/tag/v3.12.1), Coffee Stain's **5.6.1-css-87** editor, Wwise **2025.1.6.9117**, VS 2022 C++ tools, Windows SDK and PowerShell 7.2+. To reproduce 0.7.0, place the [Factory Mod Panel 0.2.0 source](https://github.com/Sakura1618/FactoryModPanel/tree/v0.2.0) in the Starter's `Mods/FactoryModPanel` directory so UBT can link the panel and use the v4 headers. The runtime client also supports the panel's v3 API from 0.1.9. Close the editor before building. [Set up a modding environment](https://docs.ficsit.app/satisfactory-modding/latest/Development/BeginnersGuide/dependencies.html)

```powershell
pwsh -File .\build.ps1 -Project 'D:\Modding\Starter\FactoryGame.uproject' -EngineRoot 'D:\Modding\CSS-87'
```

The script mounts this checkout's `Source` and `Config` under `Mods/FactoryTickWarp`, or uses a checkout already at that path. It builds FactoryEditor, runs Alpakit `PackagePlugin -merge`, and checks both module manifests, import tables and content containers. Look under `dist/<version>/` for the manual archive, SMR `FactoryTickWarp.zip`, source snapshot and hash receipt. [Rebuild checklist](docs/Release.md) · [Ficsit listing](docs/ficsit-app.md) · [Alpakit release targets](https://docs.ficsit.app/satisfactory-modding/latest/Development/BeginnersGuide/ReleaseMod.html)

The entry point is an Unreal module. SML registers the factory tick callback and the guest refresh handler. Two [Access Transformers](https://docs.ficsit.app/satisfactory-modding/latest/Development/ModLoader/AccessTransformers.html) grant a small C++ helper named access to the pipe simulation and the game's conveyor refresh queues. Input uses Slate. The viewport owns the game's native UMG loading screen.

Run `Automation RunTests FactoryTickWarp.Timing` in the editor to test step limits and timed tails. From a VS 2022 x64 Developer Command Prompt, `cl /std:c++20 /EHsc /W4 /WX tests\WarpBudget.cpp && WarpBudget.exe` checks the frame budgets independently.

Look for `LogFactoryTickWarp` in the game log. Use `-FactoryTickWarpLog="<path>"` for a separate diagnostic file. Please include the game CL, SML version and relevant log lines in [issue reports](https://github.com/Sakura1618/FactoryTickWarp/issues).

## License and credits

[MIT License](LICENSE) · [Factory Mod Panel API](https://github.com/Sakura1618/FactoryModPanel/tree/v0.2.0/Source/FactoryModPanel/Public). Screenshots show Satisfactory by Coffee Stain Studios.
