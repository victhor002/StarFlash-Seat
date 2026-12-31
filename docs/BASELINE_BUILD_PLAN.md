# 星闪联座基线构建计划

2026-12-31 更新。Phase 3.1 已完成[原生构建复核](BASELINE_BUILD_RESULT.md)和[最小应用产品构建](experiments/005_clean_baseline/EXPERIMENT.md)。第 6 节记录实验 005 副本的配置。Phase 3.2 的[实验 007](experiments/007_baseline_scheduler_fix/EXPERIMENT.md)沿用该配置，实板通过了启动验证。副本现已切换至 `SF-D4-OLED-01 FSR`，见第 6.12 节。复现 005 时使用 005 存档中的 `baseline.c` 并先核对哈希。

## 1. 基线目标

实验 001 验证了 `sdkv102 → ws63-liteos-app → ELF/MAP/BIN/FWPkg`。实验 005 从项目 C 文件和产品库开始构建，最小应用通过 `app_run` 注册任务，计划打印 `SF-005-01` 启动标识和约 5 秒一次的递增心跳。座位业务与外设实验在上板验证后开展。

## 2. 已确认的构建元数据

| 项目 | 结论 | 证据位置 |
| --- | --- | --- |
| 原 OpenHarmony 根目录 | `~/near_link_sdk` | 用户环境和本地目录 |
| 产品工作副本 | `~/near_link_sdk_starflash` | 实验 005 的 `out/ohos_config.json`、`args.gn` 和编译命令 |
| SoC 工程目录 | device/soc/hisilicon/ws63v100 | 本地 SDK 目录 |
| 正式 SDK 树 | device/soc/hisilicon/ws63v100/sdkv102 | Phase 1 审计 |
| SDK target | ws63-liteos-app | sdkv102/build/config/target_config/ws63/ws63.json、deveco_config.json |
| target ELF | output/ws63/acore/ws63-liteos-app/ws63-liteos-app.elf | ws63.json |
| target MAP | output/ws63/acore/ws63-liteos-app/ws63-liteos-app.map | ws63.json |
| target FWPkg | output/ws63/fwpkg/ws63-liteos-app/ws63-liteos-app_all.fwpkg | ws63.json |
| 烧录协议 | serial 或 SWD | ws63.json |
| 烧录默认速率 | 921600 | ws63.json 和 deveco_config.json |
| 控制台速率 | 115200 | ws63.json，套件样例 README |
| 当前已选产品 | `nearlink_dk_3863`，`mini`，`liteos_m` | `out/ohos_config.json` 与 `vendor/hihope/nearlink_dk_3863/config.json` |

原树的 `third_party_dir` 指向 sdkv100。实验 005 副本已切换到 sdkv102，须结合 GN 依赖、编译日志、链接命令和 MAP 核实实际输入。

## 3. 构建入口与应用选择

### 3.1 课程应用使用 `hb build`

先按第 6 节准备副本和应用。实验 003–005 均在独立进程中使用以下工作目录、环境和命令，分别记录退出码和完整输出。产品已选且 `out/ohos_config.json` 路径正确时，日常入口为 `hb build`。首次构建、切换产品或归档整个 `out/` 后先执行 `hb set`。

```sh
cd ~/near_link_sdk_starflash
compiler="$PWD/device/soc/hisilicon/ws63v100/sdkv102/tools/bin/compiler/riscv/cc_riscv32_musl_105/cc_riscv32_musl/bin"
export PATH="$compiler:$HOME/.local/bin:/usr/local/bin:/usr/bin:/bin"
export PYTHONDONTWRITEBYTECODE=1
hb set -p nearlink_dk_3863
hb build
```

`PATH` 仅用于构建进程。产品层使用 `cc_riscv32_musl/bin`，SDK 应用编译命令使用同一工具包的 `cc_riscv32_musl_fp/bin`，两者报告 GCC 7.3.0、ver105.010。

板级 `device/board/hihope/nearlink_dk_3863/README_zh.md` 示例使用 `hb build -f`。本机 `build/hb/resolver/build_args_resolver.py` 的 `resolve_build_target` 在源码根默认选择 `images`，`resolve_full_compilation` 追加 `make_all`、`make_test` 并关闭 ThinLTO。旧产品 `build.log` 第 22 行也列出这三个目标。切换应用要独立管理产物，不能靠 `-f` 排除残留库。

