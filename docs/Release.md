# Rebuilding and checking Factory Tick Warp 0.7.0

[Measured performance](Performance.md) · [中文实测](Performance.zh-CN.md) · [Source at v0.7.0](https://github.com/Sakura1618/FactoryTickWarp/tree/v0.7.0)

The original release was compiled against Factory Mod Panel 0.2.0. Use that version for a byte comparison. The runtime minimum is 0.1.9. The updated guide and screenshots use Panel 0.3.1 and the original, unchanged Warp 0.7.0 Steam DLL.

## Toolchain

- SML 3.12.1 Starter at `0170e5feece4bebcb4baa2ec4806587300160285`
- Unreal Engine 5.6.1-css-87 and Wwise 2025.1.6.9117.4248
- Visual Studio 2022 x64 tools 14.44.35229 and Windows SDK 10.0.26100
- [Factory Mod Panel v0.2.0](https://github.com/Sakura1618/FactoryModPanel/tree/v0.2.0) in the Starter's `Mods/FactoryModPanel` directory
- PowerShell 7.2 or newer

## Build and compare

1. Extract the source archive into a fresh directory. Use a Starter without a previous Warp checkout or cached Warp module. Keep the SML Access Transformers plugin enabled. UnrealHeaderTool reads the friend declarations from `Config/AccessTransformers.ini`.
2. Run the following commands from the extracted directory. Substitute your own Starter and engine paths.

```powershell
pwsh -File .\build.ps1 -Project 'D:\Modding\Starter\FactoryGame.uproject' -EngineRoot 'D:\Modding\CSS-87'
pwsh -File .\tools\Verify-Release.ps1 -Archive .\dist\0.7.0\FactoryTickWarp.zip
```

3. Check the logs for an actual compile and link for both launcher variants. The build uses FactoryEditor followed by Alpakit's Windows release task. Each variant imports the matching game, SML and Factory Mod Panel modules. Alpakit generates the module manifests.
4. Compare the two DLL hashes with the corresponding entries in the published build receipt. The input ZIP, the manual ZIP, the SMR ZIP and the Windows package served by SMR can have different archive hashes. For an independent build, record the compiler and SDK versions alongside the DLL digests. Byte identity across different toolchains is not guaranteed.
5. Run the local SMR validator against the Windows upload archive. The root must be `Windows/`. The manual archive has the same payload under `FactoryTickWarp/`. Only the two client DLLs, their module manifests, the descriptor, the license and the three content containers belong in these packages.

## Runtime checks

Run `Automation RunTests FactoryTickWarp.Timing` in the editor and confirm the test name and successful result in the automation report. In a separate game profile, load copies of a small and a large save, allow streaming to settle, and time identical durations with rendering off and on. Record the game version, native substeps, updates, frame and CPU samples, and inventory, conveyor, power and fluid state in saves written before and after a run.

Verify the command and panel controls, pause, resume, stop, input focus, persistence after restart and leaving the world. Exercise joins and disconnects on a listen server, both with and without Warp on the guest. The networked fallback uses one substep per update. Guests without Warp have a separate rate limit.

For the Workbench test, pin the **Quick warp** row on Panel 0.3.1 and reopen the same save copy for each trial. Start the one-hour button from the Workbench. Check for an automatic completion, exactly 3,600 extra seconds, 109,091 substeps at 33 ms and restored scene drawing. Record the wall time from the Warp log. For a Slomo comparison restore global dilation to 1 before using Warp, and compare the same conveyor clock over real time in every condition. [Measurement data](Measurements.md)

A successful local build, scan or smoke test alone does not establish SMR approval. Verify the public release, platform files, dependencies and download hashes separately.

[Alpakit release guide](https://docs.ficsit.app/satisfactory-modding/latest/Development/BeginnersGuide/ReleaseMod.html) · [SML native callbacks](https://docs.ficsit.app/satisfactory-modding/latest/Development/Cpp/hooking.html) · [Access Transformers](https://docs.ficsit.app/satisfactory-modding/latest/Development/ModLoader/AccessTransformers.html)
