# 官方 API 与实验示例对应关系

这份表用于从课程资料迁移到 WS63V100 SDK V102 风格工程。路径均相对于仓库根目录。`适配风险` 描述资料之间的 API 代际或芯片差异，不能省略编译和上板验证。

## API 映射表

| 能力 | API/符号 | 已读取示例 | 芯片/SDK 证据 | 阶段 | 适配风险 |
| --- | --- | --- | --- | --- | --- |
| 构建 | `hb build`、GN/Ninja、`BUILD.gn`、`bundle.json` | `课件/3.1`、`3.2`、`3.3`；`04-参考源代码/wifi-iot/` | WS63 工程 `BUILD.gn` 路径含 `device/soc/hisilicon/ws63v100/sdkv102/`，依赖 `liteos_m` | 0-1 | 课程目标名和产品配置不是 WS63 工程模板 |
| 烧录 | BurnTool、`.fwpkg` | `05-测试固件/*.fwpkg`、`星闪固件烧录说明.doc`、`06-工具包/BurnTool_5.0.39/` | 工具含 WS63 配置，`config_chip_type_ws63.ini` 含 `CurrentChipTypeId=13` | 1 | Linux 环境未运行 Windows 工具，历史日志不是本次证据 |
| GPIO 输出 | `uapi_gpio_*` | `library/sensor/light/light.c`、`app/05_light_demo/` | 源码使用 GPIO pin 11 | 2 | pin 只对示例板/工程有效，需核对原理图和 pin mux |
| GPIO 输入 | 课程 GPIO API | `课件/5.2 GPIO按键输入-1/2.pptx` | Hi3861/Pegasus 课程语境 | 2 | 不能直接替换为 WS63 `uapi_gpio_*`，中断参数需重查 |
| PWM | `uapi_pwm_*` | `library/sensor/buzzer/buzzer.c`、`app/02_buzzer_demo/` | PWM pin 9、channel 1 | 2 | 频率、占空比、pin mux 和有效电平需实测 |
| PWM 课程示例 | `hi_pwm.h`、`hi_io.h`、`iot_gpio.h` | `课件/样例源码/pwm_music.c`、`课件/5.3*` | Hi3861/Pegasus 语境 | 2 | 不能当作 WS63 V102 官方示例 |
| I2C 初始化 | `uapi_pin_set_mode`、`uapi_i2c_master_init` | `library/easy_tool/easy_i2c/easy_i2c.c/.h` | I2C bus 1、GPIO15/16、100000 | 2-3 | 参数类型、时钟单位和返回值需按当前头文件核对 |
| I2C 收发 | `uapi_i2c_master_write/read` | `library/easy_tool/easy_i2c/`、OLED/AHT20 实现 | WS63 V102 风格源码 | 2-3 | 与旧 `IoTI2cWrite/Read` 不兼容 |
| 旧 I2C HAL | `IoTI2cInit/Write/Read`、`IoSetFunc` | `03-实验手册/实验附件/easy_tool/easy_i2c/`、`课件/6.3` | 旧 OpenHarmony HAL/课程样例 | 2-3 | 版本和板卡不同，必须通过头文件和编译确认 |
| AHT20 | `0x38`、`0xAC` | `library/sensor/aht20/aht20.c/.h`、`app/03_aht20_demo/` | WS63 源码确认触发、busy、至少 75 ms | 3 | 供电、上拉和地址需核对实物 |
| ADC | `uapi_adc_init`、`uapi_adc_power_en`、`uapi_adc_auto_scan_ch_enable` | `library/sensor/ldr/ldr.c/.h`、`app/04_ldr_demo/` | ADC channel 2、callback 求均值 | 3 | 不能用课程 ADC 数值推断 WS63 满量程，分压需受输入范围约束 |
| ADC 课程流程 | ADC 读取模拟量 | `课件/6.1 ...pptx` | 课程板卡示例 | 3 | 只作概念参考，非 WS63 电气规格 |
| OLED 控制器 | `OledInit`、`OledSetPosition`、`OledFillScreen`、`OledShowChar`、`OledShowString` | `library/third_party/oled_ssd1306/`、`app/01_oled_demo/` | WS63 源码，I2C1、`0x3C`、GPIO15/16 | 2 | 供电、VCC 和地址脚需看原理图 |
| SSD1306 课程流程 | 页寻址、列地址、初始化 | `课件/7.1 ...pptx`、`02-数据手册/.../SSD1306.pdf` | 课件使用 8-bit `0x78` 表达 | 2 | `0x78` 与 `0x3C` 是地址表达差异，统一驱动约定 |
| OLED 旧 HAL | `IoTI2c*`、`IOT_IO_NAME_GPIO_15/16` | `03-实验手册/实验附件/third_party/oled_ssd1306/` | 旧实验附件源码 | 2 | 只能作移植参考，不能直接依赖 |
| RTOS 线程 | CMSIS-RTOS2 线程 API | `课件/4.2 线程管理.pptx` | OpenHarmony 课程 | 4 | 当前 SDK 的线程栈和配置需确认 |
| 通用等待 | `osDelay` | `课件/4.3 通用等待功能.pptx` | CMSIS-RTOS2 课程 | 3-4 | Tick 频率和调用上下文需确认 |
| 软件定时器 | `osTimerNew/Start/Stop/Delete` | `课件/4.4 定时器管理.pptx` | CMSIS-RTOS2 课程 | 4 | 回调不是线程，不能执行阻塞或复杂业务 |
| 互斥锁 | `osMutexNew/Acquire/Release/GetOwner` | `课件/4.5 互斥锁管理.pptx`、`课件/样例源码/mutex.c` | CMSIS-RTOS2 课程和源码 | 4 | 共享资源范围需业务设计，不能机械加锁 |
| 信号量 | CMSIS-RTOS2 semaphore API | `课件/4.6 信号量管理.pptx`、`semp.c`、`semp_basic.c` | 生产者消费者和计数信号量 | 4 | 头文件和超时单位需按 SDK 确认 |
| 消息队列 | `osMessageQueueNew/Put/Get` | `课件/4.7 消息队列管理.pptx`、`message.c` | FIFO、容量、消息大小、计数 | 4-6 | 消息结构、队列满策略和优先级需自行定义 |
| NFC | FM11NC08 资料和原理图 | `01-电路原理图/HiSpark_WiFi_IoT_NFC_VER.A.pdf`、`02-数据手册/...NFC.../` | 芯片资料和板卡原理图，未确认 WS63 驱动源码 | 2、5 | 没有已确认的 NFC `uapi_*` 示例，接口需核验 |
| SLE AT 流程 | AT 命令和建链流程 | `00-芯片手册/AT指令建链传输数据流程1.1.pdf`、`WS63V100 AT命令 使用指南*.pdf`、`document/HH-*/` | WS63 文档集合，版本待核实 | 5 | AT 流程不能直接当作应用层 SLE API |
| SLE 应用 API | 当前未发现已确认的 `uapi_*` C 示例 | `references` 中未定位到可确认 SLE 源码 | 需实际 WS63 SDK/API 文档 | 5 | 不得编造函数名，先定位官方头文件和双端示例 |
| Wi-Fi STA/AP | `ConnectToHotspot`、`StartHotspot` 等 | `课件/样例源码/easy_wifi/`、`课件/8.1-8.4` | OpenHarmony Wi-Fi Lite 课程封装 | 可选 | 首版通信目标是 SLE，EasyWiFi 不能替代 SLE |

