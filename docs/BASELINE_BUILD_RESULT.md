# Phase 3.1 基线构建结果

更新时间：2026-12-28

## 1. 实际构建命令

本次先将 SDK 原有生成目录归档到 `~/near_link_sdk/device/soc/hisilicon/ws63v100/sdkv102/output.phase3_1_prebuild_20261228`，再在 sdkv102 根目录执行：

```sh
cd ~/near_link_sdk/device/soc/hisilicon/ws63v100/sdkv102
python3 build.py -c ws63-liteos-app
```

脱敏输出见 [build.public.txt](experiments/001_baseline_build/build.public.txt)。命令退出码为 `0`。

## 2. SDK 与产品配置

| 项目 | 实际值 |
| --- | --- |
| SDK 根目录 | `~/near_link_sdk` |
| SDK 树 | `device/soc/hisilicon/ws63v100/sdkv102` |
| SDK 版本宏 | `SDK_VERSION="1.10.102"` |
| target | `ws63-liteos-app` |
| target 配置 | `build/config/target_config/ws63/ws63.json` |
| 上传配置 | `build/config/target_config/ws63/deveco_config.json` |
| 产品配置 | `~/near_link_sdk/vendor/hihope/nearlink_dk_3863/config.json` |
| 系统 | LiteOS 208.5.0 |

`CMakeCache.txt`、`cmake_command.txt` 和 `compile_commands.json` 均显示 sdkv102 的头文件、源文件、静态库和内置 RISC-V 工具链路径。本次没有执行 OpenHarmony 产品层 `hb build -f`。产品配置仍有 `sdkv100/open_source` 风格的 `third_party_dir`，后续产品层集成必须继续核对。

## 3. 构建工具版本

- Python 3.10.12
- CMake 3.22.1
- GNU Make 4.3
- Ninja 未安装
- `riscv32-linux-musl-gcc` 7.3.0，build ver105.010，2024-06-18
- `riscv32-linux-musl-g++` 7.3.0，build ver105.010，2024-06-18

## 4. 构建结果

构建成功。日志包含 `Build target:ws63_liteos_app success` 和 `packet success!`。SDK 生成了应用 ELF、MAP、签名 BIN、HEX 以及 FWPkg。

构建告警包括 Python `distutils` 弃用提示、Kconfig 默认值提示、`coap_net.c` 的 `-Wjump-misses-init` 警告，以及可选组件文件缺失提示。签名工具的 `new failed1.` 输出被原样保留，不能仅凭该字符串判定构建失败。

## 5. 固件产物

| 文件 | 路径 | 大小 | SHA-256 |
| --- | --- | ---: | --- |
| ELF | `~/near_link_sdk/device/soc/hisilicon/ws63v100/sdkv102/output/ws63/acore/ws63-liteos-app/ws63-liteos-app.elf` | 17,361,856 bytes | `1676524041c74321a8232c7d7fafbe1493d22e4198b72af633a9f7b20584d8a9` |
| MAP | `~/near_link_sdk/device/soc/hisilicon/ws63v100/sdkv102/output/ws63/acore/ws63-liteos-app/ws63-liteos-app.map` | 7,965,885 bytes | `bbdecffb4451f98278e27816dca924004aca037c8f63f4b9b172b7e4469a0cc4` |
| FWPkg | `~/near_link_sdk/device/soc/hisilicon/ws63v100/sdkv102/output/ws63/fwpkg/ws63-liteos-app/ws63-liteos-app_all.fwpkg` | 1,508,264 bytes | `da0d5ea4d5d9b9caa6e8bb7779d2d9f072fa38c3062f3a45b248421e3fa5c714` |

哈希清单见 [`artifacts.sha256`](experiments/001_baseline_build/artifacts.sha256)。固件没有复制到项目仓库，也没有提交 Git。

## 6. 烧录与串口调试

烧录尚未执行，等待用户确认。可用烧录工具位于 `references/ws63星闪智能家居套件/06-工具包/BurnTool_5.0.39/BurnTool/BurnTool.exe`，本地工具目录标识为 BurnTool 5.0.39。当前 Linux/WSL 环境未启动 Windows GUI 工具。

`ws63.json` 和 `deveco_config.json` 指定 FWPkg 为 `ws63-liteos-app_all.fwpkg`，串口烧录默认速率为 921600。控制台配置为 115200、校验 `N`、`stop_bit` `0`。本次检查未发现 `/dev/ttyUSB*` 或 `/dev/ttyACM*`，因此没有串口启动日志。

用户确认烧录后，建议在有 BurnTool 和 Windows USB 驱动的主机上选择 WS63 配置，加载上述 FWPkg，记录工具日志和实际 COM 端口，再使用 115200 控制台观察复位、启动标识和异常重启。烧录步骤本次只记录为后续操作，未执行。

## 7. LDR ADC 示例集成方案

原始 LDR 示例位于 `references/ws63星闪智能家居套件/04-参考源代码/wifi-iot/library/sensor/ldr/`，固定使用 ADC channel 2，通过自动扫描 callback 求均值。该示例保持不变。正式产品不直接引用其 OpenHarmony `BUILD.gn`，也不复用其 pin、阈值或分压假设。

Phase 3.2 的单外设实验应先在项目源码中建立 sdkv102 ADC 适配层，先核对板卡原理图和 ADC 输入范围，再用 LDR 记录真实采样变化和串口输出。FSR 后续使用独立分压设计、校准记录和时间窗口状态判别。业务源码接入正式 target 前，先按 sdkv102 原生应用路径验证编译，再决定是否挂接 `nearlink_dk_3863` 产品层。

## 8. 验证边界

本结果证明了 sdkv102 原生基线构建、签名和 FWPkg 打包完成。未验证烧录、串口启动、单板运行、ADC 采样、LDR 读数、FSR 接入和任何 SLE 业务。

实验详情见 [`EXPERIMENT.md`](experiments/001_baseline_build/EXPERIMENT.md)，实验总表见 [`EXPERIMENT_LOG.md`](EXPERIMENT_LOG.md)。

