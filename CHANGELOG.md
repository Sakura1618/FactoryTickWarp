# Changelog

## 0.7.1

- Support Satisfactory 1.2.5.3 (CL 588266) and set this build as the minimum. Install Factory Mod Panel 0.3.2 or newer and SML 3.12.1.
- Keep existing shortcuts, settings, time budgets and multiplayer behavior. The previous performance measurements are from 0.7.0.

## 0.7.0

- Rebuilt the plugin with UnrealBuildTool and Alpakit. The Windows package now contains separate Steam and Epic client modules.
- Moved /tick to the SML command registry, shortcuts to Slate and the progress screen to the game viewport. Existing settings and the panel's v3 and v4 APIs are supported.
- Removed manual module loading, Steam-specific offsets, decorated-symbol lookups and the bundled MinHook library. The game now owns all machine group scheduling.
- Limited solo loading-screen batches to 340 ms to reduce delays in world updates. Performance varies by save. Kept the 33 ms substep ceiling, multiplayer limits and conveyor refresh.

## 0.6.0

- Balance native machine groups on sub-millisecond factory steps when playing alone, including on listen servers without guests.
- Amortize regular world updates across longer loading-screen batches. The shortcut remains active within each batch. Progress can refresh less often on heavy saves.
- Round visible warps to the nearest estimated substep and target about 20 FPS without guests. Listen hosts previously targeted 30 FPS even when playing alone.
- Retain the existing time budget and single substeps when guests join. Keep the native 33 ms step ceiling and the previous machine, conveyor, pipe and power update order.

## 0.5.4

- Accept Factory Mod Panel 0.1.9 and later. Panel 0.2.0 supports single keys and modifier chords. Panel 0.1.9 offers the F1–F12 selector.
- Show the frame-rate and simulation-speed explanation directly below **Keep scene rendering** and above **Warp shortcut**.

## 0.5.3

- Record single keys and modifier chords on the warp controls page with Factory Mod Panel API v4. Older panels keep the F1–F12 selector. The loading screen and run controls show the saved binding.

## 0.5.2

- Give scene rendering and the shortcut separate rows on the warp controls page.

## 0.5.1

- Put the scene rendering toggle and shortcut selector on the warp controls page alongside presets and live progress.
- Require Factory Mod Panel 0.1.9 and SML 3.12.1 in the mod descriptor.

## 0.5.0

- Add a segmented warp-mode selector, paired live statistics, and a settings page through Factory Mod Panel, with fallbacks for older panels.
- Translate the control page, settings, and loading screen into Factory Mod Panel’s 13 bundled languages.
- Press F7 to start, pause, or resume a continuous warp. Rebind the key in Warp settings. Timed warps can still be stopped with the shortcut.
- Default to continuous warp with scene rendering off. Save the rendering preference, explain the frame-rate tradeoff in settings, and show where to enable rendering from the loading screen.

## 0.4.1

- Display Factory Tick Warp controls, loading-screen progress, and chat feedback in English.
- Keep the scene visible if the native warp loading screen cannot open.
- Build from a clean checkout with the included panel headers and an explicit game install directory.
- Package separate manual-install and Satisfactory Mod Repository ZIPs with license notices.

## 0.4.0

- Batch up to two native factory substeps when there are no guests. Use the measured frame budget to decide when to pair them in visible mode.
- Sample the cost of native machine groups in larger factories and dispatch the slowest groups first.
- Improve timing diagnostics for factory, pipe, and power updates.

## 0.3.1

- Show the one-hour and 24-hour presets side by side with Factory Mod Panel 0.1.7 or later.

## 0.3.0

- Add quick warps for one and 24 factory hours.
- Give the solo loading-screen mode an adaptive simulation budget.
- Use `/tick status` for on-demand progress and remove periodic chat reports.

## 0.2.x

- Add Factory Mod Panel controls, the loading-screen progress display, and conveyor synchronization for guests.

## 0.1.0

- Introduce timed and continuous factory fast-forward for Steam Windows x64 on build CL 523335.
