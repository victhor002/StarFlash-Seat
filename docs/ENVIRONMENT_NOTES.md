# 开发环境补充说明（历史信息，使用前核对）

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
