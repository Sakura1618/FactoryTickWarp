# How much waiting can Warp save?

[中文实测](Performance.zh-CN.md) · [All samples](Measurements.md) · [Player guide](../README.md)

If a line is ready and its output bin is empty, the useful question is how much **factory time** you can run before you get back to building. A command that makes the world run ten times faster may give a busy factory fewer than ten seconds of production time per real second.

## Slomo and Warp on the same save

Steam, Satisfactory CL 523335, Factory Tick Warp 0.7.0, Factory Mod Panel 0.3.1, SML 3.12.1. Each number is a median of three short windows on a T8 save, measured on December 12, 2026. **World ×** is world seconds per real second. **Factory ×** is the server conveyor clock advance per real second, including ordinary and extra updates.

| Frame cap | Method | World × | Factory × | Factory range |
| --- | --- | ---: | ---: | ---: |
| Off | Normal (`Slomo 1`) | 1.00 | 1.00 | 0.99–1.00 |
| Off | `Slomo 2` | 2.00 | 1.81 | 1.62–2.00 |
| Off | `Slomo 10` | 10.02 | 6.65 | 4.51–7.70 |
| Off | **Warp, scene visible** | **1.00** | **42.90** | 42.89–67.64 |
| Off | **Warp, loading screen** | **0.98** | **49.35** | 47.16–60.21 |
| 20 FPS | Normal | 1.00 | 1.00 | 0.93–1.00 |
| 20 FPS | `Slomo 2` | 2.00 | 1.24 | 1.23–1.28 |
| 20 FPS | `Slomo 10` | 10.01 | 1.18 | 1.13–1.24 |
| 20 FPS | **Warp, scene visible** | **1.00** | **13.36** | 8.85–38.73 |

With no external frame cap and the scene visible in both cases, Warp advanced the factory clock **6.45 times as fast** as `Slomo 10` (42.9046 ÷ 6.6498). The world clock stayed near 1× with Warp. The tradeoff was a drop from about 106 world ticks per second with `Slomo 10` to about 20 with visible Warp. The loading screen devoted still more time to factory updates, with about 3 world ticks per second. A world clock near 1× does not imply smooth rendering or fast input response.

### Why a higher Slomo setting can stop helping