### 3.2 本机产品如何调用 sdkv102

以下对照原树和实验 005 工作副本。

1. 产品 `config.json` 选入 `wifi_iot_sample_app`，`applications/sample/wifi-iot/app/bundle.json` 指向 `:app`。同目录 `BUILD.gn` 在原树选 `01_oled_demo`，副本选 `starflash_baseline`。实验 005 的 `toolchain.ninja` 第 36–37 行将 `app.stamp` 关联到 `libstarflash_baseline.a`。
2. 板级 `liteos_m/config.gni` 将 `enable_soc_his_sdkv100` 设为 `true`。`device/soc/hisilicon/ws63v100/BUILD.gn` 对应分支实际选 `sdkv102:run_sdk_build`。旧产品 `toolchain.ninja` 第 244、629–636 行显示该步骤依赖含应用的 `ohos.stamp`，`build.log` 第 200 行可见对应动作。
3. `sdkv102/BUILD.gn` 调用 `hm_build.sh`。脚本重建两套 OHOS 中间库目录，复制产品 `out/nearlink_dk_3863/nearlink_dk_3863/libs/` 下的全部 `.a`。普通应用分支调用 `python3 build.py -c ws63-liteos-app -nhso`，再把包复制到产品输出。`-nhso` 表示跳过 HSO 数据库更新。

### 3.3 实验 001 的原生入口

实验 001 在 `device/soc/hisilicon/ws63v100/sdkv102` 执行 `python3 build.py -c ws63-liteos-app`。`-c` 清理后构建 SDK 目标，产品应用库沿用 `interim_binary/ws63/libs/ohos/ws63-liteos-app/` 的已有输入。更改产品应用时，单跑此命令会漏掉上游编译。使用 `hb build` 时由产品脚本调用底层构建即可。

对照[实验 001 复核](BASELINE_BUILD_RESULT.md)，33 个链接输入库与旧产品输出匹配，旧演示出现在启动注册段。实验 005 单独构建产品库并以 `SF-005-01` 识别。

## 4. 产物核验

构建完成后只接受同时满足以下条件的结果：

1. 输出目录为 sdkv102 output/ws63，或产品层输出明确由 sdkv102 目标生成。
2. 存在 ws63-liteos-app.elf、ws63-liteos-app.map 和 ws63-liteos-app_all.fwpkg。
3. 从 build.log 和配置复核 target、SDK 版本。再核对 link.txt、MAP、预编译库与其来源工程的头文件路径，单列未消除的 sdk/ 或 sdkv100/ 依赖。
4. 对 ELF、MAP 和固件包计算 SHA-256，记录文件大小、构建时间、Git 工作区状态和构建命令。比对产品输出和 SDK 输出中的 FWPkg。
5. 把产物路径和校验值写入 docs/experiments/ 下对应实验目录和实验总表，固件包留在本地。

在执行构建的副本内进入 `device/soc/hisilicon/ws63v100/sdkv102` 后核验：

    sha256sum output/ws63/acore/ws63-liteos-app/ws63-liteos-app.elf
    sha256sum output/ws63/acore/ws63-liteos-app/ws63-liteos-app.map
    test -f output/ws63/fwpkg/ws63-liteos-app/ws63-liteos-app_all.fwpkg
    sha256sum output/ws63/fwpkg/ws63-liteos-app/ws63-liteos-app_all.fwpkg

## 5. 烧录工具和串口

### 5.1 烧录

参考资料中包含 BurnTool_5.0.39 和 WS63 配置文件。sdkv102 target 配置同时声明 serial 和 SWD 协议，默认串口烧录速率 921600。

执行条件如下：

- 确认开发板型号与 ws63 配置一致。
- 确认 BurnTool 的版本、固件包格式和 Windows USB 驱动。
- WSL2 是否能直接访问 USB 串口和烧录设备需要单独确认。没有确认前，烧录在有厂商工具的 Windows 主机上进行。
- 烧录前记录实际待写包、同板恢复材料和 SHA-256，核实参数与 NV 保留范围。烧录后保存工具日志和本地匿名板卡标识。
- 本阶段不烧录。

