# 星闪联座课程作业 V1.0 工程实施计划

更新时间：2026-12-28
计划状态：仅规划，尚未修改 SDK、业务源码或构建配置

## 1. 实施原则

- 正式目标 SDK 为 `~/near_link_sdk` 中 `device/soc/hisilicon/ws63v100/sdkv102`。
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

### 2.2 两套树的差异与混用风险

SDK 根目录同时存在：

```text
device/soc/hisilicon/ws63v100/sdkv100
device/soc/hisilicon/ws63v100/sdkv102
```

两者位于相同的 SoC 目录名下，不能仅凭 `ws63v100` 判断 SDK 版本。当前产品 `vendor/hihope/nearlink_dk_3863/config.json` 的 `third_party_dir` 仍写着 sdkv100 风格路径，`device/soc/hisilicon/ws63v100/BUILD.gn` 又通过 `enable_soc_his_sdkv100` 选择 sdkv102 或旧 `sdk` 目标。已有 `out` 目录也不能单独证明最后一次构建使用了 sdkv102。

混用会造成以下风险：

- 头文件和静态库来自不同 SDK，产生结构体大小、枚举、ABI 或链接符号不一致。
- `BUILD.gn` 产品层、sdkv102 CMake/Kconfig 层和旧 sdkv100 组件层引用不同的组件集合。
- 增量输出目录残留旧目标，日志和固件无法对应到同一配置。
- SLE 样例能被找到但没有进入最终镜像，或者 ADC/PWM 配置与头文件版本不匹配。

正式基线必须满足：记录 `args.gn`、目标配置、头文件根、Kconfig 文件、构建日志和固件输出路径，并确认所有 SDK include 和库路径来自 sdkv102。

## 3. 工程集成方式

### 3.1 代码归属

星闪联座的规范源码以本仓库为唯一维护来源，推荐目录如下：

