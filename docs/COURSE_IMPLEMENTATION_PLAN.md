# 星闪联座课程作业 V1.0 工程实施计划

更新时间：2026-12-31
计划状态：按 [D-042 至 D-044](DECISIONS_AND_OPEN_QUESTIONS.md#双板答辩决策) 将双板分布式检测列为答辩重要目标。实际进度与 069 单板保底证据见[路线图](ROADMAP.md#当前交接)。

## 1. 实施原则

- 课程产品工作副本为 `~/near_link_sdk_starflash`，正式目标 SDK 为其中的 `device/soc/hisilicon/ws63v100/sdkv102`。
- 本仓库保存星闪联座的规范、业务源码和测试记录，SDK 继续独立管理。
- 每次只推进一个可验证阶段，先得到实验日志，再进入集成。
- 业务任务与传感器、SLE、显示驱动分层。`Seat_Manager_Task` 是座位状态唯一写入者。
- API、引脚、电压、连接数和性能数据只有在源码核对或实际实验后才能进入“已确认”列表。

## 2. sdkv100 与 sdkv102 选择

### 2.1 正式选择

本项目选择 sdkv102 作为正式开发基线。审计已确认以下证据：

- sdkv102 目录存在独立的 CMake、Kconfig、驱动、协议和应用样例。
- sdkv102 target 配置声明 `SDK_VERSION="1.10.102"`。
- sdkv102 使用 LiteOS 208.5.0，提供 `sle_uuid_client`、`sle_uuid_server`、ADC、GPIO、I2C、PWM 和 timer 样例。
- sdkv102 的目标名为 `ws63-liteos-app`，其输出目录、ELF、MAP 和 FWPkg 路径已有配置记录。

### 2.2 SDK 目录与混用风险

原树 `~/near_link_sdk` 同时存在以下目录，工作副本只复制其中的 sdkv102。

```text
device/soc/hisilicon/ws63v100/sdk
device/soc/hisilicon/ws63v100/sdkv100
device/soc/hisilicon/ws63v100/sdkv102
```

三个目录同属 `ws63v100`。产品 `vendor/hihope/nearlink_dk_3863/config.json` 的 `third_party_dir` 仍指向 sdkv100，`device/soc/hisilicon/ws63v100/BUILD.gn` 通过 `enable_soc_his_sdkv100` 选择 sdkv102 或旧 `sdk` 目标。

混用会造成以下风险：

- 头文件和静态库来自不同 SDK，产生结构体大小、枚举、ABI 或链接符号不一致。
- `BUILD.gn` 产品层、sdkv102 CMake/Kconfig 层和旧 sdkv100 组件层引用不同的组件集合。
- 增量输出目录残留旧目标，日志和固件无法对应到同一配置。
- SLE 样例能被找到但没有进入最终镜像，或者 ADC/PWM 配置与头文件版本不匹配。

板级 `liteos_m/config.gni` 设 `enable_soc_his_sdkv100 = true`，对应 GN 分支走 sdkv102。[实验 001 复核](BASELINE_BUILD_RESULT.md)发现原树适配层引用 `sdkv100/` 与 `sdk/`。实验 005 已在副本中修改路径，后续集成继续核对 `args.gn`、Kconfig、编译命令、链接清单、MAP、各库来源及最终固件。

## 3. 工程集成方式

### 3.1 代码归属

星闪联座的规范源码以本仓库为唯一维护来源，推荐目录如下：

```text
StarFlash-Seat/
├── src/
│   ├── common/                 # 协议、事件、状态枚举、日志字段
│   ├── gateway/                # 管理网关任务和 Seat_Manager_Task
│   ├── seat_node/              # ADC、滤波和节点事件
│   ├── drivers/                # OLED、LED、NFC 适配层
│   └── platform/ws63v102/      # sdkv102 API 适配，不复制 SDK 源码
├── tests/                      # 可在主机运行的状态机或协议测试
├── docs/
└── references/
```

`src/common` 不依赖具体板卡。`src/platform/ws63v102` 只包含项目需要的适配代码和构建入口，不复制或修改 SDK 核心文件。

### 3.2 构建集成边界

OpenHarmony 产品层和 sdkv102 SoC 层使用不同的构建元数据：

| 层次 | 已确认文件或目录 | 作用 |
| --- | --- | --- |
| 产品层 | `vendor/hihope/nearlink_dk_3863/config.json` | 声明 `nearlink_dk_3863`、`liteos_m` 和产品组件 |
| 产品组件 | 组件目录的 `bundle.json`、`BUILD.gn` | 把 OpenHarmony 组件和 C 源码接入产品构建 |
| SoC 层 | `device/soc/hisilicon/ws63v100/BUILD.gn` | 根据 GN 参数选择 `sdk` 或 `sdkv102` 构建入口 |
| sdkv102 层 | `sdkv102/CMakeLists.txt`、`build/config/target_config/ws63/target_config.py` | 以 `ws63-liteos-app` 组织底层组件、驱动和固件打包 |
| 样例层 | `sdkv102/application/samples/**/CMakeLists.txt`、`Kconfig` | 通过 Kconfig 和 CMake 选择 SLE/ADC/PWM 等样例 |

课程产品包含 `wifi_iot_sample_app`。切换时同步副本 `applications/sample/wifi-iot/app/BUILD.gn`、SDK 的 `config.py` 和 `ohos.cmake` 库清单。将仓库源码同步到同名应用目录，从副本根运行 `hb build`。构建配置与核验方法见[基线计划](BASELINE_BUILD_PLAN.md)。

sdkv102 原生 `build.py` 适合直接验证底层目标和原生样例。实验 001 已证实该路径会沿用产品中间库，修改产品应用时需要从上层重新构建。

## 4. 推荐复用的官方或参考工程

| 功能 | 首选工程 | 复用内容 | 必须重新核对 |
| --- | --- | --- | --- |
| SLE 双端 | `sdkv102/application/samples/bt/sle/sle_uuid_client` 和 `sle_uuid_server` | 发现、配对、SSAP 服务、写入、通知、连接回调 | 回调上下文、通知注册、服务 UUID 和重连策略 |
| ADC | `sdkv102/application/samples/peripheral/adc`、`references/.../library/sensor/ldr` | `uapi_adc_*`、自动扫描、采样任务和均值 | FSR 分压、ADC 输入范围、通道引出和阈值 |
| OLED | `references/ws63星闪智能家居套件/04-参考源代码/wifi-iot/app/01_oled_demo` 与 `library/third_party/oled_ssd1306` | SSD1306 初始化、字符显示、I2C1 | 底板供电、GPIO15/16、7-bit 地址和总线冲突 |
| GPIO/LED | `references/.../library/sensor/light`、sdkv102 `peripheral/blinky` | `uapi_gpio_*`、pin mux 和输出 | [GPIO07 → SSL RED](HARDWARE_BUDGET.md#gpio07-与红绿灯板)，已核照片，现场确认高有效 |
| PWM/蜂鸣器 | `references/.../library/sensor/buzzer`、sdkv102 `peripheral/pwm` | PWM 初始化、启停、占空比 | GPIO10 / PWM2，组 1，关断路径和短响已核对 |
| 按键 | `sdkv102/include/driver/gpio.h`、`pinctrl.h` 及[板载 USER 电路](HARDWARE_BUDGET.md) | GPIO13 输入、`uapi_gpio_get_val`、任务消抖 | [单键已实测](experiments/019_button_confirm/EXPERIMENT.md)，显示板双键共用信号另评估 |
| RTOS 任务协同 | `sdkv102/kernel/osal` 头文件和 `vendor/.../ws63_sample/03_mutex`、`04_semaphore`、`05_message` | 任务、互斥锁、信号量、消息队列和定时器样例 | 统一使用 OSAL，队列深度和回调限制 |
| NFC | FM11NC08I 参考图和芯片手册 | 通道角色与硬件接口 | 实际对端、sdkv102 驱动、I²C 地址、CSN、IRQ 与匿名事件 |

SLE 不使用课程中 Hi3861/Pegasus 的 `hi_i2c_*`、`hi_pwm.h` 或旧 HAL 作为正式 API。旧课件只能作概念参考。

## 5. 任务分解与依赖

### 阶段 A：配置和硬件清单

输出是 sdkv102 配置证据、板卡数量和引脚核对表。

- 已有一块主控，核实板型、模组、Flash 容量与 PCB 修订。
- 保存当前 `args.gn`、产品配置和 `ws63-liteos-app` target 配置。
- 复核 `enable_soc_his_sdkv100=true` 选择的子构建与各产品库实际依赖。
- 逐项核对 ADC、I2C、GPIO、PWM 和串口引脚。

### 阶段 B：基线工程

Phase 3.1 有[原生对照 001](experiments/001_baseline_build/EXPERIMENT.md)和[最小应用 005](experiments/005_clean_baseline/EXPERIMENT.md)。后续另建基线按下列要求独立取证。

- 先确认构建工具和产品目标，不执行烧录。
- 隔离输出和既有中间库，核实旧版头文件与旧 OLED 入口是否进入镜像。仅清理 output 无法消除外部静态库依赖。
- 保存构建命令、构建日志、ELF、MAP 和 FWPkg 文件名。

### Phase 3.2：基线烧录与运行

按[烧录准备稿](experiments/002_baseline_flash/FLASH_PREPARATION.md)审定固件、板型、备份及覆盖范围。[实验 002](experiments/002_baseline_flash/EXPERIMENT.md)下载成功，[实验 006](experiments/006_baseline_serial/EXPERIMENT.md)发现初始化读异常。[实验 007](experiments/007_baseline_scheduler_fix/EXPERIMENT.md)修正版的两条下载记录见 008、009。[实验 010](experiments/010_scheduler_fix_serial/EXPERIMENT.md)两次复位均见启动标识和连续心跳 1–6，未复现循环重启。系统告警单独跟踪。

### 阶段 C：单外设实验

LDR 自动扫描已完成两轮采集。[实验 011](experiments/011_ldr_build/EXPERIMENT.md) 已构建独立 ADC3 程序。已核对[同源供电方案](HARDWARE_BUDGET.md)与三线照片，[实验 012](experiments/012_ldr_flash/EXPERIMENT.md) 工具报告下载成功。[实验 013](experiments/013_ldr_serial/EXPERIMENT.md) 实测中断响应、回调长度、时间戳及遮挡重复性。正常、增强和恢复段均低于量程下限。手动采样固定返回 0。

HH-D01 板载 USER 已完成独立验证。[014](experiments/014_button_build/EXPERIMENT.md) 沿用调度锁，[015](experiments/015_button_flash/EXPERIMENT.md) 下载成功。按键任务约每 20 ms 采样，至少 3 个同值样本且跨度至少 30 ms 才确认，稳定按下 1000 ms 单次报告 LONG。重复性和限制见[实验 019](experiments/019_button_confirm/EXPERIMENT.md)。

[020](experiments/020_oled_build/EXPERIMENT.md) 已构建独立 OLED 应用，已确认[四线接法](HARDWARE_BUDGET.md#oled-独立显示)，[021](experiments/021_oled_flash/EXPERIMENT.md) 单次下载成功。[022](experiments/022_oled_serial/EXPERIMENT.md) 两轮串口帧号连续，独立视频显示 A 左、B 右交替。

GPIO/LED 已完成 [025 构建](experiments/025_led_build/EXPERIMENT.md)。[026](experiments/026_led_flash/EXPERIMENT.md) 单次下载成功。[027](experiments/027_led_serial/EXPERIMENT.md) 两轮 RST 输出通过，补采时用户确认 D1 低灭高亮。三态指示另行验收。

PWM 蜂鸣器已通过 [028 构建](experiments/028_buzzer_build/EXPERIMENT.md)，[029](experiments/029_buzzer_flash/EXPERIMENT.md) 单次下载成功。[030](experiments/030_buzzer_serial/EXPERIMENT.md) 两轮 GPIO10 / PWM2 短响与停止通过，实际频率、占空比和电平待仪器核验。后续按硬件核对表实测 FSR402B 分压安全后再接 ADC。每个实验独立记录硬件、配置、串口输出和限制。

### 阶段 D：单板业务集成

D1 已完成 [SeatEvent](../src/common/sf_event.h)、[状态机与快照](../src/common/sf_seat_state.h) 和 [WSL 测试](../tests/test_seat_state.c)。[实验 031](experiments/031_seat_host/EXPERIMENT.md) 使用模拟分类结果，覆盖事件漏投后的时限复核。实际队列容量、溢出计数、重投和任务时序待集成验证。

D2 已实现 [starflash_seat](../src/platform/ws63v102/starflash_seat/seat_app.c) 四任务与快照，使用 GPIO13、模拟采样和单次定时器。[032 主机验证](experiments/032_seat_flow/EXPERIMENT.md) 覆盖上述流程与失败处理。用户已确认[单键方案 A（D-025）](DECISIONS_AND_OPEN_QUESTIONS.md)。[033 正式构建](experiments/033_seat_build/EXPERIMENT.md) 已核对唯一入口、四任务和封包。[034 单次下载](experiments/034_seat_flash/EXPERIMENT.md)成功。[035 串口](experiments/035_seat_serial/EXPERIMENT.md) 分段验证 USER、四任务、六态、到期及恢复。队列饱和与同刻冲突在主机模拟。

D3 按 D-028 优先用 GPIO10 普通内部上拉验证裸片手按。[036](experiments/036_fsr_gpio_host/EXPERIMENT.md) 完成独立数字输入主机模拟和目标语法检查。[037](experiments/037_fsr_gpio_build/EXPERIMENT.md) 正式构建通过，已核对 GPIO10 输入和普通上拉。[038](experiments/038_fsr_gpio_flash/EXPERIMENT.md) 单次下载成功，[039](experiments/039_fsr_gpio_serial/EXPERIMENT.md) 两轮空引脚稳定为高。[040](experiments/040_fsr_gpio_press/EXPERIMENT.md) 三轮按放及独立复验通过。[041](experiments/041_fsr_load_host/EXPERIMENT.md) 数字载荷判定及脱敏报告回放通过。[042](experiments/042_seat_real_host/EXPERIMENT.md) GPIO10 真实模式接入六态业务，主机验证通过。[043](experiments/043_seat_real_build/EXPERIMENT.md) 真实业务版已构建。[044](experiments/044_seat_real_flash/EXPERIMENT.md) 单次下载成功，[045](experiments/045_seat_real_serial/EXPERIMENT.md) 两次复位均在 447 ms 进入 FREE。[046](experiments/046_seat_real_press/EXPERIMENT.md) 手按六态闭环通过，[047](experiments/047_seat_real_edges/EXPERIMENT.md) 分段补测按住复位、点按、恢复原预约及暂离有载到期。证据范围见[分阶段计划](D3_FSR_PLAN.md)。D2 模拟版保留，ADC 电测另行取证。

D4.1 已用 [049](experiments/049_seat_oled_build/EXPERIMENT.md) 的 `real_oled` 固件完成 [052](experiments/052_seat_oled_live/EXPERIMENT.md) 四轮实屏联调。保留该版用于演示与回退。

**D4.2 · 三色静默指示（实板六态灯色通过）**

1. [053](experiments/053_seat_oled_reset/EXPERIMENT.md) 复测 049 三次 RST，首帧与实屏均正常。051 的 ACK 错误未复现。
2. [054](experiments/054_seat_led_host/EXPERIMENT.md) 完成主机、输出故障隔离与目标检查。[055](experiments/055_seat_led_build/EXPERIMENT.md) 保留 real_oled，归档 049 并构建 real_led。[058](experiments/058_seat_led_flash/EXPERIMENT.md) 用户下载，[059](experiments/059_seat_led_serial/EXPERIMENT.md) 启动成功。
3. [060](experiments/060_seat_led_lights/EXPERIMENT.md) 三板整插发生干扰，[061](experiments/061_seat_led_isolate/EXPERIMENT.md) 只拔 SSL 恢复。按[五线接法](HARDWARE_BUDGET.md#d42-静默三色指示)通过 [062 逐灯](experiments/062_seat_led_polarity/EXPERIMENT.md)、[063 四轮](experiments/063_seat_led_live/EXPERIMENT.md)、[064 带载复位](experiments/064_seat_led_offline/EXPERIMENT.md)和 [065 过期与恢复](experiments/065_seat_led_stale/EXPERIMENT.md)。[066](experiments/066_seat_led_recovery/EXPERIMENT.md) 补测待定熄灯。OFFLINE 文字待目视，长时稳定性另验。
4. D-041 增加 real_slot。[067](experiments/067_seat_slot_host/EXPERIMENT.md) 六模式回归，[068](experiments/068_seat_slot_build/EXPERIMENT.md) 产品层失败，[069](experiments/069_seat_slot_rebuild/EXPERIMENT.md) 全量重建通过。[070](experiments/070_seat_slot_preflight/EXPERIMENT.md) 核包、[071](experiments/071_seat_slot_flash/EXPERIMENT.md) 用户烧录、[072](experiments/072_seat_slot_serial/EXPERIMENT.md) 空槽核对后，三板整插，FSR 改接 P02。[073 逐灯](experiments/073_seat_slot_lights/EXPERIMENT.md)、[074 四轮](experiments/074_seat_slot_live/EXPERIMENT.md)、[075 过期与恢复](experiments/075_seat_slot_offline/EXPERIMENT.md) 通过。复位时红灯短亮，无蜂鸣。离线文字有写屏记录，目视待确认。

### D5 双板实施顺序

每一行通过后，确认下一阶段范围再进入。两板分别建档，写入遵循 D-039。失败先保存当次命令、包、串口与原因，保底恢复按[069 清单](D5_SLE_COMPATIBILITY.md#单板恢复)。

| 阶段与目标 | 入口及修改范围 | 实验与通过标准 | 失败处理和恢复 |
| --- | --- | --- | --- |
| D5.1 核验 | 069、RevA01 与既有 SDK，只读核查及文档 | [076](experiments/076_bearpi_factory_serial/EXPERIMENT.md)、[兼容性与设计](D5_SLE_COMPATIBILITY.md)，明确已知与缺口 | 适配或恢复有缺口时保留原板，D5.2 先补证 |
| D5.2 独立最小应用 | 路线 A，隔离小熊派配置、构建输出、串口标识和周期计数，排除默认点灯及其他入口 | [082 构建](experiments/082_bearpi_boot_fix/EXPERIMENT.md)、[085 用户下载](experiments/085_bearpi_fix_flash/EXPERIMENT.md)、[086 两轮 RST](experiments/086_bearpi_fix_serial/EXPERIMENT.md) 通过。每轮唯一标识、版本、递增 seq 和 uptime_s，两轮 boot=1 | 按 D-048 将出厂应用恢复改为可选。写前核对板型、Flash、分区及 NV 边界，异常停写。小熊派保留 082，HH 保留 069 |
| D5.3 固定帧 | [087 主机](experiments/087_sle_host/EXPERIMENT.md)、[092 Server](experiments/092_sle_server_ops/EXPERIMENT.md)、[109 Client](experiments/109_sle_client_rebuild/EXPERIMENT.md)，仅双 USB | [固定帧](SLE_DUAL_BOARD_TEST_PLAN.md#8-成功判据)通过。两种顺序、写读、通知、主动重连和双方 RST 见 [112–115](EXPERIMENT_LOG.md)，[116 连续段](experiments/116_sle_continuous/EXPERIMENT.md) 217/217 | 停启恢复依赖当前库，保留 069、082 同板回退，详见[异常与实测](D5_SLE_COMPATIBILITY.md#双板实测与重连边界) |
| D5.4 数字载荷 | [117–127](EXPERIMENT_LOG.md) 验证 GP10、内部上拉与独立 118，母母线接 FSR。[128 主机](experiments/128_bearpi_fsr_sle_host/EXPERIMENT.md)、[129 共存构建](experiments/129_bearpi_fsr_sle_build/EXPERIMENT.md)通过 | [独立按放及故障恢复](D5_SLE_COMPATIBILITY.md#d54-手按与共存证据)和[连续共存](experiments/135_bearpi_fsr_sle_continuous/EXPERIMENT.md)通过，开路无法区分。重复复位自动恢复部分通过 | 十次中七次自动恢复，三次仅复位 HH 后恢复。见 [Q-004 对照](SLE_DUAL_BOARD_TEST_PLAN.md#d54-共存复测条件)。单板演示按 069 恢复 |
| D5.5 业务集成 | D5.4 通过，验证业务帧容量。两端加编解码，管理端加远端事件适配，确认恢复 OLED、SSL 接线 | 先跑主机回放，再按 046–047、074 复验六态、30/20 秒与静默，唯一远端来源 | 分离采集、通信与业务回放，回退两端已验版本，演示可恢复 069 |
| D5.6 可靠性 | 业务闭环后调心跳、采样截止、重连和快照 | 对照 075，注入满队列、延迟、乱序、重启、掉电与有心跳停采。均能离线、拒旧、按原截止和新窗口恢复 | 保留 OFFLINE 和上下文，回到 D5.5 定位，禁止失联释放 |
| D5.7 验收 | 锁定双端包与 069，准备实屏、串口和讲稿 | 两种上电顺序、整机断链恢复、单板回归、彩排，记录实屏离线与复位灯色。归档后进课程验收 | 时间或证据不足则切 069，按实测范围展示双板 |

ADC 电测独立排期。独立启动及固定帧已在 12 月 31 日完成。1 月 1–3 日预留给核对证据和确认下一阶段，4–6 日采集与集成，7–8 日可靠性、回归和彩排。1 月 9 日按证据交付。

### 阶段 E：课程验收

对照 `COURSE_PROJECT_SPEC.md` 逐项取得证据，记录构建和测试命令，更新 `ROADMAP.md`。按实际使用的 ADC 和 RTOS 机制准备演示，1 月 9 日提交并答辩。

### 阶段 F：后续扩展

- NFC 先核实交互方向，再验证对端和驱动，接入匿名签到事件。

## 6. 业务源码建议结构

```text
src/
├── common/
│   ├── sf_protocol.h/.c       # 帧字段、序号和长度校验
│   ├── sf_event.h             # SeatEvent 类型
│   └── sf_seat_state.h/.c     # 状态机纯逻辑和转换原因
├── gateway/
│   ├── gateway_main.c
│   ├── seat_manager_task.c
│   ├── button_task.c         # 按键预约、签到和暂离
│   ├── nfc_task.c            # 后续扩展
│   ├── display_task.c
│   └── gateway_sle_client.c
├── seat_node/
│   ├── seat_node_main.c
│   ├── adc_sampling_task.c
│   ├── sensor_decision_task.c
│   └── seat_node_sle_server.c
├── drivers/
│   ├── fsr_adc.c/.h
│   ├── oled_display.c/.h
│   ├── status_led.c/.h
│   └── nfc_adapter.c/.h      # 后续按核实的角色接入
└── platform/ws63v102/
    ├── sf_osal_adapter.c/.h
    └── sf_board_pins.h       # 只保存已核对的板级定义
```

`sf_board_pins.h` 不得先填入未经原理图确认的 pin。每个板级定义旁边应记录来源和核验状态。

## 7. 并发实现约束

- ADC 和 SLE 回调仅复制必要数据，先确认上下文和数据生命周期，受限上下文通过信号量唤醒任务处理。
- `Seat_Manager_Task` 是座位状态唯一写者。
- `DisplayTask` 读取状态快照时使用短时互斥锁，不能在锁内执行 I2C 长事务。
- 消息队列满时记录丢弃、合并或重试，不能静默覆盖。
- 软件定时器回调只通过 `osal_sem_up` 唤醒计时任务。即使等待时间为 0，回调也不读写 OSAL 队列。计时任务复核单调时钟、续启定时器并入队，状态管理任务丢弃过期预约的旧超时事件。
- OSAL 和 CMSIS-RTOS2 在同一资源上只选一种抽象。V1.0 默认选 OSAL，因为 sdkv102 SLE/ADC 样例已经使用 `soc_osal.h`。

## 8. 阶段退出条件

| 阶段 | 退出条件 |
| --- | --- |
| 配置收敛 | 已确认 sdkv102 头文件、库、Kconfig 和输出路径，sdkv100 不参与该构建 |
| 基线构建 | `ws63-liteos-app` 产物路径、日志、依赖和哈希已记录，复现性需独立构建验证 |
| 基线烧录与运行 | 实际写入日志与复位启动日志可关联到已确认的固件，两次启动达到准备稿判据 |
| 单外设 | LDR ADC 和至少一个输出设备有真实串口或目视证据 |
| 业务集成 | FSR 载荷、按键预约与签到、状态机、消息流、OLED 和 SSL 三色静默反馈可以演示 |
| V1.0 验收 | 所有“必须完成”条目都有真实证据，未完成项标为限制 |
| 双板答辩目标 | D5.7 整机实测及单板回归齐备，双端链路与业务分别取证 |
| 后续扩展 | NFC 有真实匿名交互证据 |