### 5.2 串口调试

ws63.json 的 console 配置为 115200，停止位字段为 0，校验字段为 N。套件样例 README 也要求使用 115200。实际串口设备名、数据位和复位行为以板卡手册和工具界面为准。

建议先用只读串口工具观察：

    ls /dev/ttyUSB* /dev/ttyACM* 2>/dev/null

重点核对项目启动标识、连续心跳及异常重启。串口监视与烧录工具分时使用同一端口。

## 6. 实验 005 的副本配置与复现

### 6.1 隔离输入

仅在首次建立空副本时使用以下复制参数。实验 003 创建的副本共 380,277 项，356 个软链接解析到副本内。保留工具链和厂商预编译库。实验 004 前归档 003 的 `out/`，005 前归档 004 的 `out/`、sdkv102 `output/` 和 `interim_binary/ws63/libs/ohos/`，分别存入对应的本地实验目录。

```sh
rsync -a --safe-links --ignore-existing --exclude=/out/ \
  --exclude=/device/soc/hisilicon/ws63v100/sdk/ \
  --exclude=/device/soc/hisilicon/ws63v100/sdkv100/ \
  --exclude=/device/soc/hisilicon/ws63v100/sdkv102/output/ \
  --exclude=/device/soc/hisilicon/ws63v100/sdkv102/output.phase3_1_prebuild_20261228/ \
  --exclude=/device/soc/hisilicon/ws63v100/sdkv102/interim_binary/ws63/libs/ohos/ \
  --exclude=/applications/sample/wifi-iot/app/01_oled_demo/ \
  --exclude=__pycache__/ --exclude=.git/ --stats ~/near_link_sdk/ ~/near_link_sdk_starflash/
```

### 6.2 应用与 14 个配置文件

把仓库的 [starflash_baseline](../src/platform/ws63v102/starflash_baseline/baseline.c) 和同目录 `BUILD.gn` 一起复制到副本 `applications/sample/wifi-iot/app/starflash_baseline/`。两处为独立文件。后续先比对两处差异，在仓库维护源码，同步后核对哈希，避免编译到上一版。

下表以副本根为基准，`SoC` 代表 `device/soc/hisilicon/ws63v100`，`SDK` 代表该目录下的 `sdkv102`。第 1–5 行共 11 个文件，从实验 003 起生效。最后两行共 3 个文件，从实验 005 起生效。原树到副本的完整差异保存在本地 `.local/experiments/005_clean_baseline/sdk-config.diff`。

| 位置 | 副本中实际采用的配置 |
| --- | --- |
| `applications/sample/wifi-iot/app/BUILD.gn` | `features` 从 `01_oled_demo` 切换为 `starflash_baseline`。 |
| `device/board/hihope/nearlink_dk_3863/liteos_m/config.gni` | 设 `sdk = "sdkv102"`，显式 `ws63v100/sdk/` 路径也切至 `ws63v100/sdkv102/`，保留 `enable_soc_his_sdkv100 = true`。 |
| `vendor/hihope/nearlink_dk_3863/` 下的 `config.json` 和 `hals/utils/sys_param/BUILD.gn` | `third_party_dir` 指向 sdkv102 的 `open_source`，驱动头文件切至 sdkv102。 |
| `SoC/adapter/hals/` 下 `communication/ble_lite`、`communication/sle_lite`、`communication/wifi_lite/wifiservice`、`iot_hardware/wifiiot_lite`、`update`、`utils/file` 的 `BUILD.gn` | 将显式 `ws63v100/sdk/`、`ws63v100/sdkv100/` 统一到 `ws63v100/sdkv102/`。在 `wifiiot_lite` 的 `defines` 加 `CONFIG_I2C_SUPPORT_MASTER=1`，与 `ws63_liteos_app.config` 和生成的 `mconfig.h` 对齐。 |
| `SDK/hm_build.sh` | 普通应用命令末尾增加 `> "$product_out_dir/sdk-build.log" 2>&1`，保留子构建输出。 |
| `SDK/build/config/target_config/ws63/config.py` 和 `SDK/libs_url/ws63/cmake/ohos.cmake` | 在 `ws63-liteos-app` 两份库清单中均将 `01_oled_demo`、`oled_ssd1306` 两项换成 `starflash_baseline`。 |
| `SDK/BUILD.gn` | 给 `run_sdk_build` 的 `deps` 增加 `//base/startup/init/interfaces/innerkits/fs_manager:libfsmanager_static`，在复制产品库前先生成所需归档。 |

