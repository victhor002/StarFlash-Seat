# 星闪联座项目资料使用指南

资料总索引见 [`references/INDEX.md`](../references/INDEX.md)。本指南面向本地开发、实验记录和故障定位，所有路径均相对于仓库根目录。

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
- `references/说明书/` 三张套件图片，用于确认套件组成和板卡外观
- `references/ws63星闪智能家居套件/00-芯片手册/00.hardware/WS63V100系列 Wi-Fi、BLE和SLE Combo芯片 硬件用户指南_01.pdf`
- `references/ws63星闪智能家居套件/00-芯片手册/00.hardware/WS63V100 开发板 使用指南_01.pdf`
- `references/ws63星闪智能家居套件/00-芯片手册/00.hardware/WS63芯片硬件设计checklist_V1.4.xlsx`
- `references/ws63星闪智能家居套件/00-芯片手册/01.software/board/WS63V100 SDK开发环境搭建 用户指南_01.pdf`

需要记录板卡丝印和型号、WS63 芯片版本、SDK 压缩包或提交版本、编译主机、Ubuntu 版本、工具链版本、串口设备、烧录工具版本和实际连接方式。`03-实验手册/00-星闪v102环境搭建(oh_sdk_20250508).pdf` 是扫描版，需 OCR 后再引用其中的命令。

### 阶段 1：最小工程、烧录和串口

先使用 `课件/3.1 HelloWorld.pptx` 理解课程构建流程，再以 `04-参考源代码/wifi-iot/` 的 `BUILD.gn` 和 `bundle.json` 为 WS63 工程入口。烧录时参考：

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

ADC 的满量程、输入电压和分压电阻不能从课件示例直接推导。先读取 WS63 数据手册和板卡原理图，确认 ADC 输入范围，再接入 FSR、GL5537 或其他模拟传感器。FSR 只能感知载荷，PIR 只能提供运动热释电信号，两者都不能单独判定真人占座。

### 阶段 4：RTOS 任务与同步

课程资料和源码对应关系见 [`SDK_EXAMPLE_MAP.md`](SDK_EXAMPLE_MAP.md)。建议先运行和理解：

- `课件/样例源码/message.c`
- `课件/样例源码/mutex.c`
- `课件/样例源码/semp.c`
- `课件/样例源码/semp_basic.c`
- `课件/4.2` 至 `4.7` PPTX

星闪联座的任务边界建议保持为传感器采集、传感器处理、NFC、SLE 通信、显示和 `Seat_Manager_Task`。由 `Seat_Manager_Task` 作为座位状态的唯一写入者，其他任务通过消息队列提交事件。只有在确有共享资源时才使用互斥锁。定时器回调只提交轻量事件，不在回调中执行阻塞操作。

### 阶段 5：NFC 和 SLE 双端通信

NFC 资料入口：

- `01-电路原理图/HiSpark_WiFi_IoT_NFC_VER.A.pdf`
- `02-数据手册/HiSpark_WiFi_IoT_NFC_VER.A/FM11NC08_datasheet.pdf`
- `02-数据手册/HiSpark_WiFi_IoT_NFC_VER.A/NFC_FM11NC08I_2018-02-07.PDF`
- 对应 `HH-D*` 的 AT 手册和板卡原理图

NFC 只用于演示签到/座位绑定，使用演示卡号或本地匿名映射，不采集真实个人身份信息。

当前资料库没有已确认的 SLE `uapi_*` C 示例。SLE 开发应先用两台实际兼容设备验证发现、建链、收发、断链和重连，再将协议接入业务。不要把 AT 指令流程、SLE 星形多连接和 SLE Mesh 混为一谈。WS63 连接数需以实际 SDK 配置为准，不能无条件写成 8 条独立 SLE 连接。

### 阶段 6：座位状态机、离线和故障恢复

传感器和通信任务只产生事件。状态机至少需要区分 `FREE`、`OCCUPIED`、`UNCERTAIN`、`OFFLINE` 和数据过期。压力、PIR、光照、NFC 绑定和 SLE 心跳应通过时间窗口组合，避免单次采样改变长期状态。节点断链或数据过期时必须标记 `OFFLINE`/过期，不能直接判为空闲。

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

- 对 7 份扫描实验 PDF 执行 OCR，并人工核对命令、引脚、地址和版本号。
- 解包 `ws63-Document-Cn.chm` 和 `WS63硬件模组参考设计.rar` 到独立目录，建立章节级索引。
- 确认实际开发板属于哪一个 `HH-*` 型号，并把实物丝印与对应原理图绑定。
- 获取或定位当前使用的 WS63 SDK 源码头文件，核对 SLE、ADC、NFC 和 RTOS 配置。
- 借用或确认第二块兼容 SLE 设备后，记录双端发现、建链、心跳、断链和重连测试结果。
