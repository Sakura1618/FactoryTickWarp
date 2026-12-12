# Factory Tick Warp 工厂快进

<img src="docs/branding/factory-tick-warp.png" alt="Factory Tick Warp 标志" width="96" height="96" align="right">

[English](README.md) · [下载](https://github.com/Sakura1618/FactoryTickWarp/releases) · [更新记录](CHANGELOG.md)

在《幸福工厂》中加速生产机器、传送带、管网和电网。可以额外推进指定的工厂模拟时间，也可以进行随时暂停和继续的持续快进。

![快进设置中，渲染帧率提示位于保留场景渲染与快进快捷键之间](docs/screenshots/warp-controls-zh-CN.png)

## 安装

适用于《幸福工厂》**CL 523335** 的 Windows x64 客户端。安装包包含 Steam 和 Epic 各自的游戏模块。Steam 已验证单人和玩家主机联机，Epic 已完成编译和发行包检查。本版不提供专服模块。

1. 安装 **SML 3.12.1** 和 **Factory Mod Panel 0.1.9 或更高版本**。面板 0.2.0 支持直接录入键盘快捷键。 [Satisfactory Mod Manager](https://smm.ficsit.app/) · [Factory Mod Panel](https://ficsit.app/mod/FactoryModPanel)
2. 手动升级时先关闭游戏，将旧 `FactoryTickWarp` 整个文件夹移到 `Mods` 外。把 `FactoryTickWarp-<version>-Windows.zip` 解压到 `FactoryGame/Mods`，保留两个平台的模块和完整的 `Content` 目录。模组描述文件应位于 `FactoryGame/Mods/FactoryTickWarp/FactoryTickWarp.uplugin`。 [GitHub Releases](https://github.com/Sakura1618/FactoryTickWarp/releases)
3. 载入存档，按 **Alt** + `` ` `` 打开 Factory Mod Panel。

手动卸载时先退出游戏，再移除 `FactoryGame/Mods` 下的 `FactoryTickWarp` 文件夹。

## 在游戏内使用

在共享面板里打开 **工厂快进 → 快进控制**。默认选择**持续**，点击**开始**即可快进。也可以切换到**定时**并输入分钟数。**1 小时**和 **24 小时**预设分别额外推进 60 或 1,440 个工厂模拟分钟。运行时并排显示现实耗时与平均额外速度。

游戏窗口有焦点时，按 **F7** 开始持续快进。再次按下可暂停，恢复场景并保留已推进的时间。第三次按下继续同一次快进。定时快进期间按此键会提前停止。也可以在快进控制页点击**暂停**、**继续**或**停止**。

在**快进设置**中开启**保留场景渲染**，即可在快进期间观察工厂。复选框下方会提示，快进时游戏会降低渲染帧率来加快工厂模拟。默认关闭时，加载界面会显示进度和当前快捷键。

提示下方是**快进快捷键**。使用面板 0.2.0 时，点击当前绑定，再按所需单键或组合键即可保存，**Esc** 取消录入。面板 0.1.9 提供 **F1–F12** 列表。

界面和加载提示跟随 Factory Mod Panel 的有效语言，内置与面板一致的 13 种翻译。切换面板语言后，页面内容即时更新。导航标题在下次启动时使用所选语言。

![持续快进加载界面，显示耗时和 F7 暂停快捷键](docs/screenshots/warp-loading-en.png)

### 聊天命令

由单人玩家或联机主机在游戏聊天框输入。

| 命令 | 效果 |
| --- | --- |
| `/tick warp 10` | 额外推进 10 个工厂分钟后自动停止。 |
| `/tick warp 10 visible` | 额外推进 10 个工厂分钟，并在本次快进中开启场景渲染。 |
| `/tick warp forever` | 持续快进，也可简写为 `/tick warp`。 |
| `/tick status` | 查询当前快进进度。 |
| `/tick stop` | 停止并保留已推进的工厂时间。 |

小数使用点号，定时快进最短为 **0.001 工厂分钟**。目标时间只统计模组额外推进的部分，常规世界更新也会继续推进生产。暂停游戏或存档期间，快进会等待。离开当前世界会结束快进。

快进设置保存在 `%LOCALAPPDATA%\FactoryGame\Saved\Config\Windows\FactoryTickWarp.ini` 的 `[Warp]` 节下。默认值为 `Shortcut=F7` 和 `RenderScene=0`，可在退出游戏后手动编辑。测试时可用启动参数 `-FactoryTickWarpConfig="<路径>"` 指定独立配置文件。

## 联机

由本机主机启动和停止快进。已安装 SML 的访客可以加入。安装本模组的访客请使用与主机相同的版本。

- 有未安装本模组的访客连接或正在加入时，主机把额外速度限制在约 **+1.65 倍**。工厂常规速度约为 1 倍时，总速度约为 **2.65 倍**。
- 所有在场访客都安装本模组时，主机可以使用完整的模拟预算。快进过程中访客的传送带显示可能落后，结束后由访客侧模组通过游戏原有的传送带同步机制追上。

## 模拟范围

模组额外推进生产机器、传送带、管网及电网模拟。玩家和车辆移动、无人机航行与世界计时器随常规世界更新。实际快进速度取决于工厂规模、硬件和显示模式。加载界面模式暂停 3D 场景绘制，为工厂模拟分配更多时间。

没有访客时，模组可以一次提交两个最长 33 毫秒的原生子步。机器、传送带和管网按原生子步更新，电网每次提交更新一次。机器分组及并行调度由游戏负责。[工厂 Tick 文档](https://docs.ficsit.app/satisfactory-modding/latest/Development/Satisfactory/FactoryTick.html)

独自游玩时，加载界面每批快进的现实时间预算为 180–340 毫秒。Slate 在批次之间处理按键。大存档的进度刷新和按键响应可能较慢。开启**保留场景渲染**时，独自快进以约 20 帧/秒为目标。依赖车辆或无人机运输的工厂需要留意世界时间，长帧可能让交通变慢。

对比性能时，请用相同存档、画面模式和快进时长。面板显示的额外倍率等于额外工厂秒数除以实际耗时。大型工厂的常规更新可能低于 1 倍速，要了解总模拟速度可以查看 Factory Tick HUD 的实测值。

## 从源码构建

使用 [SML 3.12.1 Starter](https://github.com/satisfactorymodding/SatisfactoryModLoader/releases/tag/v3.12.1)、Coffee Stain **5.6.1-css-87** 引擎、Wwise **2025.1.6.9117**、VS 2022 C++ 工具、Windows SDK 和 PowerShell 7.2 或更高版本。将 [Factory Mod Panel 0.2.0 源码](https://github.com/Sakura1618/FactoryModPanel/tree/v0.2.0) 放入 Starter 的 `Mods/FactoryModPanel`，供 UBT 链接并提供 v4 头文件。运行时也兼容面板 0.1.9 的 v3 API。构建前请关闭编辑器。[开发环境说明](https://docs.ficsit.app/satisfactory-modding/latest/Development/BeginnersGuide/dependencies.html)

```powershell
pwsh -File .\build.ps1 -Project 'D:\Modding\Starter\FactoryGame.uproject' -EngineRoot 'D:\Modding\CSS-87'
```

脚本把本仓库的 `Source` 和 `Config` 挂到 `Mods/FactoryTickWarp`，也支持直接在该目录中构建。编译 FactoryEditor 后调用 Alpakit 的 `PackagePlugin -merge`，并核对两个平台的模块清单、导入表及资源容器。手动安装包、SMR 用的 `FactoryTickWarp.zip`、源码快照与哈希清单位于 `dist/<版本>/`。[发布检查](docs/ficsit-app.md) · [Alpakit 发布目标](https://docs.ficsit.app/satisfactory-modding/latest/Development/BeginnersGuide/ReleaseMod.html)

插件使用 UE 标准模块入口，由 SML 注册工厂更新和访客刷新回调。[Access Transformers](https://docs.ficsit.app/satisfactory-modding/latest/Development/ModLoader/AccessTransformers.html) 在编译期为管网更新和传送带刷新助手声明友元访问。快捷键由 Slate 处理，进度显示使用游戏原生的 UMG 加载界面。

在编辑器运行 `Automation RunTests FactoryTickWarp.Timing` 可检查步长和定时尾步。在 VS 2022 x64 开发者命令提示符运行 `cl /std:c++20 /EHsc /W4 /WX tests\WarpBudget.cpp && WarpBudget.exe` 可单独检查帧预算。

在游戏日志中搜索 `LogFactoryTickWarp`，也可用 `-FactoryTickWarpLog="<路径>"` 输出独立诊断日志。反馈时请附游戏 CL、SML 版本和相关日志片段。[反馈问题](https://github.com/Sakura1618/FactoryTickWarp/issues)

## 许可证和致谢

[MIT 许可证](LICENSE) · [Factory Mod Panel 接口源码](https://github.com/Sakura1618/FactoryModPanel/tree/v0.2.0/Source/FactoryModPanel/Public)。截图中使用了 Coffee Stain Studios 的《幸福工厂》画面。