## WS63 示例源码树

```text
references/ws63星闪智能家居套件/04-参考源代码/wifi-iot/
├── app/
│   ├── 01_oled_demo/BUILD.gn + demo.c
│   ├── 02_buzzer_demo/BUILD.gn + demo.c
│   ├── 03_aht20_demo/BUILD.gn + demo.c
│   ├── 04_ldr_demo/BUILD.gn + demo.c
│   ├── 05_light_demo/BUILD.gn + demo.c
│   └── BUILD.gn + bundle.json
├── library/
│   ├── easy_tool/easy_i2c/BUILD.gn + easy_i2c.c/h
│   ├── sensor/aht20/BUILD.gn + aht20.c/h
│   ├── sensor/buzzer/BUILD.gn + buzzer.c/h
│   ├── sensor/ldr/BUILD.gn + ldr.c/h
│   ├── sensor/light/BUILD.gn + light.c/h
│   └── third_party/oled_ssd1306/BUILD.gn + SSD1306 C/H 文件
├── BUILD.gn + bundle.json
└── README.md + README_zh.md + LICENSE + OAT.xml
```

## 推荐验证顺序

1. 在不接传感器的情况下构建工程并确认串口启动。
2. 烧录 `01_oled_demo` 或 `05_light_demo`，确认供电、烧录和 GPIO 基本链路。
3. 验证 OLED 的 GPIO15/16、I2C bus 1 和 `0x3C`，再验证 AHT20 的 `0x38`。
4. 验证 LDR ADC channel 2，记录原始值、分压、输入电压和采样时间。
5. 再引入 CMSIS-RTOS2 任务、队列、定时器和故障状态。
6. 使用两台实际兼容的 SLE 设备验证发现、建链、数据帧、心跳、断链和重连，再连接座位状态机。

每一步都保存构建命令、SDK 版本、板卡型号、固件文件名、串口日志和实际结果。任何未核对的 API、引脚、电压、地址或 SLE 连接能力都标记为待确认。
