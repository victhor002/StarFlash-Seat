# 星闪联座项目资料使用指南

任务入口和最小阅读路径见[文档入口](README.md)。资料总索引见 [`references/INDEX.md`](../references/INDEX.md)。以下阶段编号用于资料分类，项目进度见[路线图](ROADMAP.md)。课件路径相对 `references/`，编号开头的套件目录相对 `references/ws63星闪智能家居套件/`，示例的 `app/` 和 `library/` 相对 `04-参考源代码/wifi-iot/`。

## 使用原则

1. 先核对实际开发板型号、芯片版本、SDK 版本和烧录方式，再选择示例。`WS63V100`、不同 `HH-*` 板卡和课程使用的 Hi3861/Pegasus 板卡不能默认视为同一硬件。
2. 源码和构建文件优先于课件截图。先阅读 `references/ws63星闪智能家居套件/04-参考源代码/wifi-iot/` 的 `BUILD.gn`、`bundle.json`、头文件和实现，再移植课程示例。
3. 资料状态分为已验证、部分提取和待核实。扫描 PDF、原理图、CHM、RAR 和历史日志不能作为未经复核的技术事实。
4. 不修改 `references/` 原文件。需要 OCR、解包或转换时，将输出放到独立临时目录或新的工作资料目录。
5. 每个阶段记录命令、硬件、SDK、结果、日志路径和未解决问题。历史 BurnTool 日志不能替代本次测试记录。

## 按开发阶段使用

### 阶段 0：环境与硬件核验

阅读顺序建议如下：