[Slomo](https://dev.epicgames.com/documentation/unreal-engine/API/Runtime/Engine/UCheatManager/Slomo?application_version=5.6) is an Unreal console command. [SML can enable the cheat manager](https://docs.ficsit.app/satisfactory-modding/latest/SMLChatCommands.html). The command scales world time, which also affects movement and other world-driven systems. Use it when that is what you want. `Slomo 1` restores normal world time dilation.

In this build the observed ordinary factory update allowed up to two 33 ms substeps. At exactly 20 updates per real second that gives about **20 × 2 × 0.033 = 1.32 factory seconds**. At that cadence, asking for 10× world time cannot make those two substeps process 0.50 seconds each frame. At high frame rates a modest setting can work well. One uncapped `Slomo 2` window reached 2.00×. The observed update rates differed between the capped 2× and 10× windows. This does not establish a general advantage for the lower setting.

[Warp’s factory callback](../Source/FactoryTickWarp/Private/FactoryTickWarpModule.cpp) submits additional updates after the ordinary one, with [bounded substeps](../Source/FactoryTickWarp/Private/WarpTiming.h) and a [wall-time budget](../Source/FactoryTickWarp/Private/WarpBudget.h). Machines and belts advance, pipes move fluid and circuits update. The game still schedules its own machine groups. Without guests, two substeps may share a submission and the power network updates once per submission. The loading screen budgets 180–340 ms per solo batch. Visible mode targets roughly 20 FPS. Neither mode sets a global multiplier, requires console cheats or promises a specific speed.

## A one-hour preset started from the Workbench

We activated the pinned **1 hour** button in [Factory Mod Panel 0.3.1](https://ficsit.app/mod/FactoryModPanel) on three fresh single-player loads of the same T8 save. Wall times were **35.911, 43.509 and 67.053 seconds**. The median was 43.509 seconds. Compared with an hour at normal speed, that leaves **59 minutes 16 seconds** for something else. Each run stopped automatically after adding 3,600.000 seconds across 109,091 substeps. The English screenshot shows the first run (0.60 minutes) and the Chinese screenshot shows the second (0.73 minutes).

These runs used a 1632 × 1216 offscreen window, the default loading-screen mode and periodic screenshot capture. They used the same seed as the comparison above, in separate game sessions with a UI test module. Background activity varied. The result measures the time from starting Warp to completion and excludes loading the save.

| [Pinned Workbench controls](screenshots/warp-workbench-en.png) | [Progress during the timed run](screenshots/warp-loading-en.png) | [Completed run](screenshots/warp-complete-en.png) |
| --- | --- | --- |
| Choose **1 hour** | Watch the factory minutes advance | Read back **+60.000 min** |

The comparison with a one-hour wait assumes an ordinary factory clock of 1× and enough inputs, power and output space. The duration is an amount of simulation. A starved line will still be starved. A drone following world time may make only a fraction of the trips you expected. Stop early with **F7** if a buffer empties or a line backs up.

## How much the save matters

These are **separate** timed release checks on a player-hosted world without guests, using the same Warp 0.7.0 binary. Each row is the median of three completed runs. **Extra ×** is the value shown by Warp, calculated as *extra factory seconds added ÷ real seconds elapsed*. It excludes ordinary updates. Do not compare that column directly with the total clock rates above.

| Save | Mode | Extra time | Wall time | Extra × | Substeps |
| --- | --- | ---: | ---: | ---: | ---: |
| T8 | Loading screen | 10 min | 4.340 s | +138.25× | 18,182 |
| T8 | Scene visible | 5 min | 2.343 s | +128.04× | 9,091 |
| WorldPower | Loading screen | 2 min | 26.888 s | +4.46× | 3,637 |
| WorldPower | Scene visible | 24 s | 9.764 s | +2.46× | 728 |

A separate one-hour T8 run took 24.009 s. The much larger WorldPower save took 69.992 s to add five minutes. These individual runs used different durations. We did not extrapolate a 24-hour completion time. The 24-hour button was started and stopped early during release testing.

Save readback found changes in 262 of 300 sampled machines on T8 and 3,301 of 3,304 on WorldPower, along with conveyor, fluid, inventory and fuel changes. Those snapshots include ordinary ticks. They confirm simulation advanced. They cannot establish exact item counts for an hour of ordinary gameplay.

## Measurement notes

- **Setup.** Windows x64, Ryzen 7 9800X3D, RTX 5090 D. The clock test used a single-player copy of T8, an offscreen 800 × 450 viewport at 50% screen percentage, no audio or VSync, no guests, and the same installed mods throughout. We waited for at least 15 world seconds before measuring. The screen was still rendered in visible mode. Background load varied.
- **Protocol.** Set the external limit to 20 FPS, then remove it. For each limit rotate the order across three passes. For each condition allow at least 1.6 seconds to settle, then sample for roughly five real seconds. For Warp, restore `Slomo 1` first, use `/tick warp forever visible` or `/tick warp forever`, and stop after the observation. Only the uncapped set includes the loading screen.
- **Readout.** Compute wall, world and conveyor deltas from paired observations. Use the median of each column independently. The save kept running between windows. Short windows cannot predict long-term throughput. [All 27 intervals and 14 release timings](Measurements.md) include the input values for the calculations.
- **Reproducing a result.** Use a copy of your own save. Check the same duration and mode at least three times. For example, `/tick warp 10` adds 600 seconds, so a 30-second run is +20×. Check actual bins, fuel and output constraints before planning a longer run. A paused game or a pending save can delay the next batch.
