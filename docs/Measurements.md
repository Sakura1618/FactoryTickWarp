# Factory Tick Warp 0.7.0 · measurement data / 实测数据

2026-12-12 · Steam CL 523335 · SML 3.12.1 · Ryzen 7 9800X3D · Windows x64

[Method and interpretation](Performance.md) · [测试方法和结论](Performance.zh-CN.md)

## T8 · clock samples / 同档时钟抽样

Rows are in measurement order. Times are differences between two observations, in seconds. Divide each clock delta by wall time to get its rate. TPS is the median of the HUD windows wholly inside that interval.

表格按采集顺序排列。每行时间均为两次读数的差，单位为秒。用相应时钟差除以现实耗时得到倍率。世界 TPS 取采样区间内完整 HUD 窗口的中位数。

| FPS cap | Mode | Pass | Wall s | World s | Conveyor s | World × | Factory × | World TPS |
| --- | --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 20 | Slomo 1 | 1 | 5.238 | 5.241 | 5.241 | 1.0006 | 1.0006 | 19.87 |
| 20 | Slomo 2 | 1 | 5.274 | 10.476 | 6.535 | 1.9863 | 1.2391 | 18.81 |
| 20 | Slomo 10 | 1 | 5.274 | 52.542 | 6.534 | 9.9625 | 1.2389 | 19.50 |
| 20 | Warp · visible | 1 | 5.346 | 5.424 | 47.317 | 1.0146 | 8.8509 | 19.92 |
| 20 | Slomo 2 | 2 | 5.141 | 10.291 | 6.337 | 2.0018 | 1.2326 | 19.03 |
| 20 | Slomo 10 | 2 | 5.315 | 53.195 | 6.271 | 10.0085 | 1.1799 | 17.31 |
| 20 | Warp · visible | 2 | 5.152 | 5.166 | 68.855 | 1.0027 | 13.3647 | 19.91 |
| 20 | Slomo 1 | 2 | 5.245 | 5.230 | 5.229 | 0.9971 | 0.9969 | 19.91 |
| 20 | Slomo 10 | 3 | 5.151 | 51.630 | 5.806 | 10.0233 | 1.1272 | 17.94 |
| 20 | Warp · visible | 3 | 5.197 | 5.172 | 201.277 | 0.9952 | 38.7295 | 19.97 |
| 20 | Slomo 1 | 3 | 5.260 | 5.257 | 4.897 | 0.9994 | 0.9310 | 17.43 |
| 20 | Slomo 2 | 3 | 5.141 | 10.290 | 6.604 | 2.0016 | 1.2846 | 19.91 |
| Off | Slomo 1 | 1 | 5.171 | 5.170 | 5.140 | 0.9998 | 0.9940 | 155.81 |
| Off | Slomo 2 | 1 | 5.169 | 10.310 | 8.381 | 1.9946 | 1.6214 | 51.03 |
| Off | Slomo 10 | 1 | 5.220 | 52.288 | 23.565 | 10.0169 | 4.5144 | 72.95 |
| Off | Warp · visible | 1 | 5.284 | 5.279 | 226.645 | 0.9991 | 42.8927 | 19.93 |
| Off | Warp · loading | 1 | 5.413 | 5.312 | 267.153 | 0.9813 | 49.3540 | 2.84 |
| Off | Slomo 2 | 2 | 5.153 | 10.307 | 9.339 | 2.0002 | 1.8123 | 110.81 |
| Off | Slomo 10 | 2 | 5.123 | 51.202 | 34.067 | 9.9945 | 6.6498 | 105.84 |
| Off | Warp · visible | 2 | 5.271 | 5.261 | 226.150 | 0.9981 | 42.9046 | 20.66 |
| Off | Warp · loading | 2 | 5.610 | 5.511 | 264.595 | 0.9824 | 47.1649 | 2.79 |
| Off | Slomo 1 | 2 | 5.189 | 5.191 | 5.189 | 1.0004 | 1.0000 | 124.19 |
| Off | Slomo 10 | 3 | 5.219 | 52.348 | 40.190 | 10.0303 | 7.7007 | 130.57 |
| Off | Warp · visible | 3 | 5.222 | 5.218 | 353.231 | 0.9992 | 67.6429 | 20.09 |
| Off | Warp · loading | 3 | 5.193 | 5.095 | 312.649 | 0.9811 | 60.2059 | 2.96 |
| Off | Slomo 1 | 3 | 5.161 | 5.160 | 5.161 | 0.9998 | 1.0000 | 153.69 |
| Off | Slomo 2 | 3 | 5.159 | 10.316 | 10.320 | 1.9996 | 2.0004 | 159.89 |

