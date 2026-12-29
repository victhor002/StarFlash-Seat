# 实验 001：WS63V102 单板基线构建

## 1. 实验概况

- 日期：2026-12-28
- 工作目录：`~/near_link_sdk/device/soc/hisilicon/ws63v100/sdkv102`
- 项目分支：`main`
- 实验目标：验证 sdkv102 原生 `ws63-liteos-app` 从配置、编译、签名到 FWPkg 打包的可复现链路。
- 实验边界：不接入星闪联座业务，不接 FSR，不执行烧录，不执行串口启动验证。

实验开始前项目工作区已有用户未提交修改。本实验未覆盖这些修改，也没有修改 SDK 源码、系统 PATH 或原始 LDR 示例。

## 2. 硬件与产品配置

- 独立 WS63 主控板：1 块。
- 第二块兼容 WS63 开发板：当前没有。
- 产品目标：sdkv102 原生 `ws63-liteos-app`。
- SDK 根目录：`~/near_link_sdk`。
- SDK 树：`device/soc/hisilicon/ws63v100/sdkv102`。
- SoC 工程目录名：`ws63v100`，该目录名不作为 SDK 版本判断依据。
- SDK 版本宏：`SDK_VERSION="1.10.102"`。
- LiteOS：构建日志和输出配置使用 LiteOS 208.5.0。
- OpenHarmony 产品配置：`~/near_link_sdk/vendor/hihope/nearlink_dk_3863/config.json`，本次没有执行产品层 `hb build -f`。

产品配置的 `third_party_dir` 仍写有 `sdkv100/open_source` 风格路径。原生 sdkv102 构建的 CMake 缓存、编译命令和工具链路径全部来自 sdkv102，因此该产品层字段没有参与本次基线产物生成。产品层集成前仍需单独收敛并验证。

## 3. 实际构建命令

构建前将原有 2026-12-20 生成输出整体归档为：

`~/near_link_sdk/device/soc/hisilicon/ws63v100/sdkv102/output.phase3_1_prebuild_20261228`

实际构建命令：

```sh
cd ~/near_link_sdk/device/soc/hisilicon/ws63v100/sdkv102
python3 build.py -c ws63-liteos-app
```

完整输出保存在本地，公开副本见 [build.public.txt](build.public.txt)。命令退出码为 `0`。

## 4. 工具链与配置证据

| 工具或配置 | 实际版本或路径 |
| --- | --- |
| Python | 3.10.12 |
| CMake | 3.22.1 |
| Make | GNU Make 4.3 |
| Ninja | 当前环境未安装，构建使用 CMake 生成的 Makefile |
| RISC-V GCC | `riscv32-linux-musl-gcc` 7.3.0，build ver105.010，2024-06-18 |
| RISC-V G++ | `riscv32-linux-musl-g++` 7.3.0，build ver105.010，2024-06-18 |
| target 配置 | `build/config/target_config/ws63/ws63.json` |
| IDE/上传配置 | `build/config/target_config/ws63/deveco_config.json` |
| target 配置脚本 | `build/config/target_config/ws63/target_config.py` |
| 生成 CMake 缓存 | `output/ws63/acore/ws63-liteos-app/CMakeCache.txt` |
| 生成 CMake 命令 | `output/ws63/acore/ws63-liteos-app/cmake_command.txt` |

CMake 缓存记录了 `SDK_VERSION="1.10.102"`、`TARGET_COMMAND=ws63-liteos-app`、sdkv102 内置 RISC-V 编译器和 sdkv102 头文件、源文件及库路径。构建日志没有出现 sdkv100 依赖路径。

## 5. 构建产物

| 产物 | 路径（~ 为用户主目录） | 大小 | SHA-256 |
| --- | --- | ---: | --- |
| ELF | `~/near_link_sdk/device/soc/hisilicon/ws63v100/sdkv102/output/ws63/acore/ws63-liteos-app/ws63-liteos-app.elf` | 17,361,856 bytes | `1676524041c74321a8232c7d7fafbe1493d22e4198b72af633a9f7b20584d8a9` |
| MAP | `~/near_link_sdk/device/soc/hisilicon/ws63v100/sdkv102/output/ws63/acore/ws63-liteos-app/ws63-liteos-app.map` | 7,965,885 bytes | `bbdecffb4451f98278e27816dca924004aca037c8f63f4b9b172b7e4469a0cc4` |
| FWPkg | `~/near_link_sdk/device/soc/hisilicon/ws63v100/sdkv102/output/ws63/fwpkg/ws63-liteos-app/ws63-liteos-app_all.fwpkg` | 1,508,264 bytes | `da0d5ea4d5d9b9caa6e8bb7779d2d9f072fa38c3062f3a45b248421e3fa5c714` |
| 应用签名 BIN | `~/near_link_sdk/device/soc/hisilicon/ws63v100/sdkv102/output/ws63/acore/ws63-liteos-app/ws63-liteos-app-sign.bin` | 1,349,504 bytes | 未单独记录 |