### 6.3 构建与取证

按第 3.1 节执行，保存终端输出、退出码、`args.gn`、产品详细日志、`sdk-build.log` 和产物。按第 4 节验证链接输入、MAP 的 `.zinitcall.app_run*.init`、入口地址、应用标识、旧演示库及位图。每次正式构建分配新实验编号并更新[实验总表](EXPERIMENT_LOG.md)。实验 005 的[核验记录](experiments/005_clean_baseline/EXPERIMENT.md)给出原件路径与哈希。

### 6.4 实验 011 的应用切换与 007 备份

[实验 011](experiments/011_ldr_build/EXPERIMENT.md) 在原副本中另建 `applications/sample/wifi-iot/app/starflash_ldr/`，与[项目源码](../src/platform/ws63v102/starflash_ldr/ldr.c)和同目录 `BUILD.gn` 比对。第 6.2 节的产品 `features`、`config.py` 和 `ohos.cmake` 三处各把 `starflash_baseline` 改成 `starflash_ldr`。产品库先于 SDK 生成 `mconfig.h`，故仅在 LDR 目标定义 `CONFIG_ADC_SUPPORT_AUTO_SCAN=1`，构建后核对 SDK 的同名宏及 `CONFIG_ADC_USING_V154`。

本地 `.local/experiments/011_ldr_build/previous-007/` 按副本相对路径保存 007 的 14 份配置、基线两份源文件、`out/`、`SDK/output/` 和 `SDK/interim_binary/ws63/libs/ohos/`。`config/` 与 `sdk-config.diff` 记录 011 的配置与差异。复建基线时先核对[007 清单](experiments/007_baseline_scheduler_fix/artifacts.sha256)和旧配置，归档当前输出与中间库，对照三处差异切回基线，再按第 3.1、6.3 节执行。每次切换后，同名产品包路径指向新构建，恢复包按实验归档与哈希识别。

### 6.5 实验 014 的应用切换与 011 备份

[实验 014](experiments/014_button_build/EXPERIMENT.md) 先按 011 清单核验，再将 14 份配置、007 和 011 的源码及 GN、产品 `out/`、SDK `output/` 与 `interim_binary/ws63/libs/ohos/` 归档到本地 `.local/experiments/014_button_build/previous-011/`。007 备份位置见第 6.4 节。

将[按键应用](../src/platform/ws63v102/starflash_button/button.c)与同目录 BUILD.gn 同步到副本 `applications/sample/wifi-iot/app/starflash_button/`。第 6.4 节三处选择均由 `starflash_ldr` 改为 `starflash_button`。新目标引入 GPIO、PINCTRL porting 和 GPIO V150 HAL 头文件目录。按第 3.1、6.3 节构建并核对唯一入口、GPIO 驱动和两项包。当时副本同名包指向 014，回退时使用对应实验的归档和哈希。

### 6.6 实验 020 的应用切换与 014 备份

[实验 020](experiments/020_oled_build/EXPERIMENT.md) 先核对三版源码、应用选择和产物清单。将 14 份配置、三版源码和 GN、产品 `out/`、SDK `output/` 和 `interim_binary/ws63/libs/ohos/` 归档至 `.local/experiments/020_oled_build/previous-014/`。007、011 的备份位置见上两节。

将[独立显示应用](../src/platform/ws63v102/starflash_oled/oled.c)与同目录 BUILD.gn 同步到副本 `applications/sample/wifi-iot/app/starflash_oled/`。产品 features、config.py、ohos.cmake 各将 `starflash_button` 换成 `starflash_oled`。仅新目标定义 `CONFIG_I2C_SUPPORT_MASTER=1`，按第 3.1、6.3 节构建，再核对 mconfig.h、V150、唯一入口和包哈希。当时副本同名包指向 020，恢复用归档。

### 6.7 LED 应用切换与构建核对