## Medians / 各列中位数

| FPS cap | Mode | World × | Factory × | Factory range | World TPS |
| --- | --- | ---: | ---: | ---: | ---: |
| Off | Slomo 1 | 0.9998 | 1.0000 | 0.99–1.00 | 153.69 |
| Off | Slomo 2 | 1.9996 | 1.8123 | 1.62–2.00 | 110.81 |
| Off | Slomo 10 | 10.0169 | 6.6498 | 4.51–7.70 | 105.84 |
| Off | Warp · visible | 0.9991 | 42.9046 | 42.89–67.64 | 20.09 |
| Off | Warp · loading | 0.9813 | 49.3540 | 47.16–60.21 | 2.84 |
| 20 | Slomo 1 | 0.9994 | 0.9969 | 0.93–1.00 | 19.87 |
| 20 | Slomo 2 | 2.0016 | 1.2391 | 1.23–1.28 | 19.03 |
| 20 | Slomo 10 | 10.0085 | 1.1799 | 1.13–1.24 | 17.94 |
| 20 | Warp · visible | 1.0027 | 13.3647 | 8.85–38.73 | 19.92 |

## Timed release runs / 发布验收定时任务

Separate listen-host test, no guests. Time added is the extra simulation requested by Warp. Each row is one completed task. The longer last run for each save is a single observation.

独立的无访客监听主机测试。追加时间仅统计 Warp 额外执行的模拟。每行是一次已完成任务，每个存档的末次长任务只测了一轮。

| Save | Scene | Added s | Elapsed s | Extra × | Steps | Batches |
| --- | --- | ---: | ---: | ---: | ---: | ---: |
| T8 | Loading | 600 | 4.509 | +133.07 | 18,182 | 19 |
| T8 | Loading | 600 | 4.273 | +140.42 | 18,182 | 17 |
| T8 | Loading | 600 | 4.340 | +138.25 | 18,182 | 18 |
| T8 | Visible | 300 | 2.355 | +127.39 | 9,091 | 47 |
| T8 | Visible | 300 | 2.343 | +128.04 | 9,091 | 47 |
| T8 | Visible | 300 | 2.196 | +136.61 | 9,091 | 44 |
| T8 | Loading | 3600 | 24.009 | +149.94 | 109,091 | 71 |
| WorldPower | Loading | 120 | 27.093 | +4.43 | 3,637 | 76 |
| WorldPower | Loading | 120 | 26.467 | +4.53 | 3,637 | 75 |
| WorldPower | Loading | 120 | 26.888 | +4.46 | 3,637 | 76 |
| WorldPower | Visible | 24 | 9.764 | +2.46 | 728 | 193 |
| WorldPower | Visible | 24 | 11.929 | +2.01 | 728 | 237 |
| WorldPower | Visible | 24 | 9.054 | +2.65 | 728 | 179 |
| WorldPower | Loading | 300 | 69.992 | +4.29 | 9,091 | 194 |

## Workbench preset / 工作台实测

Three fresh loads of the same single-player T8 seed with Factory Mod Panel 0.3.1. Use the **1 hour** bookmark in loading-screen mode. All three log entries show `reason=complete`, no guests and `visible=0`. In-game screenshots use rounded minutes.

使用 Factory Mod Panel 0.3.1，每轮重新加载同一 T8 存档的副本，点击工作台「1 小时」预设。三轮均为无访客的单人加载界面，均正常完成。下表保留日志中的秒数，界面截图以分钟显示。

| Pass | UI | Target s | Added s | Wall s | Steps | Batches | Result |
| ---: | --- | ---: | ---: | ---: | ---: | ---: | --- |
| 1 | English | 3600 | 3600.000 | 35.911 | 109,091 | 104 | [Complete](screenshots/warp-complete-en.png) |
| 2 | 简体中文 | 3600 | 3600.000 | 43.509 | 109,091 | 123 | [已完成](screenshots/warp-complete-zh-CN.png) |
| 3 | English | 3600 | 3600.000 | 67.053 | 109,091 | 188 | Complete |

Median 43.509 s. At a 1× reference rate, 3,600 − 43.509 = 3,556.491 s, or about 59 min 16 s.

[Warp 0.7.0 release](https://github.com/Sakura1618/FactoryTickWarp/releases/tag/v0.7.0) · [Panel 0.3.1 release](https://github.com/Sakura1618/FactoryModPanel/releases/tag/v0.3.1)
