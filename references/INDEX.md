# 星闪联座本地技术资料索引

2026-12-31 补入 [BearPi-Pico H3863 官方资料](#bearpi-pico-h3863-官方资料)和[正背面实物照](#开发板图片速查)。下文的阶段数字沿用[资料分类](../docs/REFERENCE_GUIDE.md)，开发进度见[路线图](../docs/ROADMAP.md)。本目录仅索引纳入 Git，原始资料保存在本地。

## 1. 资料盘点

### 数量与目录

| 顶层目录 | 文件数 | 内容 |
| --- | ---: | --- |
| `ws63星闪智能家居套件` | 279 | WS63 芯片手册、板卡/模组资料、原理图、数据手册、实验手册、源码、固件和工具 |
| `教材pdf` | 2 | OpenHarmony 轻量设备开发教材和下载标记 |
| `开发板图片` | 22 | [按板型、接口和拍摄面查图](#开发板图片速查)，含 20 张 JPG 和 2 张说明书 WebP |
| `BearPi-Pico-H3863` | 23 | 原理图、11 篇离线教程、10 份网盘原件、资料清单，图纸修订待核 |
| `FSR薄膜压力传感器资料包v6.8` | 100 | 压力传感器规格书、曲线和配套资料，按目录计数，具体型号待核 |
| `课件` | 42 | OpenHarmony 课程 PPTX 和样例源码 |
| **合计** | **468** | 含同步元数据和工具文件，索引文件自身另计 |

| 类型 | 数量 |
| --- | ---: |
| `.pdf` | 155 |
| `.PDF` | 7 |
| `.pptx` | 26 |
| `.doc` | 3 |
| `.c` | 26 |
| `.h` | 18 |
| `BUILD.gn`/`.gn` | 17 |
| `.json` | 3 |
| `.html` | 11 |
| `.xml` | 1 |
| `.md` | 3 |
| `.xlsx` | 1 |
| `.rar` | 2 |
| `.chm` | 2 |
| `.fwpkg` | 8 |
| `.ini` | 23 |
| `.txt` | 10 |
| `.JLinkScript` | 4 |
| `.dll` | 22 |
| `.exe` | 5 |
| `.EXE` | 1 |
| `.zip` | 5 |
| `.sys` | 4 |
| `.lib` | 4 |
| `.inf` | 3 |
| `.cat` | 3 |
| `.ino` | 2 |
| `.apk` | 1 |
| `.jpg` | 23 |
| `.webp` | 2 |
| `.DS_Store` | 13 |
| `.WeDrive` | 57 |
| `:Zone.Identifier` | 1 |
| 无扩展名 | 2 |

### 目录结构

```text
references/
├── ws63星闪智能家居套件/
│   ├── 00-芯片手册/00.hardware/          # WS63 硬件与开发板文档
│   ├── 00-芯片手册/01.software/          # SDK、驱动、网络、测试、工具文档
│   ├── 00-芯片手册/document/HH-*         # 星闪板卡/模组资料
│   ├── 01-电路原理图/                    # DCL、EM、NFC、OLED、SSL 原理图
│   ├── 02-数据手册/                      # 传感器、NFC、SSD1306 与源码
│   ├── 03-实验手册/                      # 7 份实验手册和实验附件
│   ├── 04-参考源代码/wifi-iot/           # WS63V100 SDK V102 风格工程
│   ├── 05-测试固件/                      # 5 个 fwpkg 和烧录说明
│   └── 06-工具包/BurnTool_5.0.39/        # BurnTool、配置、动态库、日志
├── 教材pdf/
├── 开发板图片/                           # 实物照、局部特写和套件说明书
├── BearPi-Pico-H3863/                   # 原理图、官方教程/、芯片手册/、硬件资料/、固件/、资料清单.json
├── FSR薄膜压力传感器资料包v6.8/
└── 课件/
    └── 样例源码/                         # RTOS、PWM、EasyWiFi 样例
```

### 提取方法与证据边界

- PPTX 通过读取 `ppt/slides/slide*.xml` 的实际文字，已核对页数、API、路径和示例主题。
- WS63 C/H/BUILD.gn/JSON 通过源码、构建文件和配置字段核对。
- 大多数官方 PDF 有文本对象和 ToUnicode CMap。原理图、板卡规格书和部分数据手册是文本/图纸混合资料，关键引脚和电气参数仍需人工核对。
- `03-实验手册` 的 7 份 PDF 带 `/Encrypt` 并含大量 `/Subtype /Image`。2026-12-29 用本地 PDFium 读到 LDR 手册正文并核对图页，另外 6 份待核。
- 当前环境没有可靠的 PDF、CHM、RAR 和旧 `.doc` 全文解析工具。未读到的章节不作为已验证事实。

## 2. 按主题分类

### 2.0 十一个主题分类矩阵

| 编号 | 分类 | 主要资料入口 | 当前证据状态 |
| ---: | --- | --- | --- |
| 1 | OpenHarmony 系统与开发环境 | `课件/2.2.1*`、`3.1*`、`3.2*`、`3.3*`、`教材pdf/`、`04-参考源代码/wifi-iot/` | PPTX 和工程文件已读取 |
| 2 | WS63 芯片与 SDK | `00-芯片手册/00.hardware/`、`01.software/board/`、`04-参考源代码/wifi-iot/` | 外部开发树为 sdkv102，宏 1.10.102。主控背面可见 HH-D01 |
| 3 | 星闪 SLE 通信 | AT 建链流程、AT 手册、HH-D* AT 案例、星闪认证测试指导书 | C 示例见[外部 SDK 审计](../docs/WS63V102_SDK_AUDIT.md) |
| 4 | ADC 与传感器 | `课件/6.1*`、AHT20/LDR/AS312/MQ-2 数据手册、`library/sensor/ldr/` | LDR/AHT20 源码已读取，电气参数需核对 |
| 5 | 定时器 | `课件/4.3*`、`4.4*` | `osDelay`、`osTimer*` 已从课件读取 |
| 6 | 互斥锁 | `课件/4.5*`、`课件/样例源码/mutex.c` | CMSIS-RTOS2 API 和样例已读取 |
| 7 | 信号量 | `课件/4.6*`、`semp.c`、`semp_basic.c` | 生产者消费者和计数信号量样例已读取 |
| 8 | 消息队列 | `课件/4.7*`、`message.c` | `osMessageQueueNew/Put/Get` 已读取 |
| 9 | GPIO、I2C、NFC、OLED | `课件/5.*`、`6.3*`、`7.1*`、原理图、`library/easy_tool/`、`oled_ssd1306/`、FM11NC08 资料 | WS63 GPIO/I2C/OLED 源码已读取，NFC 驱动待核实 |
| 10 | 开发板硬件及引脚定义 | [开发板图片速查](#开发板图片速查)、`00.hardware/`、`01-电路原理图/`、`document/HH-*`、硬件检查表 | 用照片找丝印，再查原理图和 WS63 指南 |
| 11 | 实验案例及完整源码 | `03-实验手册/`、`04-参考源代码/wifi-iot/`、`课件/样例源码/`、`05-测试固件/` | 源码目录完整保留，LDR 实验 PDF 已核对 |

### 2.1 OpenHarmony 系统与开发环境

| 资料 | 原始路径 | 已读取内容 | 芯片/SDK与阶段 | 参考价值 |
| --- | --- | --- | --- | --- |
| 轻量级 OH 开发环境搭建 | `课件/2.2.1【实验1.1-润和板】轻量级OH-开发环境搭建.pptx` | VMware、Ubuntu 20.04、DevEco/VSCode、源码、工具链、`hb build`，37 页 | OpenHarmony 课程，阶段 0 | 环境复现 |
| HelloWorld | `课件/3.1 HelloWorld.pptx` | `applications/sample/wifi-iot/app/startup`、`BUILD.gn`、编译、烧录、串口验证，31 页 | OpenHarmony mini，阶段 1 | 最小工程入口 |
| 轻量系统的编译构建 | `课件/3.2 轻量系统的编译构建.pptx` | GN/Ninja、构建流程，32 页 | OpenHarmony，阶段 0-1 | 构建诊断 |
| 编译构建系统的使用 | `课件/3.3 编译构建系统的使用.pptx` | 组件、`components.json`、`config.json`，29 页 | OpenHarmony，阶段 0-1 | 工程配置 |
| 数据持久化 | `课件/3.4 轻量系统的数据持久化.pptx` | KV、文件操作、CRUD，课件给出 key 32 字节/value 128 字节限制，25 页 | 课程 API，阶段 6 | 本地状态保存，限制需按 SDK 复核 |
| 理论教材 | `教材pdf/OpenHarmony轻量设备开发理论与实战 (齐耀龙) (z-library.sk, 1lib.sk, z-lib.sk).pdf` | 有文本对象，字体编码复杂，确认是 OpenHarmony 轻量设备开发教材 | OpenHarmony，阶段 0-4 | 概念补充 |
| `wifi-iot` 工程 | `ws63星闪智能家居套件/04-参考源代码/wifi-iot/` | 根 bundle 版本 4.0.2，app bundle 版本 3.1，`adapted_system_type: ["mini"]`，依赖 `liteos_m` | WS63V100 SDK V102 风格，阶段 1-3 | 实际构建入口 |

### 2.2 WS63 芯片与 sdkv102

| 资料 | 原始路径 | 已确认内容 | 阶段 |
| --- | --- | --- | --- |
| Combo 硬件用户指南 | `00-芯片手册/00.hardware/WS63V100系列 Wi-Fi、BLE和SLE Combo芯片 硬件用户指南_01.pdf` | 已核对表 1-10、1-11 及第 3.3.6 节，见[ADC 和引脚复用](../docs/HARDWARE_BUDGET.md) | 0-5 |
| 软件开发指南 | `00-芯片手册/WS63V100 软件开发指南.pdf`、`01.software/board/WS63V100 软件开发指南_01.pdf` | 软件开发总览类资料，具体 API 待按版本核对 | 0-5 |
| 设备驱动开发指南 | `00-芯片手册/WS63V100 设备驱动 开发指南.pdf`、`01.software/board/WS63V100 设备驱动 开发指南_01.pdf` | 驱动开发主题，GPIO/I2C/ADC/PWM 章节待核实 | 2-4 |
| SDK 环境搭建 | `01.software/board/WS63V100 SDK开发环境搭建 用户指南_01.pdf` | SDK 环境主题，需结合实际 SDK 包复核 | 0 |
| 开发板/快速入门 | `00.hardware/WS63V100 开发板 使用指南_01.pdf`、`01.software/board/WS63V100 快速入门指南_01.pdf` | 开发板使用与快速入门，正文待核实 | 1 |
| 构建文件 | `04-参考源代码/wifi-iot/**/BUILD.gn`、`bundle.json` | `BUILD.gn` 路径含 `device/soc/hisilicon/ws63v100/sdkv102/` | 1-3 |
| 硬件检查表 | `00.hardware/WS63芯片硬件设计checklist_V1.4.xlsx` | PIN、电源、RF、晶体、SCH/PCB 检查项，包含 24/40 MHz、1.8/3.3 V 字段 | 0-2 |

### 2.3 星闪 SLE 通信

| 资料 | 原始路径 | 内容状态 | 参考价值 |
| --- | --- | --- | --- |
| AT 建链流程 | `00-芯片手册/AT指令建链传输数据流程1.1.pdf` | 流程资料，不能当作 `uapi_*` C API | 双端链路验证 |
| AT 命令手册 | `00-芯片手册/WS63V100 AT命令 使用指南.pdf`、`..._01.pdf`、`01.software/board/WS63V100 AT命令 使用指南_01.pdf` | 版本/重复件待核对 | 串口快速验证 |
| 板卡 AT 案例 | `00-芯片手册/document/HH-D01/`、`HH-D02/`、`HH-D03/`、`HH-D120/` | 板卡级手册和案例，板型对应关系待核实 | 板间互联 |
| 星闪认证测试 | `02.only for reference/test report/WS63V100 星闪认证测试指导书_01.pdf` | 文本/图片混合，测试条件待核实 | 互操作测试 |
| Combo 硬件指南 | `00.hardware/WS63V100系列 Wi-Fi、BLE和SLE Combo芯片 硬件用户指南_01.pdf` | 已确认包含 SLE Combo 章节 | 能力和硬件限制 |

实际 C 示例位于外部 `sdkv102/application/samples/bt/sle/`，包括 UUID 和 speed 的 Client/Server。星形连接、Mesh 与 AT 案例需分别核实，连接数以配置和实测为准。

#### BearPi-Pico H3863 官方资料

2026-12-31 核对。下表为 B 级官网正文或图纸证据，照片按 C 级定位。仅 PDF 在本地留存，网页和源码库按链接访问。实物与图纸对应情况见[硬件清单](../docs/HARDWARE_BUDGET.md#bearpi-pico-h3863-reva01)，跨板验收见[双板计划](../docs/SLE_DUAL_BOARD_TEST_PLAN.md)。

| 资料 | 本次核对范围 | 来源 |
| --- | --- | --- |
| 产品页 | WS63（H3863）、标称 4 MB Flash、SLE 1.0、Type-C 和蓝色用户灯 | [产品规格](https://www.bearpi.cn/core_board/bearpi/pico/h3863/) |
| 原理图 PDF | [本地原图](BearPi-Pico-H3863/BearPi-H3863_Pico.pdf) 第 1 页，U2、U3、D4 和排针网络。图中未见 `RevA01` 修订标记 | [官网图纸页](https://www.bearpi.cn/core_board/bearpi/pico/h3863/hardware/原理图.html) · [PDF 原件](https://www.bearpi.cn/pdf/BearPi-H3863_Pico.pdf) |
| 引脚表与点灯示例 | 40 个针位、启动前上拉限制、`BLINKY_PIN=2` 示例 | [Pinout](https://www.bearpi.cn/core_board/bearpi/pico/h3863/hardware/Pinout.html) · [GPIO 点灯](https://www.bearpi.cn/core_board/bearpi/pico/h3863/software/study/1.GPIO点亮LED灯测试.html) |
| 双板示例 | 两块小熊派，`application/samples/products/sle_uart/sle_uart.c`，Server 接收写入，Client 接收通知。HH-D01 互通待测 | [SLE 串口透传](https://www.bearpi.cn/core_board/bearpi/pico/h3863/software/SLE串口透传测试.html) |
| 开发与调试 | 官网指向的源码仓、`ws63-liteos-app` 目标、串口识别及示例日志速率。SDK 版本和镜像布局待核 | [官方仓库](https://gitee.com/bearpi/bearpi-pico_h3863) · [Ubuntu 教程](https://www.bearpi.cn/core_board/bearpi/pico/h3863/software/环境搭建ubuntu.html) · [下载与日志](https://www.bearpi.cn/core_board/bearpi/pico/h3863/software/下载烧录.html) |

本地 `BearPi-H3863_Pico.pdf` 共 1 页，512463 字节，SHA-256 `3444c3e7927ad370e66f9561bd765b501b3deab1501794a1f40d0f235e3d2675`。

2026-12-31 归档官网正文和 119 处配图。每页顶部可返回原文。[本地清单](BearPi-Pico-H3863/资料清单.json) 的 `offline` 记录来源、离线页字节数和 SHA-256，`listing_only` 记录待补指南，`archived` 记录 10 份网盘原件的相对路径、官网文件号、大小、ETag 和本地 SHA-256。逐件核对，字节数与官网一致，MD5 均与对应 ETag 相符。

- 双板先读 [SLE 串口透传](BearPi-Pico-H3863/官方教程/SLE串口透传测试.html)。[一对八](BearPi-Pico-H3863/官方教程/SLE串口1对8透传测试.html) 和 [UDP 网关](BearPi-Pico-H3863/官方教程/SLE网关透传测试.html) 供扩展参考。
- 板级核对用 [Pinout](BearPi-Pico-H3863/官方教程/Pinout.html)、[点灯](BearPi-Pico-H3863/官方教程/1.GPIO点亮LED灯测试.html)、[按键中断](BearPi-Pico-H3863/官方教程/2.GPIO按键中断测试.html) 和 [UART](BearPi-Pico-H3863/官方教程/5.UART数据传输测试.html)。
- **[ADC 教程](BearPi-Pico-H3863/官方教程/4.ADC采样测试.html) 接线冲突**。配置段列 GPIO7–12 对应 ADC0–5，示例选 GPIO7，测试段却写 GPIO02 接 GND 或 V3.3。GPIO02 关联板载 LED，禁止照搬短接步骤。FSR 分压接入前须核对输入限制并实测电压。
- 环境和工具查 [Ubuntu](BearPi-Pico-H3863/官方教程/环境搭建ubuntu.html)、[Windows IDE](BearPi-Pico-H3863/官方教程/环境搭建windows_IDE.html) 和 [下载烧录](BearPi-Pico-H3863/官方教程/下载烧录.html)。

2026-12-31 网盘资料归档情况如下。

- [芯片手册](BearPi-Pico-H3863/芯片手册/) 收录 H3863 DataSheet V1.0、特性开发说明书、API 手册及[参考手册目录](https://www.bearpi.cn/core_board/bearpi/pico/h3863/filebrowser/?path=7923654)中的 BOOT API 和 IO 复用表。FSR 选脚时结合 DataSheet、复用表与板级原理图核对。
- [固件](BearPi-Pico-H3863/固件/) 收录 GFSK 拉距 Server、Client、[使用方法](BearPi-Pico-H3863/固件/使用方法.txt)和 ws63-liteos-app_load_only.fwpkg。按说明，拉距双端蓝灯闪烁表示已连接且各自收到对端数据，任一端停闪表示断连。该判据仅适用于这对拉距固件。跨板型互通及 load_only 出厂恢复用途待核实。[官网目录](https://www.bearpi.cn/core_board/bearpi/pico/h3863/filebrowser/?path=7907804)
- [硬件资料](BearPi-Pico-H3863/硬件资料/) 收录 BearPi-Pico_H3863 封装 RAR，供 PCB 设计参考。[官网目录](https://www.bearpi.cn/core_board/bearpi/pico/h3863/filebrowser/?path=7036650)
- [开发指南](https://www.bearpi.cn/core_board/bearpi/pico/h3863/filebrowser/?path=7923639) 的十份 PDF 待补。[套件目录](ws63星闪智能家居套件/00-芯片手册/01.software/board/) 有同主题 PDF，逐项比对字节数均不同，版本关系待核。

### 2.4 ADC 与传感器

| 资料 | 原始路径 | 已确认内容 |
| --- | --- | --- |
| ADC 课件 | `课件/6.1 通过ADC获取模拟传感器的数据-3.pptx` | ADC 读取模拟量；示例数值不能替代 WS63 规格 |
| LDR 数据手册 | `02-数据手册/HiSpark_WiFi_IoT_CL_VER.A/光敏电阻GL5537-2_2017-08-10.PDF` | 第 3 页也列 GL5537-1，DCL 图示 R12 为 -1，实装型号待核 |
| AS312 PIR | `02-数据手册/HiSpark_WiFi_IoT_CL_VER.A/人体红外传感器AS312_2020-04-26.PDF` | PIR 资料，不能单独证明有人/无人 |
| AHT20 | `02-数据手册/HiSpark_WiFi_IoT_EM_VER.A/C503357_AHT20_温湿度传感器2020-04-07.PDF`、`04-参考源代码/.../aht20/` | 地址 `0x38`、触发 `0xAC`、至少 75 ms、忙状态处理 |
| MQ-2 | `02-数据手册/HiSpark_WiFi_IoT_EM_VER.A/可燃气体传感器MQ-2_2018-05-02.PDF` | 气体传感器资料，首版座位状态非必需 |
| LDR 源码 | `04-参考源代码/wifi-iot/library/sensor/ldr/` | ADC channel 2、`uapi_adc_init`、上电、自动扫描、callback 求均值 |

FSR、PIR、光敏电阻只能提供载荷、运动或光照信号。座位状态需要多条件、时间窗口和不确定状态。ADC 分压必须先按实际 WS63 输入范围和原理图核对。

### 2.5 定时器、互斥锁、信号量、消息队列

| 主题 | PPTX | 样例源码 | 已确认 API/内容 |
| --- | --- | --- | --- |
| 定时器 | `课件/4.4 定时器管理.pptx` | 无独立 C 样例 | `osTimerNew/Start/Stop/Delete`，一次性/周期性，回调不是线程 |
| 互斥锁 | `课件/4.5 互斥锁管理.pptx` | `课件/样例源码/mutex.c` | `osMutexNew/Acquire/Release/GetOwner` |
| 信号量 | `课件/4.6 信号量管理.pptx` | `semp.c`、`semp_basic.c` | 生产者消费者和有限资源计数信号量 |
| 消息队列 | `课件/4.7 消息队列管理.pptx` | `message.c` | FIFO、`osMessageQueueNew/Put/Get`、容量、消息大小和计数 |

### 2.6 GPIO、I2C、NFC、OLED

| 资料 | 路径 | 已确认内容 |
| --- | --- | --- |
| GPIO/PWM 课件 | `课件/5.1*`、`5.2*`、`5.3*` | GPIO 输出、输入、轮询、中断、PWM；主体是 Hi3861/Pegasus 语境 |
| WS63 GPIO/灯 | `04-参考源代码/wifi-iot/library/sensor/light/` | `uapi_gpio_*`，GPIO pin 11 |
| WS63 蜂鸣器 | `04-参考源代码/wifi-iot/library/sensor/buzzer/` | `uapi_pwm_*`，pin 9、channel 1 |
| WS63 I2C | `04-参考源代码/wifi-iot/library/easy_tool/easy_i2c/` | GPIO15/16、I2C bus 1、100000、`uapi_i2c_master_*` |
| WS63 OLED | `04-参考源代码/wifi-iot/library/third_party/oled_ssd1306/` | `Oled*`，I2C1、`0x3C`、GPIO15/16 |
| 旧实验 OLED/I2C | `03-实验手册/实验附件/easy_tool/`、`third_party/oled_ssd1306/` | `IoTI2c*`、`IoSetFunc`、`IOT_IO_NAME_GPIO_15/16`、`0x3C` |
| NFC | `01-电路原理图/HiSpark_WiFi_IoT_NFC_VER.A.pdf`、`02-数据手册/HiSpark_WiFi_IoT_NFC_VER.A/` | FM11NC08 资料和原理图，驱动接口待核实 |

课程的 `IoTI2c*`、`hi_i2c_*`、旧 HAL 和 WS63 V102 `uapi_*` 不能直接混用。I2C 的 `0x78`（课件常见的 8-bit 写地址）与 `0x3C`（源码常见的 7-bit 地址）必须按驱动约定统一。

### 2.7 开发板硬件及引脚定义

| 资料 | 路径 | 参考价值 |
| --- | --- | --- |
| WS63 硬件/开发板指南 | `00-芯片手册/00.hardware/` | 核对芯片能力、供电和板卡使用，关键引脚需看原理图 |
| HiSpark 原理图 | `01-电路原理图/` | DCL、EM、NFC、OLED、SSL 接口、电源和引脚 |
| HH 板卡/模组资料 | `00-芯片手册/document/HH-*` | 多板卡规格、AT 手册和原理图，实际对应关系待核实 |
| 板卡与套件图片 | [开发板图片速查](#开发板图片速查) | 主控、底板、子板、FSR、面包板、装箱清单 |
| 硬件检查表 | `00.hardware/WS63芯片硬件设计checklist_V1.4.xlsx` | PIN、电源、RF、晶体、SCH/PCB 检查字段 |

#### 开发板图片速查

2026-12-31 增补小熊派正背面后，`references/开发板图片/` 共 22 张图。下表的原图链接在存有资料的主工作树中打开。其他工作树可用 `git worktree list` 定位主目录，在主目录的 `references/INDEX.md` 搜索板号或接口名。照片仅限本地识别，电气参数和复用关系查匹配的原理图及[硬件清单](../docs/HARDWARE_BUDGET.md)。

**选灯板时看元件**。座位红黄绿指示用 SSL 的三颗独立灯。文件名含“三色灯板”的是 DCL，板上有一颗 RGB 灯、光敏电阻和人体红外传感器。

| 查找对象 | 本地原图 | 画面定位与关键词 |
| --- | --- | --- |
| WS63 主控 · HiHope HH-D01 | [ws63正.jpg](开发板图片/ws63正.jpg) | 元件面，天线朝上、Type-C 朝下，左下 USER、右下 RST |
| HH-D01 排针 | [ws63背.jpg](开发板图片/ws63背.jpg) | 背面，天线朝上。左排 TXD1、RXD1、GPIO08、GPIO10、VIN、3V3，右排 GPIO02、GPIO07、GPIO13 |
| WS63 主控 · BearPi-Pico H3863 | [BearPi-Pico-H3863正.jpg](开发板图片/BearPi-Pico-H3863正.jpg) | 元件面，PCB 天线朝左、Type-C 朝右，可见 BEARPI、Pico H3863、RST、LED、POW 和两排焊点 |
| 小熊派排针 · RevA01 | [BearPi-Pico-H3863背.jpg](开发板图片/BearPi-Pico-H3863背.jpg) | 排针面，天线朝上、Type-C 朝下，丝印 2024/05/04、No. RevA01。左侧 RXD、TXD、GP14、GP13，右侧 GP00–GP12 |
| SSL 红绿灯板 · VER.A | [红绿灯板正.jpg](开发板图片/红绿灯板正.jpg) | 元件面，D1 红、D2 黄、D3 绿、S1、B1。沿板边查 RED、YELLOW、GREEN、BEEP、SWITCH |
| SSL 红绿灯板排针 | [红绿灯板背.jpg](开发板图片/红绿灯板背.jpg) | 排针朝向观察者，左上 J7、右上 J1。按缺针位和正面丝印核对方向 |
| OLED 显示板 · VER.A | [oled正.jpg](开发板图片/oled正.jpg) | 正面，I2C_OLED、屏模块焊点 GND / VCC / SCL / SDA、S1 和 S2 |
| OLED 排针 | [oled板背.jpg](开发板图片/oled板背.jpg) | 背面左上 J7、右上 J1。J7 靠下顺序为 SDA、SCL、SWITCH、NC，中央另有 I2C 和 SPI 标记 |
| OLED 按键特写 | [oled板 按键及电阻.jpg](开发板图片/oled板%20按键及电阻.jpg) | S1、S2 之间可见 R1、R2、R3 的位置。阻值查 OLED 原理图 |
| DCL 炫彩灯板 · VER.A | [三色灯板正.jpg](开发板图片/三色灯板正.jpg) | 元件面，D4 RGB、R12 光敏电阻（LDR）、U1 人体红外（PIR）、PHO_RES、RED / GREEN / BLUE |
| DCL 炫彩灯板排针 | [三色灯板背.jpg](开发板图片/三色灯板背.jpg) | 左上 J7、右上 J1，核对缺针位和传感器焊点。与 SSL 同样有两排针，先看元件面识别板型 |
| EXB 通用底板全景 | [3863开发板 (2).jpg](开发板图片/3863开发板%20%282%29.jpg) | 正面全板，丝印 HiSpark_WiFi_IoT_EXB_3863_V0，左侧空主控插座、右侧扩展槽。五张 3863 照片均为此类底板 |
| EXB 上排扩展槽 | [3863开发板.jpg](开发板图片/3863开发板.jpg) | 正面局部，NFC、槽位 ① / ②、P07、P08、P10、P11、P15、P16 |
| EXB 底板背面 | [3863开发板 (3).jpg](开发板图片/3863开发板%20%283%29.jpg) | 焊点侧 GPIO、ADC、PWM、UART、I2C、SPI 复用丝印，侧向文字可旋转查看 |
| EXB 主控插座与供电区 | [3863开发板 (4).jpg](开发板图片/3863开发板%20%284%29.jpg) | 近照，双排母座、BAT3.7V、BAT_DETECT、5V_MAN、5V_BAT |
| EXB 下排扩展槽 | [3863开发板 (5).jpg](开发板图片/3863开发板%20%285%29.jpg) | 局部，板号、J8 / J9、JTAG、P02、P09、P13、P14 和电源丝印 |
| FSR402B 长尾 · 用户选型 | [fsr_1.jpg](开发板图片/fsr_1.jpg) | 全貌，圆形感应区、梳形图案、双导线长尾。精确料号与阻值曲线待核 |
| FSR 端子 | [fsr_2.jpg](开发板图片/fsr_2.jpg) | 尾部两根金属插针与压接处特写 |
| 面包板 | [面包版.jpg](开发板图片/面包版.jpg) | 原文件名为“面包版”。A–J 孔位、中央沟槽、两侧红蓝电源轨和中段标记间断，内部通断待测 |
| 套件组合照 | [开发板.jpg](开发板图片/开发板.jpg) | 左主控、中 OLED、右 DCL，底板装配参考。屏幕含个人信息，仅限本地查看 |
| 说明书 · 装箱清单 | [kit-chip-specs-and-box-list.webp](开发板图片/kit-chip-specs-and-box-list.webp) | WS63 芯片参数、系统和星闪能力、装箱清单 |
| 说明书 · 产品概述 | [kit-overview-and-board-specs.webp](开发板图片/kit-overview-and-board-specs.webp) | 套件特性及主板、底板、显示板、NFC、两种灯板和环境监测板的规格摘要 |

核对状态见第 4 节。两张说明书的可读文字属 B 级，实物照按 C 级用于定位，接线、电压、器件参数和运行结果另行核验。

### 2.8 实验案例及完整源码

| 案例 | 完整源码路径 | 关键内容 |
| --- | --- | --- |
| OLED | `04-参考源代码/wifi-iot/app/01_oled_demo/` + `library/third_party/oled_ssd1306/` | SSD1306、I2C1、GPIO15/16、`0x3C` |
| 蜂鸣器 | `app/02_buzzer_demo/` + `library/sensor/buzzer/` | PWM pin 9/channel 1 |
| AHT20 | `app/03_aht20_demo/` + `library/sensor/aht20/` | `0x38`、触发、等待和 busy |
| LDR | `app/04_ldr_demo/` + `library/sensor/ldr/` | ADC channel 2、自动扫描、均值 |
| 灯 | `app/05_light_demo/` + `library/sensor/light/` | GPIO pin 11 |
| RTOS 并发 | `课件/样例源码/message.c`、`mutex.c`、`semp.c`、`semp_basic.c` | CMSIS-RTOS2 队列、互斥锁、信号量 |
| EasyWiFi | `课件/样例源码/easy_wifi/` | STA/AP 封装和 `ConnectToHotspot` 等，非首版 SLE |
| PWM 音乐 | `课件/样例源码/pwm_music.c` | Hi3861/Pegasus API 对照，不是 WS63 V102 示例 |

## 3. 逐文件目录

### 3.1 课程 PPTX

| 文件名称 | 原始路径 | 类型与主要内容 | 芯片/SDK | 阶段与价值 |
| --- | --- | --- | --- | --- |
| 轻量级 OH 开发环境搭建 | `课件/2.2.1【实验1.1-润和板】轻量级OH-开发环境搭建.pptx` | PPTX，37 页；VMware、Ubuntu、工具链、`hb build` | OpenHarmony 课程 | 阶段 0，复现环境 |
| HelloWorld | `课件/3.1 HelloWorld.pptx` | PPTX，31 页；sample、`BUILD.gn`、烧录串口 | OpenHarmony mini | 阶段 1，最小工程 |
| 轻量系统的编译构建 | `课件/3.2 轻量系统的编译构建.pptx` | PPTX，32 页；GN/Ninja | OpenHarmony | 阶段 0-1，构建诊断 |
| 编译构建系统的使用 | `课件/3.3 编译构建系统的使用.pptx` | PPTX，29 页；组件、`components.json`、`config.json` | OpenHarmony | 阶段 0-1，工程配置 |
| 轻量系统的数据持久化 | `课件/3.4 轻量系统的数据持久化.pptx` | PPTX，25 页；KV、文件操作、CRUD | 课程 API | 阶段 6，本地状态 |
| OpenHarmony 内核简介 | `课件/4.1 OpenHarmony内核简介.pptx` | PPTX，42 页；LiteOS-M/A、Linux | OpenHarmony | 阶段 0-4，系统背景 |
| 线程管理 | `课件/4.2 线程管理.pptx` | PPTX，19 页；线程状态、CMSIS-RTOS2 | CMSIS-RTOS2 | 阶段 4，任务划分 |
| 通用等待功能 | `课件/4.3 通用等待功能.pptx` | PPTX，25 页；Tick、等待、`osDelay` | CMSIS-RTOS2 | 阶段 3-4，周期采集 |
| 定时器管理 | `课件/4.4 定时器管理.pptx` | PPTX，20 页；`osTimer*`、一次性/周期性回调 | CMSIS-RTOS2 | 阶段 4，超时机制 |
| 互斥锁管理 | `课件/4.5 互斥锁管理.pptx` | PPTX，27 页；`osMutex*` | CMSIS-RTOS2 | 阶段 4，共享资源 |
| 信号量管理 | `课件/4.6 信号量管理.pptx` | PPTX，27 页；计数信号量 | CMSIS-RTOS2 | 阶段 4，同步 |
| 消息队列管理 | `课件/4.7 消息队列管理.pptx` | PPTX，16 页；FIFO、`osMessageQueue*` | CMSIS-RTOS2 | 阶段 4-6，事件传递 |
| GPIO 输出电平 | `课件/5.1 GPIO输出电平.pptx` | PPTX，30 页；GPIO 输出 | Hi3861/Pegasus 语境 | 阶段 2，概念参考 |
| GPIO 按键输入-1 | `课件/5.2 GPIO按键输入-1.pptx` | PPTX，15 页；输入/轮询 | Hi3861/Pegasus 语境 | 阶段 2，输入事件 |
| GPIO 按键输入-2 | `课件/5.2 GPIO按键输入-2.pptx` | PPTX，15 页；输入/中断 | Hi3861/Pegasus 语境 | 阶段 2，中断事件 |
| PWM 输出方波-1 | `课件/5.3 PWM输出方波-1.pptx` | PPTX，24 页；PWM 基础 | Hi3861/Pegasus 语境 | 阶段 2，概念参考 |
| PWM 输出方波-2 | `课件/5.3 PWM输出方波-2.pptx` | PPTX，20 页；PWM 实验 | Hi3861/Pegasus 语境 | 阶段 2，蜂鸣器 |
| PWM 输出方波-3 | `课件/5.3 PWM输出方波-3.pptx` | PPTX，16 页；PWM 实验 | Hi3861/Pegasus 语境 | 阶段 2，API 对照 |
| 通过 ADC 获取模拟传感器数据 | `课件/6.1 通过ADC获取模拟传感器的数据-3.pptx` | PPTX，13 页；ADC 采集模拟量 | 课程板卡 | 阶段 3，流程参考 |
| I2C 获取数字温湿度数据 | `课件/6.3 通过I2C获取数字温湿度传感器的数据-1.pptx` | PPTX，31 页；AHT20、`0x38`、`IoTI2c*`/`hi_i2c_*` | 旧 HAL/Hi3861 语境 | 阶段 2-3，移植参考 |
| I2C 驱动 OLED | `课件/7.1 I2C驱动OLED显示屏-1.pptx` | PPTX，32 页；SSD1306、页寻址、`0x78` 8-bit 表达 | 课程板卡 | 阶段 2，显示流程 |
| Wi-Fi 基本概念 | `课件/8.1 WiFi 基本概念.pptx` | PPTX，24 页；Wi-Fi 基础 | 课程资料 | 可选，背景知识 |
| Wi-Fi STA 模式编程-1 | `课件/8.2 WiFi STA模式编程-1.pptx` | PPTX，18 页；STA 流程 | 课程 API | 可选，网络调试 |
| Wi-Fi STA 模式编程-2 | `课件/8.2 WiFi STA模式编程-2.pptx` | PPTX，16 页；STA 编程 | 课程 API | 可选，网络调试 |
| Wi-Fi AP 模式编程 | `课件/8.3 WiFi AP模式编程.pptx` | PPTX，18 页；AP 流程 | 课程 API | 可选，网络调试 |
| EasyWiFi 模块 | `课件/8.4 EasyWiFi模块.pptx` | PPTX，18 页；Wi-Fi 封装 | 课程 API | 可选，非首版必需 |

### 3.2 WS63 手册逐文件记录

下表覆盖 `00-芯片手册` 中可识别的 PDF。除明确写出“已解析”的条目外，当前只确认文件和主题，正文需进一步核实。

本节表格中的路径均省略共同前缀 `references/ws63星闪智能家居套件/00-芯片手册/`，与前文的完整原始路径一一对应。

| 原始路径 | 类型 | 主要内容 | 芯片/版本 | 阶段 |
| --- | --- | --- | --- | --- |
| `00.hardware/WS63EV100 雷达模组板 使用指南_01.pdf` | PDF | 雷达模组板使用，正文待核实 | WS63EV100 | 0-3 |
| `00.hardware/WS63V100 单板硬件关键器件选型指导_01.pdf` | PDF | 单板器件选型，正文待核实 | WS63V100 | 0-2 |
| `00.hardware/WS63V100 开发板 使用指南_01.pdf` | PDF | 开发板使用，正文待核实 | WS63V100 | 1-2 |
| `00.hardware/WS63V100系列 Wi-Fi、BLE和SLE Combo芯片 硬件用户指南_01.pdf` | PDF | **已解析** WS63V100、Wi-Fi、BLE、SLE Combo 章节 | WS63V100 | 0-5 |
| `00.hardware/WS63V100系列 射频测试 用户指南_01.pdf` | PDF | 射频测试，正文待核实 | WS63V100 | 测试 |
| `00.hardware/WS63V100系列 开发板功耗测试 用户指南_01.pdf` | PDF | 功耗测试，正文待核实 | WS63V100 | 测试 |
| `01.software/board/WS63V100 AT命令 使用指南_01.pdf` | PDF | AT 命令，正文待核实 | WS63V100 | 1、5 |
| `01.software/board/WS63V100 BOOT API开发参考_01.pdf` | PDF | BOOT API，正文待核实 | WS63V100 | 0-1 |
| `01.software/board/WS63V100 Boot移植应用 开发指南_01.pdf` | PDF | Boot 移植，正文待核实 | WS63V100 | 0-1 |
| `01.software/board/WS63V100 CJSON 开发指南_01.pdf` | PDF | CJSON，正文待核实 | WS63V100 | 5-6 |
| `01.software/board/WS63V100 COAP 开发指南_01.pdf` | PDF | CoAP，正文待核实 | WS63V100 | 可选 |
| `01.software/board/WS63V100 EFUSE 使用指南_01.pdf` | PDF | EFUSE，正文待核实 | WS63V100 | 0-1 |
| `01.software/board/WS63V100 FOTA 开发指南_01.pdf` | PDF | FOTA，正文待核实 | WS63V100 | 后续 |
| `01.software/board/WS63V100 HTTP 开发指南_01.pdf` | PDF | HTTP，正文待核实 | WS63V100 | 可选 |
| `01.software/board/WS63V100 HiLink编译 使用指南_01.pdf` | PDF | HiLink 编译，正文待核实 | WS63V100 | 可选 |
| `01.software/board/WS63V100 MQTT 开发指南_00B01.pdf` | PDF | MQTT 旧版本，正文待核实 | WS63V100 | 可选 |
| `01.software/board/WS63V100 MQTT 开发指南_01.pdf` | PDF | MQTT，正文待核实 | WS63V100 | 可选 |
| `01.software/board/WS63V100 NV存储 用户指南_00B01.pdf` | PDF | NV 存储旧版本，正文待核实 | WS63V100 | 6 |
| `01.software/board/WS63V100 NV存储 用户指南_01.pdf` | PDF | NV 存储，正文待核实 | WS63V100 | 6 |
| `01.software/board/WS63V100 Open Source Software Notice.pdf` | PDF | 开源软件声明，正文待核实 | WS63V100 | 溯源 |
| `01.software/board/WS63V100 SDK开发环境搭建 用户指南_01.pdf` | PDF | SDK 环境，正文待核实 | WS63V100 | 0 |
| `01.software/board/WS63V100 TLS&DTLS 开发指南_01.pdf` | PDF | TLS/DTLS，正文待核实 | WS63V100 | 可选 |
| `01.software/board/WS63V100 lwIP 开发指南_01.pdf` | PDF | lwIP，正文待核实 | WS63V100 | 可选 |
| `01.software/board/WS63V100 二次开发网络安全 注意事项_01.pdf` | PDF | 网络安全注意事项，正文待核实 | WS63V100 | 可选 |
| `01.software/board/WS63V100 产线工装 用户指南_01.pdf` | PDF | 产线工装，正文待核实 | WS63V100 | 烧录 |
| `01.software/board/WS63V100 安全软件 开发指南_01.pdf` | PDF | 安全软件，正文待核实 | WS63V100 | 后续 |
| `01.software/board/WS63V100 常见问题FAQ_00B01.pdf` | PDF | FAQ，正文待核实 | WS63V100 | 诊断 |
| `01.software/board/WS63V100 快速入门指南_01.pdf` | PDF | 快速入门，正文待核实 | WS63V100 | 1 |
| `01.software/board/WS63V100 文件系统 使用指南_01.pdf` | PDF | 文件系统，正文待核实 | WS63V100 | 6 |
| `01.software/board/WS63V100 特性开发说明书_01.pdf` | PDF | 特性开发，正文待核实 | WS63V100 | 0-5 |
| `01.software/board/WS63V100 第三方软件 移植指南_01.pdf` | PDF | 第三方移植，正文待核实 | WS63V100 | 后续 |
| `01.software/board/WS63V100 设备驱动 开发指南_01.pdf` | PDF | 第 6.4 节 ADC 参考范围及 IO 供电限制已核对 | WS63V100 | 2-4 |
| `01.software/board/WS63V100 软件开发指南_01.pdf` | PDF | 软件开发总览，正文待核实 | WS63V100 | 0-5 |
| `01.software/board/WS63V100 雷达快速入门指南_01.pdf` | PDF | 雷达快速入门，正文待核实 | WS63V100 | 可选 |
| `01.software/board/WS63V100 鸿蒙XTS认证 指导书_01.pdf` | PDF | XTS 认证，正文待核实 | WS63V100/OpenHarmony | 测试 |
| `01.software/test/WS63V100 单板冒烟 测试指南_01.pdf` | PDF | 单板冒烟测试，正文待核实 | WS63V100 | 1、测试 |
| `01.software/tools/WS63V100 BurnTool工具 使用指南_01.pdf` | PDF | 已核对 1.1、1.3、2.3 节，见[烧录准备](../docs/experiments/002_baseline_flash/FLASH_PREPARATION.md) | WS63V100 | 1 |
| `01.software/tools/WS63V100 DebugKits工具 使用指南_01.pdf` | PDF | DebugKits，正文待核实 | WS63V100 | 1、调试 |
| `01.software/tools/WS63V100 IDE工具 使用指南_01.pdf` | PDF | IDE，正文待核实 | WS63V100 | 0-1 |
| `02.only for reference/hardware/WS63V100系列 射频测试 用户指南_01.pdf` | PDF | 射频参考测试，正文待核实 | WS63V100 | 测试 |
| `02.only for reference/hardware/WS63V100系列 开发板功耗测试 用户指南_01.pdf` | PDF | 功耗参考测试，正文待核实 | WS63V100 | 测试 |
| `02.only for reference/test report/WS63V100 BLE BQB认证测试 指导书_01.pdf` | PDF | BLE 认证，正文待核实 | WS63V100 | 参考 |
| `02.only for reference/test report/WS63V100 WFA认证测试指导书_01.pdf` | PDF | Wi-Fi 认证，正文待核实 | WS63V100 | 参考 |
| `02.only for reference/test report/WS63V100 星闪认证测试指导书_01.pdf` | PDF | 星闪认证，正文待核实 | WS63V100 | 参考/测试 |
| `AT指令建链传输数据流程1.1.pdf` | PDF | AT 建链传输流程，正文部分可读 | WS63V100 | 1、5 |
| `WS63V100 AT命令 使用指南.pdf` | PDF | AT 命令，正文待核实 | WS63V100 | 1、5 |
| `WS63V100 AT命令 使用指南_01.pdf` | PDF | AT 命令，重复/修订关系待核对 | WS63V100 | 1、5 |
| `WS63V100 开发板 使用指南.pdf` | PDF | 开发板使用，正文待核实 | WS63V100 | 1 |
| `WS63V100 设备驱动 开发指南.pdf` | PDF | 驱动指南，正文待核实 | WS63V100 | 2-4 |
| `WS63V100 软件开发指南.pdf` | PDF | 软件开发指南，正文待核实 | WS63V100 | 0-5 |
| `WS63V100系列 Wi-Fi、BLE和SLE Combo芯片 硬件用户指南.pdf` | PDF | **已解析** WS63V100 和 Combo 章节 | WS63V100 | 0-5 |

### 3.3 HH 板卡、模组和原理图 PDF

`00-芯片手册/document/` 下的文件全部保留原路径。下列清单记录每个文件，正文和具体板型对应关系待进一步核实。

```text
HH-D01/HH-D01 AT命令使用案例.pdf
HH-D01/HH-D01 开发板原理图.pdf
HH-D01/HH-D01 星闪开发板产品说明书-20241212-V02.pdf
HH-D01/HH-D01 星闪开发板使用说明书-20240715.pdf
HH-D01/HH-D01 星闪开发板规格说明书-20241212-V03.pdf
HH-D01/HH-D01 板载三色灯规格说明书.PDF
HH-D02/HH-D02 AT命令使用案例.pdf
HH-D02/HH-D02 开发板使用手册-V1.2.pdf
HH-D02/HH-D02 星闪开发板产品说明书-20241212-V02.pdf
HH-D02/HH-D02 星闪开发板规格说明书-20241212-V03.pdf
HH-D02/HH-D02 板载三色灯规格说明书.PDF
HH-D02/HH-D02开发板原理图.pdf
HH-D03/HH-D03 AT手册.pdf
HH-D03/HH-D03 原理图_V01.pdf
HH-D03/HH-D03 星闪开发板规格说明书-20250414-V02.pdf
HH-D101/HH-D101 星闪开发板规格说明书-20250415-V03.pdf
HH-D120/HH-D120 AT手册.pdf
HH-D120/HH-D120 原理图_V01.pdf
HH-D120/HH-D120 星闪开发板规格说明书-20250415-V03.pdf
HH-K01/原理图/HH-D02_V03.pdf
HH-K01/原理图/HiSpark_WiFi_IoT_EM_VER.A.pdf
HH-K01/原理图/HiSpark_WiFi_IoT_EXB_VER.A.pdf
HH-K01/原理图/HiSpark_WiFi_IoT_OLED_VER.A.pdf
HH-K01/原理图/HiSpark_WiFi_IoT_SSL_VER.A.pdf
HH-K01/星闪派物联网开发套件使用说明书_V1.1.pdf
HH-K01/星闪派物联网开发套件规格说明书_20240816_V1.1.pdf
HH-K101/HH-K101 星闪开发套件规格说明书-20250414-V01.pdf
HH-M01/HH-M01 星闪模组产品说明书-20241212-V03.pdf
HH-M01/HH-M01 星闪模组规格说明书-20241212-V03.pdf
HH-M02/HH-M02 星闪模组产品说明书-20241212-V02.pdf
HH-M02/HH-M02 星闪模组规格说明书-20241212-V03.pdf
HH-M03/HH-M03 模组规格说明书-20241111.pdf
HH-M120/HH-M120 星闪模组规格说明书-20250415-V03.pdf
```

这些文件的共同记录字段为：资料类型为 PDF 原理图/规格书/AT 手册，芯片或板卡版本以文件名显示为 HH-* / WS63V100，主要内容和引脚仍待逐文件正文或图纸核实。适合阶段 0-2 的板卡确认、阶段 5 的 AT/SLE 验证。

### 3.4 实验手册和实验附件

| 文件名称 | 原始路径 | 类型 | 主要内容 | 芯片/SDK | 阶段/价值 |
| --- | --- | --- | --- | --- | --- |
| 星闪 v102 环境搭建 | `03-实验手册/00-星闪v102环境搭建(oh_sdk_20250508).pdf` | 扫描 PDF | 需 OCR，标题显示 `oh_sdk_20250508` | WS63 V102（标题证据） | 0，环境 |
| 星闪固件烧录 | `03-实验手册/01-星闪固件烧录.pdf` | 扫描 PDF | 需 OCR | WS63，待核实 | 1，烧录 |
| OLED 屏幕实验 | `03-实验手册/02-oled屏幕实验.pdf` | 扫描 PDF | 需 OCR，附件含旧 OLED/I2C 源码 | WS63 语境待核实 | 2，显示 |
| buzzer 蜂鸣器实验 | `03-实验手册/03-buzzer蜂鸣器实验.pdf` | 扫描 PDF | 需 OCR | WS63，待核实 | 2，PWM |
| AHT20 温湿度传感器实验 | `03-实验手册/04-aht20温湿度传感器实验.pdf` | 扫描 PDF | 需 OCR | WS63，待核实 | 3，I2C |
| LDR 光敏电阻实验 | `03-实验手册/05-ldr光明电阻实验.pdf` | PDF | 已提取文本，PDF 第 4 页 pin 9、ADC2 | WS63 套件示例 | 3，ADC |
| 红绿灯板实验 | `03-实验手册/06-红绿灯板实验.pdf` | 扫描 PDF | 需 OCR | WS63，待核实 | 2，GPIO |
| `easy_i2c` 实验附件 | `03-实验手册/实验附件/easy_tool/easy_i2c/` | C/H/BUILD.gn | `IoTI2cInit/Write/Read`、`IoSetFunc` | 旧 OpenHarmony HAL | 2，移植对照 |
| `oled_ssd1306` 实验附件 | `03-实验手册/实验附件/third_party/oled_ssd1306/` | C/H/BUILD.gn | SSD1306、旧 HAL、`0x3C` | 旧 HAL | 2，移植对照 |

### 3.5 WS63 参考源码和构建文件

`04-参考源代码/wifi-iot` 是完整保留的工程目录。源码中确认 `BUILD.gn` 路径含 `device/soc/hisilicon/ws63v100/sdkv102/`，`bundle.json` 根版本为 4.0.2，app 版本为 3.1，依赖 `liteos_m`。

| 原始目录 | 文件 | 类型 | 主要内容 | SDK/阶段 |
| --- | --- | --- | --- | --- |
| `app/01_oled_demo/` | `BUILD.gn`、`demo.c` | GN/C | OLED demo 入口和目标 | WS63 V102 风格，2 |
| `app/02_buzzer_demo/` | `BUILD.gn`、`demo.c` | GN/C | 蜂鸣器 demo 入口 | WS63 V102 风格，2 |
| `app/03_aht20_demo/` | `BUILD.gn`、`demo.c` | GN/C | AHT20 demo 入口 | WS63 V102 风格，3 |
| `app/04_ldr_demo/` | `BUILD.gn`、`demo.c` | GN/C | LDR demo 入口 | WS63 V102 风格，3 |
| `app/05_light_demo/` | `BUILD.gn`、`demo.c` | GN/C | GPIO 灯 demo 入口 | WS63 V102 风格，2 |
| `app/` | `BUILD.gn`、`bundle.json` | GN/JSON | app 聚合目标和 bundle | OpenHarmony mini，1 |
| `library/easy_tool/easy_i2c/` | `BUILD.gn`、`easy_i2c.c/h` | GN/C/H | GPIO15/16、I2C1、100000、`uapi_i2c_master_*` | WS63 V102 风格，2-3 |
| `library/sensor/aht20/` | `BUILD.gn`、`aht20.c/h` | GN/C/H | `0x38`、`0xAC`、75 ms、忙状态 | WS63 V102 风格，3 |
| `library/sensor/buzzer/` | `BUILD.gn`、`buzzer.c/h` | GN/C/H | PWM pin 9/channel 1 | WS63 V102 风格，2 |
| `library/sensor/ldr/` | `BUILD.gn`、`ldr.c/h` | GN/C/H | ADC channel 2、自动扫描、均值 callback | WS63 V102 风格，3 |
| `library/sensor/light/` | `BUILD.gn`、`light.c/h` | GN/C/H | GPIO pin 11 | WS63 V102 风格，2 |
| `library/third_party/oled_ssd1306/` | `BUILD.gn`、`hal_iot_gpio_ex.c`、`iot_gpio_ex.h`、`oled_fonts.h`、`oled_ssd1306.c/h` | GN/C/H | SSD1306、`Oled*`、I2C1、`0x3C` | WS63 V102 风格，2 |
| 工程根目录 | `BUILD.gn`、`bundle.json`、`README.md`、`README_zh.md`、`LICENSE`、`OAT.xml` | 构建/JSON/文本/XML | 工程入口、版本、许可证、元数据 | OpenHarmony，0-1 |

### 3.6 课程样例源码

| 文件/目录 | 类型 | 主要内容 | 适配判断 |
| --- | --- | --- | --- |
| `课件/样例源码/message.c` | C | `osMessageQueueNew/Put/Get`、容量、消息大小、计数、剩余空间 | CMSIS-RTOS2 概念样例，先核对 WS63 头文件 |
| `课件/样例源码/mutex.c` | C | `osMutexNew/Acquire/Release/GetOwner` | CMSIS-RTOS2 概念样例 |
| `课件/样例源码/semp.c` | C | `empty_id`/`filled_id` 生产者消费者 | CMSIS-RTOS2 概念样例 |
| `课件/样例源码/semp_basic.c` | C | 有限机器/工人计数信号量 | CMSIS-RTOS2 概念样例 |
| `课件/样例源码/pwm_music.c` | C | `iot_gpio.h`、`hi_io.h`、`hi_pwm.h` | Pegasus/Hi3861，不能直接当 WS63 V102 |
| `课件/样例源码/easy_wifi/` | C/H/BUILD.gn/MD | `ConnectToHotspot`、`DisconnectWithHotspot`、`StartHotspot`、`StopHotspot`、`WifiDeviceConfig`、`HotspotConfig` | OpenHarmony Wi-Fi Lite，首版 SLE 不依赖 |

### 3.7 数据手册、原理图、图片和其他技术文件

板卡照片与说明书图片逐项列在[开发板图片速查](#开发板图片速查)。

| 原始路径 | 类型 | 主要内容 | 芯片/版本 | 阶段 |
| --- | --- | --- | --- | --- |
| `01-电路原理图/HiSpark_WiFi_IoT_DCL_VER.A.pdf` | 原理图 PDF | 第 1 页 PHO_RES 取 Q4 集电极，R11 上拉到 3V3。与 HH-K01 表 2-13 排针编号相反，见[硬件核对](../docs/HARDWARE_BUDGET.md) | HiSpark 套件 | 0-3 |
| `01-电路原理图/HiSpark_WiFi_IoT_EM_VER.A.pdf` | 原理图 PDF | EM 板电路，关键引脚待人工核对 | HiSpark 套件 | 0-3 |
| `01-电路原理图/HiSpark_WiFi_IoT_NFC_VER.A.pdf` | 原理图 PDF | U1 标注 FM11NC08I，实物引脚及拨码待核对 | HiSpark 套件 | 2-5 |
| `01-电路原理图/HiSpark_WiFi_IoT_OLED_VER.A.pdf` | 原理图 PDF | S1、S2 通过电阻网络共用 `SWITCH`，实物映射见[硬件核对](../docs/HARDWARE_BUDGET.md) | HiSpark 套件 | 2 |
| `01-电路原理图/HiSpark_WiFi_IoT_SSL_VER.A.pdf` | 原理图 PDF | 红黄绿灯 D1–D3、蜂鸣器 B1 和按键 S1，见[SSL 正背面](#开发板图片速查) | HiSpark 套件 | 0-3 |
| `02-数据手册/HiSpark_WiFi_IoT_CL_VER.A/人体红外传感器AS312_2020-04-26.PDF` | 数据手册 | AS312 PIR 参数，文本/图片混合 | AS312 | 3 |
| `02-数据手册/HiSpark_WiFi_IoT_CL_VER.A/光敏电阻GL5537-2_2017-08-10.PDF` | 数据手册 | GL5537-2 参数，文本/图片混合 | GL5537-2 | 3 |
| `02-数据手册/HiSpark_WiFi_IoT_EM_VER.A/C503357_AHT20_温湿度传感器2020-04-07.PDF` | 数据手册 | AHT20 参数，文本/图片混合 | AHT20 | 3 |
| `02-数据手册/HiSpark_WiFi_IoT_EM_VER.A/可燃气体传感器MQ-2_2018-05-02.PDF` | 数据手册 | MQ-2 参数，文本/图片混合 | MQ-2 | 可选 |
| `02-数据手册/HiSpark_WiFi_IoT_NFC_VER.A/FM11NC08_datasheet.pdf` | 数据手册 | 已核对第 8、23、25 页的通道角色、CSN 与默认地址，见[资料指南](../docs/REFERENCE_GUIDE.md) | FM11NC08 | 2-5 |
| `02-数据手册/HiSpark_WiFi_IoT_NFC_VER.A/NFC_FM11NC08I_2018-02-07.PDF` | 数据手册 | FM11NC08I，正文待核对 | FM11NC08I | 2-5 |
| `02-数据手册/HiSpark_WiFi_IoT_OLED_VER.A/SSD1306.pdf` | 数据手册 | SSD1306 控制器资料 | SSD1306 | 2 |
| `02-数据手册/HiSpark_WiFi_IoT_OLED_VER.A/c/` | C/H | `main.c`、`oled.c/h`、字模文件 | 旧 OLED API，版本待核实 | 2 |
| `02-数据手册/HiSpark_WiFi_IoT_OLED_VER.A/原理图/接口原理图.pdf.pdf` | 原理图 PDF | OLED 接口，待人工核对 | OLED 模块 | 2 |
| `02-数据手册/HiSpark_WiFi_IoT_OLED_VER.A/原理图/金马鼎0.96白色30Pin.pdf` | 规格/原理图 PDF | OLED 模块，待人工核对 | OLED 模块 | 2 |
| `00.hardware/WS63芯片硬件设计checklist_V1.4.xlsx` | XLSX | PIN、电源、RF、晶体和 SCH/PCB 检查项 | WS63 | 0-2 |
| `01.software/ws63-Document-Cn.chm` | CHM | Windows HTML Help 离线入口，未解包 | WS63 | 0-5 |
| `00.hardware/WS63硬件模组参考设计.rar` | RAR | RAR v5，未解包 | WS63 | 0-2 |

### 3.8 固件、烧录工具和日志

| 原始路径 | 类型 | 主要内容 | 参考价值和限制 |
| --- | --- | --- | --- |
| `05-测试固件/01_oled_demo-2026-2-4.fwpkg` | 固件包 | OLED 测试固件 | 可供后续实际烧录，不能替代源码审查 |
| `05-测试固件/02_buzzer_demo-2026-2-4.fwpkg` | 固件包 | 蜂鸣器测试固件 | 同上 |
| `05-测试固件/03_aht20_demo-2026-2-4.fwpkg` | 固件包 | AHT20 测试固件 | 同上 |
| `05-测试固件/04_ldr_demo-2026-2-4.fwpkg` | 固件包 | LDR 测试固件 | 同上 |
| `05-测试固件/05_light_demo.fwpkg` | 固件包 | 灯测试固件 | 同上 |
| `05-测试固件/星闪固件烧录说明.doc` | DOC | WPS 文档，8 页；确认含烧录说明文本 | 需兼容办公软件复核页面 |
| `06-工具包/BurnTool_5.0.39/BurnTool/BurnTool.exe` | EXE | BurnTool 5.0.39 | 当前 Linux 环境未运行 |
| `06-工具包/BurnTool_5.0.39/BurnTool/configure/` | INI/JLinkScript | 芯片类型、J-Link、烧录参数；WS63 配置含 `CurrentChipTypeId=13` | 具体字段含义需工具版本核实 |
| `06-工具包/BurnTool_5.0.39/BurnTool/log.txt`、`optLog/*.txt` | TXT | 历史日志，出现 COM4/COM6、成功和失败 17 | 仅历史记录，不能当作当前测试通过证据 |
| `06-工具包/BurnTool_5.0.39/BurnTool/*.dll` | DLL | Qt、USB、SSL 等运行库 | 工具依赖，不是源码 |

## 4. OCR、待核实和证据等级

### 待提取或 OCR 核对的 6 份实验 PDF

```text
03-实验手册/00-星闪v102环境搭建(oh_sdk_20250508).pdf
03-实验手册/01-星闪固件烧录.pdf
03-实验手册/02-oled屏幕实验.pdf
03-实验手册/03-buzzer蜂鸣器实验.pdf
03-实验手册/04-aht20温湿度传感器实验.pdf
03-实验手册/06-红绿灯板实验.pdf
```

这些 PDF 带 `/Encrypt` 且包含大量图片对象，不能把标题或 OCR 前的猜测写成已验证 API、引脚或版本。OCR 结果应放在独立目录，不覆盖原 PDF。

其他待核实项包括：`ws63-Document-Cn.chm` 尚未解包，`WS63硬件模组参考设计.rar` 尚未解包，原理图和板卡手册中的关键引脚尚未逐图人工核对，`.doc` 尚未用兼容办公软件逐页复核。

| 等级 | 定义 | 例子 |
| --- | --- | --- |
| A | 已读取源码/构建字段 | `uapi_i2c_master_*`、GPIO15/16、AHT20 `0x38`、bundle 版本 |
| B | 已从正文读取 | PPTX 的 `osTimer*`、`osMutex*`、`osMessageQueue*`，Combo PDF 章节 |
| C | 文件存在和主题已确认，照片可用于外观定位 | 板卡实物照、待核对正文的规格书和数据手册 |
| D | 元数据/历史记录 | `.DS_Store`、`.WeDrive`、BurnTool 日志 |

C/D 级资料在正文核实前不得用于确定寄存器、电压范围、SLE 连接数、引脚复用、API 返回值或测试结论。

## 5. 原始文件保留说明

原始资料按本地目录和文件名查找，样例源码和构建文件沿用原目录结构。盘点包含同步元数据。公开仓库只跟踪 `references/INDEX.md`，照片、厂商和课程原件保存在本地。