[023](experiments/023_led_build/EXPERIMENT.md) 校验 020 后，按第 6.6 节方式把 14 份配置、007、011、014、020 的源码与 GN、产品 out、SDK output 和 ohos 中间库归档至 `.local/experiments/023_led_build/previous-020/`。恢复 OLED 用该目录下的[原始清单路径](experiments/020_oled_build/artifacts.sha256)。

将[独立 LED 应用](../src/platform/ws63v102/starflash_led/led.c)及同目录 BUILD.gn 同步到副本 `applications/sample/wifi-iot/app/starflash_led/`。产品 features、config.py、ohos.cmake 各将 starflash_oled 改为 starflash_led，沿用按键目标的 GPIO V150 头路径。023 产品生成失败，[024](experiments/024_led_rebuild/EXPERIMENT.md) 外层成功但 flashboot 内存统计失败。两次重建分别隔离到 024 的 previous-023/ 和 025 的 previous-024/，只改应用版本标识，按第 3.1、6.3 节重建。

[025](experiments/025_led_build/EXPERIMENT.md) 为 LED 验证版本。除外层退出码，逐一核对 sdk-build.log 中 ws63_flashboot、ws63_loaderboot、ws63_liteos_app 成功、flashboot.mem 非空及 packet success，再核验 ELF、MAP 和[包哈希](experiments/025_led_build/artifacts.sha256)。三次两项包同名等长。

### 6.8 蜂鸣器应用切换

[028](experiments/028_buzzer_build/EXPERIMENT.md) 核验 007、011、014、020、025 后，将副本的 14 份配置、五版源码及 GN、产品 out、SDK output 和 interim_binary/ws63/libs/ohos 归档至 .local/experiments/028_buzzer_build/previous-025/。025 恢复包使用[原清单](experiments/025_led_build/artifacts.sha256)中的产品相对路径。

同步 [buzzer.c](../src/platform/ws63v102/starflash_buzzer/buzzer.c) 和同目录 BUILD.gn 到副本 applications/sample/wifi-iot/app/starflash_buzzer/。产品 features、config.py 和 ohos.cmake 各替换一次 starflash_led 为 starflash_buzzer。仅应用目标定义 CONFIG_PWM_USING_V151=1，核对 mconfig.h、组 API、V151 HAL 和入口。按第 3.1、6.3、6.7 节检查子构建及封包。028 构建时副本同名两项包指向 028，现已归档到 033 的 previous-028/。

### 6.9 D2 应用切换

[032 只读核查](experiments/032_seat_flow/EXPERIMENT.md) 时三处选择与产物均为 028。[033](experiments/033_seat_build/EXPERIMENT.md) 经授权按以下步骤完成切换和构建。D2 的 starflash_seat 固件包见 [033 清单](experiments/033_seat_build/artifacts.sha256)。

1. 核对 028 的 64 项清单，保留 007、011、014、020、025 备份。按 6.8 归档 14 份配置、六版应用源码与 GN、产品 `out/`、sdkv102 的 `output/` 和 `interim_binary/ws63/libs/ohos/` 至新实验 `previous-028/`。用 [028 清单](experiments/028_buzzer_build/artifacts.sha256) 验证归档，隔离旧输出。恢复使用该归档和对应配置，023、024 排除。
2. 在副本 `applications/sample/wifi-iot/app/starflash_seat/` 同步[应用目录](../src/platform/ws63v102/starflash_seat/)中的 BUILD.gn、seat_app.c、seat_flow.c、seat_flow.h。将仓库 `src/common/` 的 sf_event.h、sf_seat_state.h、sf_seat_state.c 同步到该应用下的 `common/`。逐项比对 SHA-256。公共源码只在仓库原位置维护。
3. 产品 `applications/sample/wifi-iot/app/BUILD.gn` 的 features、sdkv102 下 `build/config/target_config/ws63/config.py` 和 `libs_url/ws63/cmake/ohos.cmake` 各将唯一的 `starflash_buzzer` 替换为 `starflash_seat`。核对[目标](../src/platform/ws63v102/starflash_seat/BUILD.gn)仅编译三份 C，GPIO V150 与 OSAL 来自 sdkv102，不继承 PWM 宏。
4. 取得构建授权后按 3.1 在副本根运行 `hb set -p nearlink_dk_3863` 和 `hb build`。保留命令、退出码、build.log 和 sdk-build.log。复核 1.10.102、ws63-liteos-app、动态队列与 tick 配置、Ninja 依赖和短枚举 ABI。核对产品库与 OHOS 中间库、MAP 和 ELF 的唯一入口 `starflash_seat_entry` 来自 libstarflash_seat.a，检查调度锁、OSAL 最终符号和定时器封装。核实三个子目标、封包、SF-D2-01 和 SIMULATED 标识、旧标识排除、两处包一致性及 9 项产物大小和 SHA-256。单列既有构建警告与 Q-013。下载及串口实验另行授权。