构建同时生成 `ws63-liteos-app_load_only.fwpkg`、应用 BIN、HEX 和符号分析文件。固件产物留在 SDK 输出目录，没有复制进 Git 仓库。

## 6. 构建结果与告警

结果为构建成功。日志末尾包含 `Build target:ws63_liteos_app success`、`packet success!`，并以退出码 `0` 结束。

实际观察到的告警或提示如下。

- Python `distutils` 弃用提示。
- Kconfig 对 `LFS_PARTITION_ID` 默认值和几个 choice 默认值的提示。
- `open_source/libcoap/libcoap/src/coap_net.c` 的 `-Wjump-misses-init` 编译警告。
- `copy_files_to_interim` 对可选 `ws63-ssb`、`ws63-liteos-hilink` 等文件的缺失提示。
- NV 处理阶段在第一次子目标构建中出现若干文件未找到提示，最终应用目标重新生成了 NV 文件并完成打包。
- 签名工具输出多次字面量 `new failed1.`，随后仍生成了参数、签名文件并完成应用 FWPkg 打包。本实验保留原始输出，不把该字符串自行改写成错误或成功证据。

## 7. 烧录与串口状态

- 烧录：未执行，等待用户确认。
- 烧录工具：本地参考资料包含 `references/ws63星闪智能家居套件/06-工具包/BurnTool_5.0.39/BurnTool/BurnTool.exe`。工具目录版本标识为 `BurnTool_5.0.39`，本环境为 Linux/WSL，未启动 Windows GUI 工具。
- WS63 烧录配置：`ws63.json` 和 `deveco_config.json` 指向 `ws63-liteos-app_all.fwpkg`，默认串口烧录速率为 921600。
- 串口调试配置：`ws63.json` 的控制台速率为 115200，校验为 `N`，`stop_bit` 为 `0`。数据位和实际复位行为仍以板卡和工具界面为准。
- 当前 WSL 环境检查未发现 `/dev/ttyUSB*` 或 `/dev/ttyACM*` 设备。
- 串口启动日志：未采集。

因此，本实验只证明固件构建和打包完成，不证明固件已经烧录，也不证明单板已经运行。

## 8. LDR ADC 示例与正式产品的集成方案

原始示例位置为：

`references/ws63星闪智能家居套件/04-参考源代码/wifi-iot/library/sensor/ldr/`

示例使用 `uapi_adc_init`、`uapi_adc_power_en`、自动扫描 callback 和均值计算，固定使用 ADC channel 2，并在 `ldr.h` 中保留了示例板级宏。该示例的 `BUILD.gn` 路径面向 OpenHarmony 产品层，不能直接作为星闪联座正式源码，也不能把 LDR 的 channel、pin、阈值和分压关系直接迁移到 FSR。原始示例保持不变。

下一步单外设实验采用以下集成边界。

1. 在本仓库建立项目拥有的 ADC 适配层，调用 sdkv102 已核对的 ADC API。
2. 先通过板卡原理图和 WS63 ADC 文档确认引脚、电压范围和分压电阻，再决定通道和采样参数。
3. 先用 LDR 做 ADC 采集链路和串口观测验证，记录空载和遮光等原始值。
4. FSR 使用独立的分压设计、校准数据和时间窗口判别，不复用 LDR 阈值，也不把一次采样直接映射为座位状态。
5. 业务源码接入正式 target 前，先在 sdkv102 原生应用路径验证组件编译，再决定是否挂接 `nearlink_dk_3863` 产品层。

本实验没有执行以上集成步骤。

## 9. 证据文件

- `docs/experiments/001_baseline_build/EXPERIMENT.md`
- `docs/experiments/001_baseline_build/build.public.txt`
- `docs/EXPERIMENT_LOG.md`
- `docs/BASELINE_BUILD_RESULT.md`


本地原件位于 `.local/experiments/001_baseline_build/`，含原始实验记录、校验清单和日志。公开日志将主目录替换为 `~`，去除行末空白，保留行号。公开校验清单的路径相对 `~/near_link_sdk`。

| 日志 | 字节数 | SHA-256 |
| --- | ---: | --- |
| 本地 build.log | 158774 | 372cb0a408cc0ec8de3c3023951fbba495057be07bbc15432eb28ed5a527d568 |
| 公开 build.public.txt | 157093 | eb8810e4a112b7ab1fa4f0b3ff481741b3657c150081328473ae5885aa523686 |
