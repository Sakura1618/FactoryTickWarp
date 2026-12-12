# Satisfactory Mod Repository listing

| Field | Value |
| --- | --- |
| Name | Factory Tick Warp |
| Mod reference | `FactoryTickWarp` |
| Short description | Spend more time building and less time waiting. Fast-forward production with F7 or pin a one-hour preset in Factory Mod Panel. |
| Logo | [512 × 512 PNG](branding/factory-tick-warp.png) · [SVG source](branding/factory-tick-warp.svg) |
| Source | [Factory Tick Warp on GitHub](https://github.com/Sakura1618/FactoryTickWarp) |
| Version file | `dist/FactoryTickWarp.zip` |
| Supported setup | Satisfactory CL 523335, Windows x64 (Steam and Epic Games Store), SML 3.12.1 |
| Required dependencies | SML 3.12.1, [Factory Mod Panel](https://ficsit.app/mod/FactoryModPanel) ≥0.1.9 for Warp, ≥0.3.1 for the Workbench shown below |

Use the `Windows/` archive for the version upload. [0.7.0 changelog](../CHANGELOG.md#070) · [SMR upload guide](https://docs.ficsit.app/satisfactory-modding/latest/UploadToSMR.html)

## Full description

This is the source of the [public overview](https://ficsit.app/mod/FactoryTickWarp). Copy the contents of the block into the description field. It uses scoped styling and in-game screenshots from the documentation update. [Performance notes](Performance.md) · [Raw timings](Measurements.md)

````html
<div class="ftw070">
<style>
.ftw070{background:#242424;color:#f7f7f7;margin:0 0 22px;font-size:16px;line-height:1.5}
.ftw070 .ftw-intro{border-left:5px solid #e59344;padding:20px 22px;background:#353535}
.ftw070 h2,.ftw070 h3{border:0;padding:0;margin:0 0 10px;line-height:1.22;font-weight:650}
.ftw070 h2{font-size:clamp(23px,3vw,32px);color:white}
.ftw070 h3{font-size:21px;color:#ffb360}
.ftw070 p{color:#ededed;margin:0 0 10px}
.ftw070 a{color:#ffba74;text-decoration:underline}
.ftw070 .ftw-small{color:#cfcfcf;font-size:14px}
.ftw070 .ftw-row{display:flex;flex-wrap:wrap;gap:2px;background:#161616}
.ftw070 .ftw-stat{flex:1 1 150px;min-width:0;text-align:center;background:#303030;padding:14px 6px;font-size:14px}
.ftw070 .ftw-stat strong{display:block;color:#ffb360;font-size:26px;line-height:1.3}
.ftw070 .ftw-block{padding:19px 22px}
.ftw070 .ftw-feature{border-top:4px solid #e59344;background:#303030}
.ftw070 .ftw-link{display:inline-block;padding:8px 14px;color:#21170d;background:#e59344;font-weight:650;text-decoration:none}
.ftw070 img{display:block;width:100%;height:auto;margin:0}
.ftw070 .ftw-shot{flex:1 1 250px;min-width:0;background:#303030}
.ftw070 .ftw-shot p{padding:11px 15px;margin:0;font-size:14px}
.ftw070 kbd{background:#e59344;color:#21170d;box-shadow:none;border:none;border-radius:0;font:600 14px/1.7 sans-serif;padding:2px 7px;white-space:nowrap}
.ftw070 .ftw-label{display:flex;justify-content:space-between;gap:10px;font-size:15px;font-weight:600}
.ftw070 .ftw-track{background:#494949;height:10px;margin:5px 0 13px}
.ftw070 .ftw-fill{display:block;height:10px;background:#e59344}
.ftw070 .ftw-slomo{width:13.48%;background:#c7c7c7}
.ftw070 .ftw-visible{width:86.93%}
.ftw070 .ftw-loading{width:100%}
</style>
<div class="ftw-intro">
<h2>Spend your evening building</h2>
<p>Need 120 more parts from a line making two per minute? You can wait an hour, or give the factory that hour now. You decide the pace. Your design still determines what the line can produce.</p>
<p>Press <kbd>F7</kbd> to start continuous warp, or use <kbd>Alt + &#96;</kbd> to pick a timed run in <a href="https://ficsit.app/mod/FactoryModPanel">Factory Mod Panel</a>.</p>
</div>
<div class="ftw-row">
<div class="ftw-stat"><strong>1 hour</strong>extra factory time</div>
<div class="ftw-stat"><strong>43.5 seconds</strong>real time, median</div>
<div class="ftw-stat"><strong>59 min 16 s</strong>saved vs. waiting at 1×</div>
</div>
<div class="ftw-block">
<p class="ftw-small">Three runs of the pinned 1 hour preset on one T8 save took 35.9–67.1 seconds in loading-screen mode. A much larger WorldPower save took 70 seconds for five factory minutes. Your hardware and factory matter.</p>
</div>
<div class="ftw-row">
<div class="ftw-shot"><a href="https://raw.githubusercontent.com/Sakura1618/FactoryTickWarp/c1d848845f04c43a63bfa0d9358c3af2aaf40f19/docs/screenshots/warp-timed-en.png"><img src="https://raw.githubusercontent.com/Sakura1618/FactoryTickWarp/c1d848845f04c43a63bfa0d9358c3af2aaf40f19/docs/screenshots/warp-timed-en.png" alt="Enter ten factory minutes or choose a one-hour or 24-hour preset"></a><p><strong>Set a target.</strong> Add minutes, one hour or 24 hours. A timed run stops automatically.</p></div>
<div class="ftw-shot"><a href="https://raw.githubusercontent.com/Sakura1618/FactoryTickWarp/c1d848845f04c43a63bfa0d9358c3af2aaf40f19/docs/screenshots/warp-complete-en.png"><img src="https://raw.githubusercontent.com/Sakura1618/FactoryTickWarp/c1d848845f04c43a63bfa0d9358c3af2aaf40f19/docs/screenshots/warp-complete-en.png" alt="The first test finished with 60.000 factory minutes added in 0.60 real minutes"></a><p><strong>See the result.</strong> The first run added 60 factory minutes in 35.9 seconds. The panel rounds that to 0.60 real minutes.</p></div>
</div>
<div class="ftw-block">
<h3>Why use Warp instead of Slomo?</h3>
<p><strong>Slomo 10</strong> asks the whole world to run ten times faster. The factory can only process so much time per frame. <strong>Warp</strong> runs extra simulation steps for machines, belts, pipes and power while movement and travel stay on normal world updates.</p>
<p class="ftw-small">Factory seconds per real second, same T8 save, no external FPS cap</p>
<div class="ftw-label"><span>Slomo 10</span><span>6.65×</span></div>
<div class="ftw-track"><span class="ftw-fill ftw-slomo"></span></div>
<div class="ftw-label"><span>Warp · scene visible</span><span>42.90×</span></div>
<div class="ftw-track"><span class="ftw-fill ftw-visible"></span></div>
<div class="ftw-label"><span>Warp · loading screen</span><span>49.35×</span></div>
<div class="ftw-track"><span class="ftw-fill ftw-loading"></span></div>
<p>With the scene visible, Warp advanced the factory clock <strong>6.45 times as fast as Slomo 10</strong> in this test. The world clock ran at 1.00× with Warp and 10.02× with Slomo 10.</p>
<p class="ftw-small">Steam · Ryzen 7 9800X3D · three short windows per mode. The bars measure total conveyor clock advance. The panel shows extra time only. Item output depends on your supply chain. <a href="https://github.com/Sakura1618/FactoryTickWarp/blob/main/docs/Performance.md">Methods and larger saves</a> · <a href="https://github.com/Sakura1618/FactoryTickWarp/blob/main/docs/Measurements.md">All timings</a></p>
</div>
<div class="ftw-block ftw-feature">
<h3>Give Warp a home in Factory Mod Panel</h3>
<p>Bookmark <strong>Quick warp</strong>, <strong>Warp mode</strong> and <strong>Keep scene rendering</strong>. Press <kbd>Ctrl + Home</kbd> to see them on your Workbench. Both presets share one bookmark. Start the next hour from there with one click.</p>
<p>Use <kbd>Ctrl + F</kbd> to find another mod’s settings and <kbd>Ctrl + P</kbd> to pin a result beside Warp. Enable <strong>Open on workbench</strong> to go straight to your tools next time.</p>
<a class="ftw-link" href="https://ficsit.app/mod/FactoryModPanel">Get Factory Mod Panel 0.3.1+</a>
</div>
<a href="https://raw.githubusercontent.com/Sakura1618/FactoryTickWarp/c1d848845f04c43a63bfa0d9358c3af2aaf40f19/docs/screenshots/warp-workbench-en.png"><img src="https://raw.githubusercontent.com/Sakura1618/FactoryTickWarp/c1d848845f04c43a63bfa0d9358c3af2aaf40f19/docs/screenshots/warp-workbench-en.png" alt="Warp presets, mode, rendering switch and F7 on the Workbench beside optional Smart! and AutoSort settings"></a>
</div>

## How to play

- **Try ten minutes.** Type `/tick warp 10` in chat. Add `visible` to watch the factory. Warp does not require console cheats.
- **Run continuously.** In gameplay, press **F7** to start, pause or resume. During a timed run, F7 stops early. Use `/tick status` for progress or `/tick stop` to finish. You keep the time already simulated.
- **Choose how to watch.** The [loading screen](https://raw.githubusercontent.com/Sakura1618/FactoryTickWarp/c1d848845f04c43a63bfa0d9358c3af2aaf40f19/docs/screenshots/warp-loading-en.png) frees up time for simulation. Visible mode targets about 20 FPS without guests. Large saves may respond more slowly.
- **Check your inputs.** Fuel and materials are consumed. Full bins, power loss and empty belts still limit production. Vehicles and drones follow world time, so a route can fall behind.

## Install and multiplayer

**Windows x64 · Steam and Epic · CL 523335 · SML 3.12.1**. [Factory Mod Panel](https://ficsit.app/mod/FactoryModPanel) is required. Version 0.1.9 is the minimum, 0.2.0 adds key recording, and **0.3.1+** provides the Workbench shown here. Smart! and AutoSort are optional.

Solo players and listen hosts control Warp. Guests can join with SML alone. While a guest is joining or lacks Warp, extra speed is capped near +1.65×. Install the same Warp version on all clients for the full multiplayer budget. Belt visuals may catch up after the run. Steam was tested locally. Epic was built and package-checked. Dedicated servers are unsupported.

[English guide](https://github.com/Sakura1618/FactoryTickWarp#readme) · [简体中文](https://github.com/Sakura1618/FactoryTickWarp/blob/main/README.zh-CN.md) · [Manual install](https://github.com/Sakura1618/FactoryTickWarp/releases/tag/v0.7.0) · [Report an issue](https://github.com/Sakura1618/FactoryTickWarp/issues)
````

## Network Activity Transparency

Factory Tick Warp’s network activity is confined to the game’s existing multiplayer connection. The host checks for the mod on connected clients and sends a conveyor synchronization signal when a fast warp pauses or ends. Timing and status logs are written locally.

## AI Usage Transparency

Generative AI assisted with portions of the mod’s C++ code, build scripts, documentation, interface translations, listing text, release notes, and the SVG code for the listing logo. The screenshots were captured in Satisfactory.
