# 实验记录总表

本文件只登记已经执行并保存证据的正式实验。未执行的烧录、串口启动和硬件功能验证不计入构建成功结论。

编号 002 预留给[基线烧录](experiments/002_baseline_flash/FLASH_PREPARATION.md)。当前候选固件来自实验 005，标识 `SF-005-01`。

| 编号 | 日期 | 实验 | 实际结果 | 证据目录 | 限制 |
| --- | --- | --- | --- | --- | --- |
| 001 | 2026-12-28 | WS63V102 `ws63-liteos-app` 原生基线构建 | 构建命令退出码 0，ELF、MAP 和 FWPkg 均生成 | `docs/experiments/001_baseline_build/` | 未烧录，未采集串口启动日志，未进行硬件运行验证 |
| 003 | 2026-12-29 | 隔离副本首次 `hb build` | 退出 255，任务函数缺返回语句，应用编译失败 | [实验 003](experiments/003_clean_baseline/EXPERIMENT.md) | 未生成应用库或固件包 |
| 004 | 2026-12-29 | 修正返回值并检查 SDK 链接 | 退出 255，应用已归档，缺 `libfsmanager_static.a`，链接清单还引用旧 OLED 库 | [实验 004](experiments/004_clean_baseline/EXPERIMENT.md) | 未生成应用 ELF、MAP 或固件包 |
| 005 | 2026-12-29 | 最小应用产品构建及静态核验 | 退出 0，547/547，入口指向项目应用，两处 FWPkg 一致 | [实验 005](experiments/005_clean_baseline/EXPERIMENT.md) · [校验清单](experiments/005_clean_baseline/artifacts.sha256) | 保留 SDK 警告，未烧录，串口和硬件待验证 |

