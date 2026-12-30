# Phase 3.1 基线构建结果

Phase 3.1 基线来自[实验 005](experiments/005_clean_baseline/EXPERIMENT.md)。2026-12-29 在独立副本 `~/near_link_sdk_starflash` 用 `hb build` 完成产品构建和打包，标识 `SF-005-01`。详见第 10 节。

Phase 3.2 [实验 002](experiments/002_baseline_flash/EXPERIMENT.md)烧录成功，[实验 006](experiments/006_baseline_serial/EXPERIMENT.md)两轮启动均失败。[实验 007](experiments/007_baseline_scheduler_fix/EXPERIMENT.md)的 `SF-007-01` 已在[实验 010](experiments/010_scheduler_fix_serial/EXPERIMENT.md)通过两轮启动与连续心跳验证。005 的清单可在 `.local/experiments/005_clean_baseline/artifacts/` 核验。副本当前产物对应 [OLED 实验 020](experiments/020_oled_build/EXPERIMENT.md)，007 的源码、配置及构建输出存于 `.local/experiments/011_ldr_build/previous-007/`。

第 1–9 节记录实验 001 的原生构建（2026-12-28）和复核（2026-12-29）。该对照包含旧 OLED 演示和已有 OpenHarmony 静态库。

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

`CMakeCache.txt`、`cmake_command.txt` 和 `compile_commands.json` 中未检出 `sdkv100/`。本次没有执行 OpenHarmony 产品层 `hb build -f`。产品配置仍有 `sdkv100/open_source` 风格的 `third_party_dir`。预编译库需要单独追溯到生成它们的工程。

## 3. 构建工具版本

- Python 3.10.12
- CMake 3.22.1
- GNU Make 4.3
- 系统 PATH 未找到 Ninja，OpenHarmony 工程自带 Ninja。实验 001 原生构建使用 Unix Makefiles。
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

后续先按[烧录准备稿](experiments/002_baseline_flash/FLASH_PREPARATION.md)核对候选固件、板型、恢复方案、实际端口与覆盖授权。下载和复位启动分别记录。

## 7. LDR ADC 示例集成方案

原始 LDR 示例位于 `references/ws63星闪智能家居套件/04-参考源代码/wifi-iot/library/sensor/ldr/`，固定使用 ADC channel 2，通过自动扫描 callback 求均值。该示例保持不变。正式产品不直接引用其 OpenHarmony `BUILD.gn`，也不复用其 pin、阈值或分压假设。

Phase 3.2 先完成基线烧录与运行验证。后续单外设实验先核对板卡原理图和 ADC 输入范围，在项目源码中建立 sdkv102 ADC 适配层，用 LDR 验证 V154 自动扫描、采样单位及串口输出。FSR 使用独立分压设计、校准记录和时间窗口状态判别。

## 8. 验证边界

本结果证明了 sdkv102 原生基线构建、签名和 FWPkg 打包完成。未验证烧录、串口启动、单板运行、ADC 采样、LDR 读数、FSR 接入和任何 SLE 业务。

实验详情见 [`EXPERIMENT.md`](experiments/001_baseline_build/EXPERIMENT.md)，实验总表见 [`EXPERIMENT_LOG.md`](EXPERIMENT_LOG.md)。

## 9. 接管复核（2026-12-29）

以下核对现存文件。实验 001 的 `EXPERIMENT.md`、终端日志和校验清单原件保存在本地。公开版用 ~ 表示主目录，校验清单以 SDK 根目录为基准。

1. 原清单三项校验均为 OK。公开版从仓库根执行 `(manifest="$PWD/docs/experiments/001_baseline_build/artifacts.sha256" && cd ~/near_link_sdk && sha256sum -c "$manifest")`，字节数与第 5 节一致。[日志第 2237 行](experiments/001_baseline_build/build.public.txt#L2237)和[末行](experiments/001_baseline_build/build.public.txt#L2253)分别记录目标成功、打包成功。退出码 0 来自实验记录。`rg -c -F 'new failed1.' docs/experiments/001_baseline_build/build.public.txt` 得到 18，含义待厂商说明。
2. 在 sdkv102 的 `output/ws63/acore/ws63-liteos-app/` 核对 `CMakeFiles/ws63-liteos-app.dir/link.txt`。其中 `interim_binary/ws63/libs/ohos/ws63-liteos-app/` 下 33 个不同的 .a 文件与 SDK 根 `out/nearlink_dk_3863/nearlink_dk_3863/libs/` 同名文件逐一比对，33 个均字节相同。`hm_build.sh` 第 11–21 行有对应复制流程。链接命令列出库，实际保留的对象以 MAP 为准。
3. `ws63-liteos-app.map` 第 38802–38806 行的 `.zinitcall.app_run0.init` 来自 `lib01_oled_demo.a`，对应 `demo.c` 第 98 行的 `app_run(oled_info_entry)`。第 79798–79806、79838–79847、81140–81141 行可见带地址的 `IoTI2cInit`、`IoTI2cWrite`、`oled_info_entry`、`oled_info_task` 和 `g_oled_info_lines`。SDK 根 `applications/sample/wifi-iot/app/01_oled_demo/oled_info_data.h` 的 768 字节位图在 ELF、签名应用 BIN 和候选 FWPkg 中均逐字节匹配。按可能含个人信息的本地演示处理。上板效果待验证。
4. 产品输出 `build.1797756066.1852913.log` 第 93–99、136–149 行记录 I²C 适配对象使用 `sdk/` 与 `sdkv100/` 头文件，出现 `uapi_i2c_master_*` 隐式声明警告。对应 `hal_iothardware.ninja` 仍含这些路径。用 `ar p` 读取链接库 `libhal_iothardware.a` 的 `libhal_iothardware.hal_iot_i2c.o`，与产品输出同名对象字节相同。当前原生编译命令的检查不足以证明全链路版本一致，实际运行影响待测。
5. `sha256sum` 对照当前 output、构建前归档及产品输出中的同名全量包，三份哈希一致。仅凭哈希或屏幕重现旧画面无法区分烧写批次。后续按[准备稿](experiments/002_baseline_flash/FLASH_PREPARATION.md)保存本次文件路径、工具写入日志和复位后的独立证据。

## 10. 实验 005 产品构建（2026-12-29）

用户确认旧 OLED 演示程序无需保留。独立副本排除了旧 SDK 目录、应用和已有产品输出。[实验 003](experiments/003_clean_baseline/EXPERIMENT.md)发现任务缺返回语句，[实验 004](experiments/004_clean_baseline/EXPERIMENT.md)暴露 SDK 显式库清单和文件系统库构建依赖。按[配置记录](BASELINE_BUILD_PLAN.md)修正后，`hb set -p nearlink_dk_3863` 与 `hb build` 均退出 0。

`libstarflash_baseline.a` 提供唯一的 `app_run` 入口。核对的编译与链接文件中未发现原树、旧 SDK 路径和旧演示标识，签名应用和全量包均含 `SF-005-01`，旧位图未检出。两个输出目录的全量包一致，大小为 1,505,192 字节。原生对照三项产物仍符合 001 清单。

见[实验 005 的警告及证据](experiments/005_clean_baseline/EXPERIMENT.md)、[校验清单](experiments/005_clean_baseline/artifacts.sha256)和[七项镜像及上板判据](experiments/002_baseline_flash/FLASH_PREPARATION.md)。