```text
StarFlash-Seat/
├── src/
│   ├── common/                 # 协议、事件、状态枚举、日志字段
│   ├── gateway/                # 管理网关任务和 Seat_Manager_Task
│   ├── seat_node/              # ADC、滤波和节点事件
│   ├── drivers/                # OLED、LED、蜂鸣器、NFC 适配层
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

后续有两种集成路径，基线验证后只选其中一种：

1. **sdkv102 原生应用路径**。业务模块作为 sdkv102 的应用组件接入，适合优先验证 SLE、ADC、GPIO、PWM 和 OSAL。
2. **OpenHarmony 产品组件路径**。业务源码保存在本仓库，按产品组件规则生成或挂接到 `vendor/hihope/nearlink_dk_3863`，适合复用 OLED/NFC 等套件组件。

本阶段不向 SDK 复制源码，也不修改 `BUILD.gn`、`bundle.json`、CMake 或 Kconfig。基线构建验证后再决定具体挂接点，并在决策文档中记录。

## 4. 推荐复用的官方或参考工程

| 功能 | 首选工程 | 复用内容 | 必须重新核对 |
| --- | --- | --- | --- |
| SLE 双端 | `sdkv102/application/samples/bt/sle/sle_uuid_client` 和 `sle_uuid_server` | 发现、配对、SSAP 服务、写入、通知、连接回调 | 回调上下文、通知注册、服务 UUID 和重连策略 |
| ADC | `sdkv102/application/samples/peripheral/adc`、`references/.../library/sensor/ldr` | `uapi_adc_*`、自动扫描、采样任务和均值 | FSR 分压、ADC 输入范围、通道引出和阈值 |
| OLED | `references/ws63星闪智能家居套件/04-参考源代码/wifi-iot/app/01_oled_demo` 与 `library/third_party/oled_ssd1306` | SSD1306 初始化、字符显示、I2C1 | 底板供电、GPIO15/16、7-bit 地址和总线冲突 |
| GPIO/LED | `references/.../library/sensor/light`、sdkv102 `peripheral/blinky` | `uapi_gpio_*`、pin mux 和输出 | 实际 LED 引脚、有效电平和板卡复用 |
| PWM/蜂鸣器 | `references/.../library/sensor/buzzer`、sdkv102 `peripheral/pwm` | PWM 初始化、启停、占空比 | pin/channel、频率限制和蜂鸣器电气连接 |
| RTOS 五知识点 | `sdkv102/kernel/osal` 头文件和 `vendor/.../ws63_sample/03_mutex`、`04_semaphore`、`05_message` | 任务、互斥锁、信号量、消息队列和定时器样例 | 统一使用 OSAL，队列深度和回调限制 |
| NFC | FM11NC08 原理图和数据手册 | 芯片寄存器和硬件连线资料 | sdkv102 驱动、I2C 地址和 UID 读取流程 |

SLE 不使用课程中 Hi3861/Pegasus 的 `hi_i2c_*`、`hi_pwm.h` 或旧 HAL 作为正式 API。旧课件只能作概念参考。

## 5. 任务分解与依赖

### 阶段 A：配置和硬件清单

输出是 sdkv102 配置证据、板卡数量和引脚核对表。

- 确认独立 WS63 主控板数量和型号。
- 保存当前 `args.gn`、产品配置和 `ws63-liteos-app` target 配置。
- 确认是否设置 `enable_soc_his_sdkv100=true` 以及其实际选择结果。
- 逐项核对 ADC、I2C、GPIO、PWM 和串口引脚。

### 阶段 B：基线工程

输出是未改业务逻辑的 sdkv102 基线构建证据。

- 先确认构建工具和产品目标，不执行烧录。
- 使用独立输出目录，避免旧 sdkv100 产物污染。
- 保存构建命令、构建日志、ELF、MAP 和 FWPkg 文件名。

### 阶段 C：单外设实验

顺序为 LDR ADC、FSR 分压、OLED、GPIO/LED、PWM 蜂鸣器、NFC。每个实验独立记录硬件、配置、串口输出和限制。

### 阶段 D：SLE 双板最小实验

先运行 UUID Client/Server 样例，只验证链路和固定测试帧，不接座位状态机。

### 阶段 E：业务集成

- 将 ADC 和 SLE 回调统一转换为 `SeatEvent`。
- 引入 `Seat_Manager_Task` 和状态快照。
- 接入 OLED、LED、蜂鸣器。
- 最后接入 NFC 或按键演示入口。

### 阶段 F：课程验收

对照 `COURSE_PROJECT_SPEC.md` 逐项取得证据，记录构建和测试命令，更新 `ROADMAP.md`。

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
│   ├── nfc_task.c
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
│   ├── alert_buzzer.c/.h
│   └── nfc_reader.c/.h
└── platform/ws63v102/
    ├── sf_osal_adapter.c/.h
    └── sf_board_pins.h       # 只保存已核对的板级定义
```

`sf_board_pins.h` 不得先填入未经原理图确认的 pin。每个板级定义旁边应记录来源和核验状态。

## 7. 并发实现约束

- ADC callback、SLE callback 和 timer callback 只复制数据、记录状态或投递消息。
- `Seat_Manager_Task` 是座位状态唯一写者。
- `DisplayTask` 读取状态快照时使用短时互斥锁，不能在锁内执行 I2C 长事务。
- 消息队列满时记录丢弃、合并或重试，不能静默覆盖。
- 定时器回调不阻塞，不读写可能阻塞的队列。
- OSAL 和 CMSIS-RTOS2 在同一资源上只选一种抽象。V1.0 默认选 OSAL，因为 sdkv102 SLE/ADC 样例已经使用 `soc_osal.h`。

## 8. 阶段退出条件

| 阶段 | 退出条件 |
| --- | --- |
| 配置收敛 | 已确认 sdkv102 头文件、库、Kconfig 和输出路径，sdkv100 不参与该构建 |
| 基线构建 | `ws63-liteos-app` target 可复现，产物路径和日志已保存 |
| 单外设 | LDR ADC 和至少一个输出设备有真实串口或目视证据 |
| 双板 SLE | 两块板完成发现、连接、收发和断线日志 |
| 业务集成 | 状态机、消息流、五项课程知识点和本地显示可以演示 |
| V1.0 验收 | 所有“必须完成”条目都有真实证据，未完成项标为限制 |