### 6.10 D3 独立数字采集应用切换

[037](experiments/037_fsr_gpio_build/EXPERIMENT.md) 已完成切换和正式构建。037 时副本选择 `starflash_fsr_gpio`，同名固件包以 [037 清单](experiments/037_fsr_gpio_build/artifacts.sha256) 为准。

1. 复核 033 的 66 项清单，归档 14 份配置、七版应用（含 D2 的 common/）及三处输出到 D3 私有实验目录 `previous-033/`。恢复 D2 时先隔离当前版本，再成套恢复并核对 033 清单。
2. 将[独立应用](../src/platform/ws63v102/starflash_fsr_gpio/)的 BUILD.gn 和 fsr_gpio.c 同步至副本同名应用目录。按 §6.9 第 3 步的三处选择各替换一次 `starflash_seat` 为 `starflash_fsr_gpio`。按 §3.1 选产品并构建，核查唯一入口、GPIO10 方向与普通上拉、模式标识和两处包。
3. 下次切换前核对 037 的 63 项输入输出和九项产物，保存 14 份配置、八版应用及三处输出。另行核对下载候选和授权。

### 6.11 D3.4 真实载荷业务选版

[043](experiments/043_seat_real_build/EXPERIMENT.md) 已按以下流程完成切换和正式构建。当时选用 `starflash_seat_mode=real`。049 切换前按 043 的 80 项记录和[九项清单](experiments/043_seat_real_build/artifacts.sha256)复核，归档 14 份配置、八版应用和三处输出。

1. [042](experiments/042_seat_real_host/EXPERIMENT.md) 已只读核对 037 和 033。043 经 D-034 授权，先复核 §6.10 第 3 步，备份至新实验的 `previous-037/`，核验归档和三处输出隔离情况。回退时按对应清单成套恢复应用、配置与输出。D2 仍用 037 中的 previous-033。
2. 按 §6.9 第 2 步同步当前应用四件及 common 三件，另加 `sf_fsr_load.c`、`sf_fsr_load.h` 到同一 common 目录，核对九件哈希。按 §6.9 第 3 步将三处选择从 `starflash_fsr_gpio` 改为 `starflash_seat`。
3. 在副本根按 §3.1 选产品，执行 `hb build --gn-args starflash_seat_mode=real`。核对 args.gn、Ninja 中的 SF_SEAT_REAL、四个编译单元及 sdkv102 依赖。按 §6.9 第 4 步核对库、ELF、MAP、唯一入口和九项产物。真实演示版应含 `SF-D3-REAL-01 FSR` 与 SeatFSR，排查 FAULT、SeatSim、SIMULATED、FSR_DIGITAL 误入。下载候选另按当次清单核实。
4. `fsr_fault` 为独立停采测试，`simulated` 为模拟演示。切换前逐版归档并隔离旧产物。新应用要求显式选版，§6.9 的无参数命令仅适用于当时的 D2 源码。

### 6.12 D4.1 真实载荷与 OLED 联动选版

[048](experiments/048_seat_oled_host/EXPERIMENT.md) 已在主机检查 real_oled 选版。[049](experiments/049_seat_oled_build/EXPERIMENT.md) 按 D-037 完成以下步骤。下次切换前按 049 私有清单 92 项和[九项清单](experiments/049_seat_oled_build/artifacts.sha256)复核，归档 14 份配置、八版应用与三处输出。