- `docs/PROJECT_CONTEXT.md`、`docs/TECHNICAL_PLAN.md`、`docs/HARDWARE_BUDGET.md`、`docs/DECISIONS_AND_OPEN_QUESTIONS.md`
- [开发板图片速查](../references/INDEX.md#开发板图片速查)按板型、正背面与接口定位 `references/开发板图片/` 中的实物照、装箱清单和板卡规格图
- `references/ws63星闪智能家居套件/00-芯片手册/00.hardware/WS63V100系列 Wi-Fi、BLE和SLE Combo芯片 硬件用户指南_01.pdf`
- `references/ws63星闪智能家居套件/00-芯片手册/00.hardware/WS63V100 开发板 使用指南_01.pdf`
- `references/ws63星闪智能家居套件/00-芯片手册/00.hardware/WS63芯片硬件设计checklist_V1.4.xlsx`
- `references/ws63星闪智能家居套件/00-芯片手册/01.software/board/WS63V100 SDK开发环境搭建 用户指南_01.pdf`

需要记录板卡丝印和型号、WS63 芯片版本、SDK 压缩包或提交版本、编译主机、Ubuntu 版本、工具链版本、串口设备、烧录工具版本和实际连接方式。`03-实验手册/00-星闪v102环境搭建(oh_sdk_20250508).pdf` 是扫描版，需 OCR 后再引用其中的命令。

### 阶段 1：最小工程、烧录和串口

实验 001 使用 sdkv102 的 `build.py` 和 `ws63-liteos-app`。实验 005 使用 `~/near_link_sdk_starflash` 根目录下的 `hb build`，由产品 GN 和 SDK 两份库清单共同选入应用。先读[两层构建入口](BASELINE_BUILD_PLAN.md)、[构建复核](BASELINE_BUILD_RESULT.md)和[烧录准备](experiments/002_baseline_flash/FLASH_PREPARATION.md)，再查以下资料。

- `00-芯片手册/01.software/tools/WS63V100 BurnTool工具 使用指南_01.pdf`
- `05-测试固件/星闪固件烧录说明.doc`
- `05-测试固件/*.fwpkg`
- `06-工具包/BurnTool_5.0.39/`

每次烧录记录固件文件名、芯片/板卡、串口、工具版本、开始/结束时间、串口输出和结果。`BurnTool/log.txt` 与 `optLog/*.txt` 只用于了解历史操作，不代表当前烧录成功。

### 阶段 2：GPIO、I2C、OLED、蜂鸣器和指示灯

优先使用 WS63 源码中的 `uapi_*` 实现：

- OLED：`app/01_oled_demo/` 与 `library/third_party/oled_ssd1306/`
- I2C：`library/easy_tool/easy_i2c/`
- 蜂鸣器：`library/sensor/buzzer/`
- 灯：`library/sensor/light/`

源码已确认 OLED 使用 I2C bus 1、GPIO15/16、设备地址 `0x3C`，蜂鸣器使用 PWM pin 9/channel 1，灯使用 GPIO pin 11。实际板卡仍需用原理图复核。

课程 `7.1 I2C驱动OLED显示屏-1.pptx` 使用过 `0x78` 的 8-bit 地址表达，而 WS63 源码使用 `0x3C`。开发时统一使用驱动所需的地址格式，不能把两个数字当成两个设备地址。`03-实验手册/实验附件/` 中的 `IoTI2c*`、`IoSetFunc` 和 `IOT_IO_NAME_GPIO_*` 属于旧 HAL 代际，移植前必须逐项替换并编译验证。

### 阶段 3：ADC、AHT20 和其他传感器

使用 `app/03_aht20_demo/`、`app/04_ldr_demo/` 和对应 `library/sensor/` 目录做单外设验证。源码已确认：

- AHT20 地址 `0x38`
- 触发测量命令 `0xAC`
- 触发后至少等待 75 ms，并处理 busy 状态
- LDR 使用 ADC channel 2、ADC 初始化/上电/自动扫描和 callback 求均值

LDR 示例的 ADC2 与蜂鸣器在 GPIO_09 冲突，DCL 的 R11 上拉还涉及启动限制。[实验 011](experiments/011_ldr_build/EXPERIMENT.md) 选独立 GPIO10 / ADC3，接入前须按[电路与候选接线](HARDWARE_BUDGET.md)复核实物。FSR 只能感知载荷，PIR 只能提供活动信号，两者都不能单独判定真人占座。

### 阶段 4：RTOS 任务与同步

课程资料和源码对应关系见 [`SDK_EXAMPLE_MAP.md`](SDK_EXAMPLE_MAP.md)。建议先运行和理解：

- `课件/样例源码/message.c`
- `课件/样例源码/mutex.c`
- `课件/样例源码/semp.c`
- `课件/样例源码/semp_basic.c`
- `课件/4.2` 至 `4.7` PPTX

单板阶段由采集、处理、按键和显示任务配合 `Seat_Manager_Task`。它是座位状态唯一写入者。互斥锁保护共享快照，软件定时器回调以信号量唤醒计时任务，由任务投递事件。NFC 和 SLE 具备条件后接入。

### 阶段 5：NFC 和 SLE 双端通信

NFC 资料入口：

- `01-电路原理图/HiSpark_WiFi_IoT_NFC_VER.A.pdf`
- `02-数据手册/HiSpark_WiFi_IoT_NFC_VER.A/FM11NC08_datasheet.pdf`
- `02-数据手册/HiSpark_WiFi_IoT_NFC_VER.A/NFC_FM11NC08I_2018-02-07.PDF`
- 对应 `HH-D*` 的 AT 手册和板卡原理图

2026-12-29 复核本地 PDF 文本。`HiSpark_WiFi_IoT_NFC_VER.A.pdf` 的 U1 标注 FM11NC08I，含 SCL、SDA、CSN、IRQ_N。`FM11NC08_datasheet.pdf` 第 8 页描述与外部读卡器或 NFC 手机交互，第 23、25 页说明 I²C 从机、访问前拉低 CSN 和默认可配置 7 位地址 `1010_111`（`0x57`）。实物型号、实际地址、拨码、供电和总线仍需核对。资料支持通道/标签方案，尚无主动读取另一张无源卡的依据。先明确签到对端，使用本地匿名数据。

SLE C 示例位于外部 `sdkv102/application/samples/bt/sle/`。先用两台实际兼容设备验证发现、建链、收发、断链和重连，再将协议接入业务。区分 AT 流程、星形多连接与 Mesh，连接数以配置和实测为准。

### 阶段 6：座位状态机、离线和故障恢复

按[课程规格](COURSE_PROJECT_SPEC.md)使用 `FREE`、`RESERVED`、`OCCUPIED`、`TEMP_LEAVE`、`ABNORMAL`、`OFFLINE`。持续载荷与授权矛盾时待确认，节点断链或数据过期优先标记 `OFFLINE`。

建议为每个状态转移记录事件类型、采样时间、节点 ID、原始值摘要、阈值版本、当前链路状态、转移前后状态和拒绝原因。状态转移规则不应直接写在传感器驱动中。

## API 代际差异

| API/符号 | 来源 | 用法 |
| --- | --- | --- |
| `uapi_i2c_master_init/write/read`、`uapi_pin_set_mode` | WS63 `04-参考源代码/wifi-iot` | 以实际 WS63 SDK 头文件和 `BUILD.gn` 为准 |
| `uapi_adc_*` | WS63 LDR 示例 | 以 SDK 头文件核对 channel、回调和返回值 |
| `uapi_pwm_*`、`uapi_gpio_*` | WS63 蜂鸣器/灯示例 | 以实际 pin mux 和板卡原理图核对 |
| `IoTI2cInit/Write/Read`、`IoSetFunc` | 课程课件和实验附件 | 旧 HAL/课程接口，不能直接假设在 WS63 V102 可用 |
| `hi_i2c_*`、`hi_io.h`、`hi_pwm.h` | 课程 Hi3861/Pegasus 示例 | 课程板卡语境，移植 WS63 前必须核对适配层 |
| `osTimer*`、`osMutex*`、`osSemaphore*`、`osMessageQueue*` | CMSIS-RTOS2 课件和样例 | 先确认当前 OpenHarmony SDK 的 CMSIS-RTOS2 头文件和配置 |

任何 API 名称、枚举、返回值、线程上下文和中断限制都要以当前 SDK 头文件和可编译的官方示例为最终依据。

## 资料缺口和下一步核验

- 7 份实验 PDF 中已核对 LDR 手册。其余 6 份先尝试读取正文，必要时执行 OCR，再人工核对命令、引脚、地址和版本号。
- 解包 `ws63-Document-Cn.chm` 和 `WS63硬件模组参考设计.rar` 到独立目录，建立章节级索引。
- 确认实际开发板属于哪一个 `HH-*` 型号，并把实物丝印与对应原理图绑定。
- 依据 [SDK 审计复核](WS63V102_SDK_AUDIT.md) 逐项核对本次固件的配置与实际链接对象。
- 借用或确认第二块兼容 SLE 设备后，记录双端发现、建链、心跳、断链和重连测试结果。
