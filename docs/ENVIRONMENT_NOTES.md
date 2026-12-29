# 开发环境补充说明

2026-12-29 在 WSL2 确认 Ubuntu 22.04.5、Python 3.10.12、CMake 3.22.1、Make 4.3 和 SDK 内置 RISC-V GCC/G++ 7.3.0。用户报告宿主为 Windows 11，烧录和串口拟在 Windows 核对。当前原生目标及依赖风险见[基线结果](BASELINE_BUILD_RESULT.md)。

本机 `~/.local/bin/hb` 所属 `ohos-build` 包元数据为 `1.0.0`，启动器按当前目录向上定位 OpenHarmony 源码树并加载 `build/hb/main.py`。原树 `~/near_link_sdk` 和工作副本 `~/near_link_sdk_starflash` 均选 `nearlink_dk_3863`（`mini`、`liteos_m`），两处的产品应用和输出路径不同。实验 005 使用副本的 GN 2023 (d823fd85) 和 Ninja 1.12.0。临时编译器路径、应用同步和 `hb build` 步骤见[基线计划](BASELINE_BUILD_PLAN.md)。

## 历史线索

以下信息来自用户之前的 OpenHarmony 开发交流，不保证仍是当前「星闪联座」仓库的实际环境。Codex 应先检查当前工作区，再决定是否适用。

- 用户曾使用 Windows 宿主机上的 VS Code 连接 Ubuntu 虚拟机进行 OpenHarmony 开发。
- 用户曾提到一个工作目录：`~/OH-Unionpi`。
- 用户过去运行过 `hb build -f`，构建目标曾涉及 `hispark_pegasus / wifiiot_hispark_pegasus`。
- 过去曾出现 `ccache: error: Could not find compiler "riscv32-unknown-elf-gcc" in PATH` 的报错。

注意：这些信息可能属于之前的课程实验工程，不代表星闪联座必须沿用相同 product、board、kernel、toolchain 或 SDK。不得因为该历史记录就直接修改 PATH、安装编译器、改产品配置或假定当前目标仍为 `hispark_pegasus`。

建议 Codex 在 Phase 0 中确认：

1. 当前 Codex 运行在 Windows、WSL 还是 Ubuntu 虚拟机内；
2. 当前仓库的真实路径；
3. 当前 OpenHarmony 分支、产品配置和目标开发板；
4. 当前 hb、clang/gcc、ccache 与交叉工具链是否匹配；
5. 过去的 `riscv32-unknown-elf-gcc` 报错是否与当前 WS63 工程相关。
