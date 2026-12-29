# 实验 003 · 最小应用首次编译

2026-12-29 18:46:35–18:46:41（UTC+8）。目标是从隔离的产品树编译最小应用，确认产品层不再选入旧 OLED 演示。

## 环境和命令

- 项目 `main`，HEAD `f73f38387c203f314d855f098b86b65690bc60f2`。构建时 22 个文档有未暂存修改，`starflash_baseline` 下的两个文件尚未跟踪，暂存区为空。源码以本次快照和校验值为准。
- 硬件为 1 块 WS63 主控，修订与 Flash 待核实。仅在 WSL2 Ubuntu 22.04.5 构建，未执行烧录、串口启动或外设测试。
- 工作副本 `~/near_link_sdk_starflash`，OpenHarmony 5.1.0.108（API 18），`nearlink_dk_3863`、`mini`、`liteos_m`，sdkv102 `1.10.102`，LiteOS 208.5.0，目标 `ws63-liteos-app`。应用标识 `SF-003-01`。
- Python 3.10.12、ohos-build 1.0.0、GN 2023 (d823fd85)、Ninja 1.12.0、CMake 3.22.1、Make 4.3、RISC-V GCC 7.3.0（ver105.010）。进程环境与配置位置见[构建步骤](../../BASELINE_BUILD_PLAN.md)。

在副本根依次执行 `hb set -p nearlink_dk_3863`（退出码 0）和 `hb build`（退出码 255）。核对 `out/ohos_config.json` 中产品、内核和输出路径，按日志追踪应用编译和归档。

## 结果与修正

1. 按[构建步骤第 6 节](../../BASELINE_BUILD_PLAN.md)复制原树，排除既有输出、OHOS 中间库、旧 SDK 和旧应用。检查 356 个软链接均解析到副本内。`copy.txt` 和 `prepare.py` 记录复制及初始配置。已调整应用选择、板级与 HAL 路径、I²C 主机宏以及 SDK 日志重定向，此时尚未改 SDK 的库清单和 GN 前置依赖。
2. `build.log` 第 96、131–138 行记录第 32/542 步编译 `baseline.c`。`baseline_task` 返回类型为 `int`，第 21 行缺返回语句，触发 `-Werror=return-type`。还观察到 ccache 禁用、预加载默认 CPU 和 GN 未使用 `precise_branch` 的提示。
3. 构建在应用编译阶段失败，未生成项目静态库、应用 ELF、MAP 或 FWPkg。归档副本 `out/`，保留 `-Wall -Wextra -Werror`，补上 `return 0;` 后用[实验 004](../004_clean_baseline/EXPERIMENT.md)重建。

## 本地证据

以下路径相对项目的 `.local/experiments/003_clean_baseline/`。原始终端输出为 `build.log`，`set.log` 为空。`run.py`、`exit-codes.txt`、Git 状态、配置及 `local-manifest.txt` 留在本地。公开摘要省略绝对路径、个人信息和原始日志，行号与哈希对应本地原件。

| 文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| `baseline.c` | 1039 | `b05ce8ea0e959bb84c467979e7c844efd4f8855d4d5d9a53aced0d0ed8d5b666` |
| `BUILD.gn` | 295 | `e6bb5667b914b9cc3a7d6e4f4ab00c655e12a717cd08d83cc68c740bf7b968f7` |
| `build.log` | 29348 | `35e6a661fe7a8ddfd18e80669e3761a676c19bec5e75a6fc9e51454caf575b26` |
| `product-build.log` | 98636 | `eeb2da82790695fe93ea57bb9148ef48b4500c2cddbb2a6efcf7bfbaeb0fb8e4` |
| `product-error.log` | 5007 | `00fb8dcac9fd53625558521c5360ec888b68f398cb1b4b2c53a3621d5b4c4cac` |
