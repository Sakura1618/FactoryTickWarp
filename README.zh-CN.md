# Factory Tick Warp · 工厂快进

<img src="docs/branding/factory-tick-warp.png" alt="Factory Tick Warp 标志" width="92" height="92" align="right">

[Ficsit 安装页](https://ficsit.app/mod/FactoryTickWarp) · [Factory Mod Panel](https://ficsit.app/mod/FactoryModPanel) · [English](README.md) · [性能实测](docs/Performance.zh-CN.md) · [手动下载](https://github.com/Sakura1618/FactoryTickWarp/releases) · [更新记录](CHANGELOG.md)

**把今晚留给下一条产线。** 你刚接好最后一段传送带，下一阶段还缺 120 个零件。按每分钟 2 个算，仓库要等一小时才能攒够。现在可以点一下「1 小时」，等这条线跑完，今晚就能继续盖厂。

游戏的默认生产节奏是一个选项。你可以享受慢慢积累的过程，也可以把等待压缩掉。机器、传送带、管网和电网照常参与模拟。配方怎么选、原料够不够、电网稳不稳，仍由你的设计决定。

在 T8 测试档里，从 [Factory Mod Panel 工作台](https://ficsit.app/mod/FactoryModPanel) 启动「1 小时」，三轮实测的**现实耗时中位数为 43.5 秒**。对照正常等待一小时，约省下 **59 分 16 秒**。大型全图发电档的负载高得多，追加 5 分钟约用了 70 秒。[查看测量条件和逐轮数据](docs/Performance.zh-CN.md)

![工作台里的工厂快进预设、模式、场景渲染和快捷键，以及 Smart! 与 AutoSort 入口](docs/screenshots/warp-workbench-zh-CN.png)

## 先试一次短快进

1. 在 [Satisfactory Mod Manager](https://smm.ficsit.app/) 安装 **Factory Tick Warp**。需要 **SML 3.12.1** 和 **[Factory Mod Panel](https://ficsit.app/mod/FactoryModPanel) 0.1.9 或更高版本**。使用图中的工作台，请选择面板 **0.3.1 或更新版本**。
2. 进入存档，先确认进料、燃料和输出空间充足。在**聊天框**输入 `/tick warp 10`，额外推进 10 个工厂分钟，到点自动结束。
3. 想精确指定时间，按 <kbd>Alt</kbd> + <kbd>&#96;</kbd>（反引号），打开「工厂快进 → 快进控制」。可直接点「1 小时」「24 小时」，也可选「定时」并输入分钟数。无需先启用控制台作弊。

| 知道需要等多久 | 想边跑边看 |
| --- | --- |
| [![定时模式可以输入 10 个工厂分钟](docs/screenshots/warp-timed-zh-CN.png)](docs/screenshots/warp-timed-zh-CN.png) | [![持续快进、保留场景渲染和 F7 绑定](docs/screenshots/warp-controls-zh-CN.png)](docs/screenshots/warp-controls-zh-CN.png) |
| **定时快进**达到目标后自动结束。按 **F7** 可提前结束并保留已经推进的时间。 | **持续快进**时，游戏内按 **F7** 开始，再按暂停并返回场景，第三次按下继续。需要结束时选「停止」。 |

## 搭配 Factory Mod Panel，把快进放在手边

[**获取 Factory Mod Panel**](https://ficsit.app/mod/FactoryModPanel) · [面板中文指南](https://github.com/Sakura1618/FactoryModPanel/blob/main/README.zh-CN.md)

在面板 0.3.1 或更新版本里，点「快速预设」「快进模式」「保留场景渲染」「快进快捷键」旁的书签，再按 **Ctrl + Home** 返回工作台。1 小时和 24 小时两个按钮共用一个书签。以后点工作台里的「1 小时」就能直接启动。想再省一步，点左下角齿轮，开启「快捷键直达工作台」。

按 **Ctrl + F** 搜索其他模组的设置，用 **Ctrl + P** 固定结果。比如把 Smart! 的 HUD 设置、AutoSort 的配置入口和快进放在一起。它们都是可选模组。某个启动控件在快进期间暂时不可用时，回到「快进控制」即可查看当前的暂停、继续或停止操作。

| 任务进行中 | 达到目标后 |
| --- | --- |
| [![加载界面显示工厂分钟、耗时、倍率与停止按键](docs/screenshots/warp-loading-zh-CN.png)](docs/screenshots/warp-loading-zh-CN.png) | [![中文实测的工作台任务自动完成，追加 60.000 分钟，现实耗时 0.73 分钟](docs/screenshots/warp-complete-zh-CN.png)](docs/screenshots/warp-complete-zh-CN.png) |

默认加载界面会暂停绘制 3D 场景，把更多时间留给工厂模拟。需要观察产线时，开启「保留场景渲染」或单次输入 `/tick warp 10 visible`。无访客时，保留画面的快进目标约为 20 FPS。大型工厂的进度和按键响应可能变慢。

## 和常用的 Slomo 有什么区别？

[Slomo](https://dev.epicgames.com/documentation/unreal-engine/API/Runtime/Engine/UCheatManager/Slomo?application_version=5.6) 是 Unreal 的全局时间倍率命令，[SML 提供启用入口](https://docs.ficsit.app/satisfactory-modding/latest/SMLChatCommands.html)。想让移动等世界行为也跟着变速，Slomo 很方便。但常规工厂每帧能接收的模拟时间有限，世界跑到 10 倍时，工厂可能跟不上。

**Warp 专门给工厂追加模拟步数。** 想攒一批材料、观察下游堵不堵，直接指定需要的工厂分钟数即可。玩家移动、车辆行驶、无人机飞行和世界计时仍按普通世界更新推进。运输依赖车辆或无人机的产线，可能先耗尽现有库存。

| 同一 T8 存档，取消外部限帧 | 世界时钟 | 工厂时钟 |
| --- | ---: | ---: |
| 正常运行 | 1.00× | 1.00× |
| `Slomo 2` | 2.00× | 1.81× |
| `Slomo 10` | 10.02× | 6.65× |
| **Warp 保留画面** | **1.00×** | **42.90×** |
| **Warp 加载界面** | **0.98×** | **49.35×** |

同样保留画面时，这组实测里 Warp 的工厂推进速度约为 **Slomo 10 的 6.45 倍**。把外部帧率上限设为 20 FPS 后，两者分别为 13.36 倍和 1.18 倍。表格用传送带模拟时钟的总推进量计算，每个条件取三个短窗口的中位数，处理器为 Ryzen 7 9800X3D。面板里的 **+×** 只统计额外推进量。[测试方法与大型存档表现](docs/Performance.zh-CN.md) · [原始计时数据](docs/Measurements.md)

快进仍会消耗燃料和原料。缺料、跳闸、仓库满了都会影响产量。提前停止会保留已经模拟的进度。游戏暂停或保存期间，Warp 会等到游戏恢复。离开世界会结束当前任务。运行中不能重复启动。

## 聊天命令与设置

由单人玩家或联机房主在聊天框内输入。

| 命令 | 作用 |
| --- | --- |
| `/tick warp 10` | 额外推进 10 个工厂分钟后自动结束。 |
| `/tick warp 10 visible` | 只为本次任务开启场景渲染。 |
| `/tick warp forever` 或 `/tick warp` | 开始持续快进。 |
| `/tick status` | 查询进度与平均额外倍率。 |
| `/tick stop` | 结束快进，保留已推进的时间。 |

最小输入为 **0.001 工厂分钟**，小数点使用英文句点。定时目标只计算额外推进量，游戏常规工厂更新仍可以同时发生。

面板 0.2.0 起可点击「快进快捷键」录入单键或组合键，按 **Esc** 取消。面板 0.1.9 提供 F1–F12 下拉选项。打开面板和启动快进各用一个按键，请分别绑定。控制页和加载界面跟随面板的 13 种语言，侧栏名称在重启后更新。

配置保存在 `%LOCALAPPDATA%\FactoryGame\Saved\Config\Windows\FactoryTickWarp.ini` 的 `[Warp]` 节下，默认值为 `Shortcut=F7` 和 `RenderScene=0`。退出游戏后可以手动编辑，或通过 `-FactoryTickWarpConfig="<路径>"` 选择独立测试配置。

## 联机与手动安装

- **单人或玩家主机**　由房主控制快进。安装 SML 的访客可以装或不装 Warp。访客正在加入或未安装 Warp 时，额外倍率上限约为 **+1.65×**。仅当常规工厂速度保持 1 倍时，合计才约为 2.65 倍。
- **所有访客与房主使用相同 Warp 版本**　可使用完整联机快进预算。传送带画面可能暂时落后，快进结束后通过游戏原有联机连接追同步。两种配置都经过 Steam 本机双客户端验证，未做公网实测。
- **Windows x64 · CL 523335**　包内有 Steam 和 Epic 各自的客户端模块。实机验证使用 Steam。Epic 完成编译和包检查，当前不支持专用服务器。

手动安装时先关闭游戏，将旧版整个插件目录移到 `Mods` 外备份。把 [FactoryTickWarp-0.7.0-Windows.zip](https://github.com/Sakura1618/FactoryTickWarp/releases/download/v0.7.0/FactoryTickWarp-0.7.0-Windows.zip) 解压到 `FactoryGame/Mods`，保留两个平台的模块和完整的 `Content` 目录。确认存在 `FactoryGame/Mods/FactoryTickWarp/FactoryTickWarp.uplugin`。另装 [Factory Mod Panel](https://github.com/Sakura1618/FactoryModPanel/releases) 时，将面板包 `Windows/` 内的内容放入 `FactoryGame/Mods/FactoryModPanel/`。卸载 Warp 时，关闭游戏后移出其目录即可。

## 从源码构建

使用 [SML 3.12.1 Starter](https://github.com/satisfactorymodding/SatisfactoryModLoader/releases/tag/v3.12.1)、Coffee Stain **5.6.1-css-87** 引擎、Wwise **2025.1.6.9117**、VS 2022 C++ 工具、Windows SDK 和 PowerShell 7.2 或更高版本。复建 0.7.0 发行包时，将 [Factory Mod Panel 0.2.0 源码](https://github.com/Sakura1618/FactoryModPanel/tree/v0.2.0) 放入 Starter 的 `Mods/FactoryModPanel`，供 UBT 链接并提供 v4 头文件。运行时也兼容面板 0.1.9 的 v3 API。构建前请关闭编辑器。[开发环境说明](https://docs.ficsit.app/satisfactory-modding/latest/Development/BeginnersGuide/dependencies.html)

```powershell
pwsh -File .\build.ps1 -Project 'D:\Modding\Starter\FactoryGame.uproject' -EngineRoot 'D:\Modding\CSS-87'
```

脚本把本仓库的 `Source` 和 `Config` 挂到 `Mods/FactoryTickWarp`，也支持直接在该目录中构建。编译 FactoryEditor 后调用 Alpakit 的 `PackagePlugin -merge`，并核对两个平台的模块清单、导入表及资源容器。手动安装包、SMR 用的 `FactoryTickWarp.zip`、源码快照与哈希清单位于 `dist/<版本>/`。[复建与发布检查](docs/Release.md) · [Ficsit 页面](docs/ficsit-app.md) · [Alpakit 发布目标](https://docs.ficsit.app/satisfactory-modding/latest/Development/BeginnersGuide/ReleaseMod.html)

插件使用 UE 标准模块入口，由 SML 注册工厂更新和访客刷新回调。[Access Transformers](https://docs.ficsit.app/satisfactory-modding/latest/Development/ModLoader/AccessTransformers.html) 在编译期为管网更新和传送带刷新助手声明友元访问。快捷键由 Slate 处理，进度显示使用游戏原生的 UMG 加载界面。

在编辑器运行 `Automation RunTests FactoryTickWarp.Timing` 可检查步长和定时尾步。在 VS 2022 x64 开发者命令提示符运行 `cl /std:c++20 /EHsc /W4 /WX tests\WarpBudget.cpp && WarpBudget.exe` 可单独检查帧预算。

在游戏日志中搜索 `LogFactoryTickWarp`，也可用 `-FactoryTickWarpLog="<路径>"` 输出独立诊断日志。反馈时请附游戏 CL、SML 版本和相关日志片段。[反馈问题](https://github.com/Sakura1618/FactoryTickWarp/issues)

## 许可证和致谢

[MIT 许可证](LICENSE) · [Factory Mod Panel 接口源码](https://github.com/Sakura1618/FactoryModPanel/tree/v0.2.0/Source/FactoryModPanel/Public)。截图中使用了 Coffee Stain Studios 的《幸福工厂》画面。