1. 在 D3 工作树复核 §6.11 的 043 私有清单 80 项与公开产物 9 项。按 §6.10 归档配置、应用和三处输出，保留 043 整套回退材料。
2. 从 D4 工作树同步 §6.11 的九件及 seat_display.h、seat_display.c、seat_oled.c 至副本同名目录，核对 12 件哈希。确认产品 GN、config.py、ohos.cmake 三处均只选 starflash_seat。
3. 按 §3.1 选产品，副本根执行 `hb build --gn-args starflash_seat_mode=real_oled`。按 §6.9 第 4 步复核，预期六个 C 单元、SF_SEAT_REAL、SF_SEAT_OLED、CONFIG_I2C_SUPPORT_MASTER=1、I2C V150、唯一 starflash_seat_entry、SeatFSR、SeatDisplay 和 SF-D4-OLED-01。检查独立 OLED 入口、旧版标识和故障宏误入，核实 MAP、栈和内存余量、两处包及九项产物。按 [D-039](DECISIONS_AND_OPEN_QUESTIONS.md) 提供核对后的下载候选，由用户操作烧录。成功且端口释放后直接开始对应测试。

### 6.13 D4.2 真实载荷、OLED 和静默三色指示

[054](experiments/054_seat_led_host/EXPERIMENT.md) 验证五种选版。[055](experiments/055_seat_led_build/EXPERIMENT.md) 复核 049 私有 92 项和公开 9 项，在 previous-049/ 保存 14 份配置、八版应用及三处旧输出。产品 GN、config.py 和 ohos.cmake 均唯一选择 starflash_seat。

在 §6.12 的 12 件基础上同步 seat_led.c，实测共 13 件。按 §3.1 选产品，副本根执行 `hb build --gn-args starflash_seat_mode=real_led`。核对 §6.9 第 4 步、七个单元、SF_SEAT_REAL、SF_SEAT_OLED、SF_SEAT_LED 三个宏、SeatDisplay、SeatLed、GPIO 和 I2C V150、唯一 SF-D4-LED-01 及两项包。下次切换先复核 055 私有 96 项与[九项产物](experiments/055_seat_led_build/artifacts.sha256)，隔离旧输出。恢复 049 用其归档和 real_oled，板端写入按 D-039。

### 6.14 D4.2 右槽整插选版

沿用 §6.13 的 13 件源码、三处选择器和 §3.1 环境。独立选版 `hb build --gn-args starflash_seat_mode=real_slot` 增加 SF_SEAT_SLOT。核对 SF-D4-SLOT-01、P02 上拉输入、P10 下拉输入、红 11 黄 07 绿 08、唯一入口及六任务。先断电拔掉 FSR 与 SSL 再切换固件，核对串口标识后断电按对应接线恢复。055 会驱动 P02。

[068](experiments/068_seat_slot_build/EXPERIMENT.md) 保留 previous-055/，首次构建失败。[069](experiments/069_seat_slot_rebuild/EXPERIMENT.md) 隔离 previous-068/ 并同源重建通过。下次切换先复核 069 的 96 项清单和[九件产物](experiments/069_seat_slot_rebuild/artifacts.sha256)，成套保存配置、源码和三处输出。恢复五线版使用 068 中的 previous-055/ 或 055 原件，按 [070](experiments/070_seat_slot_preflight/EXPERIMENT.md) 核包并遵循 D-039。

### 失败排查顺序

1. 确认 `hb build` 位于工作副本的 OpenHarmony 根目录，`out/ohos_config.json` 的根目录、产品和输出均正确。
2. 检查 cmake、构建工具和内置工具链路径。
3. 检查 target 配置和 Kconfig 文件是否属于 sdkv102。
4. 检查输出目录是否有旧版本残留，必要时先归档再清理。
5. 检查产品层是否仍通过 sdkv100 路径拉取组件。
6. 保留完整日志后再决定是否需要调整配置。不要直接复制 sdkv100 头文件或库来绕过错误。

## 7. 基线记录模板

    日期：
    SDK 根目录：
    SDK 树：sdkv102
    target：ws63-liteos-app
    产品配置：
    板卡型号：
    构建命令：
    配置文件和 args.gn：
    ELF：
    MAP：
    FWPkg：
    SHA-256：
    烧录工具和版本：未执行/
    串口设备：
    串口配置：115200，其他参数按实物确认
    串口日志：
    结果：
    未解决问题：

