# Factory Tick Warp 工厂快进

<img src="docs/branding/factory-tick-warp.png" alt="Factory Tick Warp 标志" width="96" height="96" align="right">

[English](README.md) · [下载](https://github.com/Sakura1618/FactoryTickWarp/releases) · [更新记录](CHANGELOG.md)

在《幸福工厂》中加速生产机器、传送带、管网和电网。可以额外推进指定的工厂模拟时间，也可以持续运行到手动停止。快进时可以使用加载界面提高速度，也可以保留场景观察运行效果。

![Factory Mod Panel 中的英文快进面板，含 1 小时和 24 小时预设](docs/screenshots/warp-controls-en.png)

## 安装

**支持的环境**为 Steam Windows x64 版《幸福工厂》 **1.2.5.2（CL 523335）**，使用 **SML 3.12.1**。适用于单人和玩家主机联机。

1. 使用 Satisfactory Mod Manager 安装 SML 3.12.1。 [Satisfactory Mod Manager](https://smm.ficsit.app/)
2. 下载 `FactoryTickWarp-<version>-Steam-523335.zip`，解压到 `FactoryGame/Mods`。模组描述文件应位于 `FactoryGame/Mods/FactoryTickWarp/FactoryTickWarp.uplugin`。 [GitHub Releases](https://github.com/Sakura1618/FactoryTickWarp/releases)
3. 载入存档。需要图形界面时，安装 Factory Mod Panel，然后按 **Alt** + `` ` `` 打开面板。 [Factory Mod Panel](https://github.com/Sakura1618/FactoryModPanel)

手动卸载时先退出游戏，再移除 `FactoryGame/Mods` 下的 `FactoryTickWarp` 文件夹。

## 在游戏内使用

在共享面板里打开 **Factory Tick Warp → Warp controls**。**Warp 1 hour** 和 **Warp 24 hours** 分别额外推进 60 或 1,440 个工厂模拟分钟。也可选 **Timed** 输入分钟数，或选 **Continuous** 持续快进，再点击 **Start warp**。从 Factory Mod Panel 0.1.7 起，两个预设按钮并排显示。截图使用 0.1.8，快进界面为英文。

默认加载界面显示进度、额外推进的时间、现实耗时和平均额外速度。游戏窗口有焦点时按 **F7** 可停止。开启 **Keep the scene visible** 可保留场景，并通过面板查看进度或点击 **Stop**。

![英文定时快进加载界面，显示额外推进的工厂时间和 F7 停止快捷键](docs/screenshots/warp-loading-en.png)

### 聊天命令

由单人玩家或联机主机在游戏聊天框输入。单独安装 Factory Tick Warp 时也可以使用聊天命令和 **F7**。

| 命令 | 效果 |
| --- | --- |
| `/tick warp 10` | 额外推进 10 个工厂分钟后自动停止。 |
| `/tick warp 10 visible` | 额外推进 10 个工厂分钟，并保留场景。 |
| `/tick warp forever` | 持续快进，也可简写为 `/tick warp`。 |
| `/tick status` | 查询当前快进进度。 |
| `/tick stop` | 停止并保留已推进的工厂时间。 |

小数使用点号，定时快进最短为 **0.001 工厂分钟**。目标时间只统计模组额外推进的部分，常规世界更新也会继续推进生产。暂停游戏或存档期间，快进会等待。离开当前世界会结束快进。

## 联机

由本机主机启动和停止快进。已安装 SML 的访客可以加入。安装本模组的访客请使用与主机相同的版本。

- 有未安装本模组的访客连接或正在加入时，主机把额外速度限制在约 **+1.65 倍**。工厂常规速度约为 1 倍时，总速度约为 **2.65 倍**。
- 所有在场访客都安装本模组时，主机可以使用完整的模拟预算。快进过程中访客的传送带显示可能落后，结束后由访客侧模组通过游戏原有的传送带同步机制追上。

## 模拟范围

模组额外推进生产机器、传送带、管网及电网模拟。玩家和车辆移动、无人机航行与世界计时器随常规世界更新。实际快进速度取决于工厂规模、硬件和显示模式。加载界面模式暂停 3D 场景绘制，为工厂模拟分配更多时间。

没有访客时，模组可以一次提交两个最长 33 毫秒的原生子步。机器、传送带和管网按原生子步更新，电网每次提交更新一次。对于规模较大的工厂，模组会抽样测量原生机器分组，再优先把耗时较长的分组分发给游戏工作线程。 [Satisfactory Factory Tick 文档](https://docs.ficsit.app/satisfactory-modding/latest/Development/Satisfactory/FactoryTick.html)

## 从源码构建

需要 PowerShell 7、含 Windows SDK 的 Visual Studio 2022 x64 C++ Build Tools，以及已安装 SML 3.12.1 的 Steam CL 523335。仓库内含可选面板所需的公开 API 头文件。

```powershell
pwsh -File .\build.ps1 -GameRoot '<Satisfactory 安装目录>'
```

构建时按 `profiles/steam-523335.json` 核对 DLL 的 SHA-256，启动时也会在安装原生钩子前检查二进制标识。`dist/` 包含手动安装 ZIP 和用于 Satisfactory Mod Repository 的 Windows 上传包 `FactoryTickWarp.zip`。 [SMR 发布材料](docs/ficsit-app.md)

排查问题时可查看模组目录中的 `FactoryTickWarp.log`，或使用启动参数 `-FactoryTickWarpLog="<路径>"` 指定日志文件。反馈时请附上游戏构建号、SML 版本和相关日志片段。 [反馈问题](https://github.com/Sakura1618/FactoryTickWarp/issues)

## 许可证和致谢

Factory Tick Warp 源码和文档采用 MIT 许可证。随附的 MinHook 1.3.4 源码包含独立 BSD 声明。 [MIT 许可证](LICENSE) · [MinHook 声明](vendor/minhook/LICENSE.txt)

面板头文件来自采用 MIT 许可证的 Factory Mod Panel 0.1.8。截图中使用了 Coffee Stain Studios 的《幸福工厂》画面。 [面板头文件来源](https://github.com/Sakura1618/FactoryModPanel/tree/aad13cddb908a978600d0fe4e8bef3460e1e4bef/include) · [面板许可证](vendor/FactoryModPanel/LICENSE)
