# 官方 API 与实验示例对应关系

本表的阶段数字沿用[资料指南](REFERENCE_GUIDE.md)的分类与路径简写。正式目标为外部 sdkv102，当前进度见[路线图](ROADMAP.md)。适配风险需通过编译和上板验证。

## API 映射表

| 能力 | API/符号 | 已读取示例 | 芯片/SDK 证据 | 阶段 | 适配风险 |
| --- | --- | --- | --- | --- | --- |
| 构建 | `hb build`、GN/Ninja、`BUILD.gn`、`bundle.json` | `课件/3.1`、`3.2`、`3.3`；`04-参考源代码/wifi-iot/` | WS63 工程 `BUILD.gn` 路径含 `device/soc/hisilicon/ws63v100/sdkv102/`，依赖 `liteos_m` | 0-1 | 课程目标名和产品配置不是 WS63 工程模板 |
| 烧录 | BurnTool、`.fwpkg` | [基线准备稿](experiments/002_baseline_flash/FLASH_PREPARATION.md) | 工具 WS63 配置 `CurrentChipTypeId=13` | 1 | 核对实物、候选包、备份及擦除模式，历史日志仅供参考 |
| GPIO 输出 | `uapi_gpio_set_val`、`uapi_gpio_get_output_val` | sdkv102 `application/samples/peripheral/blinky/`，套件 `library/sensor/light/` | blinky 默认 2，套件 light.h 使用 11 | 2 | [025](experiments/025_led_build/EXPERIMENT.md) 选 GPIO07 → SSL RED，[027](experiments/027_led_serial/EXPERIMENT.md) 现场确认高有效，未见复用变化 |
| GPIO 输入 | 课程 GPIO API | `课件/5.2 GPIO按键输入-1/2.pptx` | Hi3861/Pegasus 课程语境 | 2 | 不能直接替换为 WS63 `uapi_gpio_*`，中断参数需重查 |
| 按键预约与签到 | `uapi_gpio_set_dir`、`uapi_gpio_get_val` | `sdkv102/include/driver/gpio.h`，`vendor/hihope/nearlink_dk_3863/ws63_sample/07_gpiobutton` | 示例 README 写核心板 USER 键 GPIO5，`button_example.c` 第 26 行定义 13，`BUILD.gn` 引用旧 `sdk/` | 2 | 示例引脚不可照搬，先核实[显示板按键共用信号](HARDWARE_BUDGET.md)与输入门限 |
| PWM | `uapi_pwm_*` | `library/sensor/buzzer/buzzer.c`、`app/02_buzzer_demo/` | 套件 pin 9、channel 1，sdkv102 peripheral/pwm 示例默认 pin 20 | 2 | [028](experiments/028_buzzer_build/EXPERIMENT.md) 使用 GPIO10 / PWM2、组 1、V151。[030](experiments/030_buzzer_serial/EXPERIMENT.md) 短响与停止通过，波形未测 |
| PWM 课程示例 | `hi_pwm.h`、`hi_io.h`、`iot_gpio.h` | `课件/样例源码/pwm_music.c`、`课件/5.3*` | Hi3861/Pegasus 语境 | 2 | 不能当作 WS63 V102 官方示例 |
| I2C 初始化 | `uapi_pin_set_mode`、`uapi_i2c_master_init` | `library/easy_tool/easy_i2c/easy_i2c.c/.h` | I2C bus 1、GPIO15/16、100000 | 2-3 | 020 使用 I2C_BUS_1、100000 Hz、hscode 0，检查 errcode_t |
| I2C 收发 | `uapi_i2c_master_write/read` | sdkv102 `application/samples/peripheral/i2c/i2c_master_demo.c`、`library/easy_tool/easy_i2c/` | [020](experiments/020_oled_build/EXPERIMENT.md) 直接调用 V150 主机写 | 2-3 | 传七位地址，HAL 左移。板级复用另核 |
| 旧 I2C HAL | `IoTI2cInit/Write/Read`、`IoSetFunc` | `03-实验手册/实验附件/easy_tool/easy_i2c/`、`课件/6.3` | 旧 OpenHarmony HAL/课程样例 | 2-3 | 版本和板卡不同，必须通过头文件和编译确认 |
| AHT20 | `0x38`、`0xAC` | `library/sensor/aht20/aht20.c/.h`、`app/03_aht20_demo/` | WS63 源码确认触发、busy、至少 75 ms | 3 | 供电、上拉和地址需核对实物 |
| ADC | `uapi_adc_init`、`uapi_adc_power_en`、`uapi_adc_auto_scan_ch_enable` | `library/sensor/ldr/ldr.c/.h`、`app/04_ldr_demo/` | ADC channel 2、callback 求均值 | 3 | 不能用课程 ADC 数值推断 WS63 满量程，分压需受输入范围约束 |
| WS63 V154 自动扫描 | `adc_port_read`、`uapi_adc_auto_scan_ch_disable` | sdkv102 的 `application/samples/peripheral/adc/adc_demo_inc.c`、`drivers/chips/ws63/porting/adc/adc_porting.c` | IRQ 填槽，关闭通道时回调，单位 mV | 3 | [011](experiments/011_ldr_build/EXPERIMENT.md) 选独立 ADC3，[013](experiments/013_ldr_serial/EXPERIMENT.md) 实测 IRQ 增量、两槽报告和遮挡响应，未证明每槽独立刷新 |
| ADC 课程流程 | ADC 读取模拟量 | `课件/6.1 ...pptx` | 课程板卡示例 | 3 | 只作概念参考，非 WS63 电气规格 |
| OLED 控制器 | `OledInit`、`OledSetPosition`、`OledFillScreen`、`OledShowChar`、`OledShowString` | `library/third_party/oled_ssd1306/`、`app/01_oled_demo/` | WS63 源码，I2C1、`0x3C`、GPIO15/16 | 2 | 旧库用 IoTI2c* 和旧 sdk/ 头路径。见[供电和地址](HARDWARE_BUDGET.md#oled-独立显示) |
| SSD1306 课程流程 | 页寻址、列地址、初始化 | `课件/7.1 ...pptx`、`02-数据手册/.../SSD1306.pdf` | 课件使用 8-bit `0x78` 表达 | 2 | `0x78` 与 `0x3C` 是地址表达差异，统一驱动约定 |
| OLED 旧 HAL | `IoTI2c*`、`IOT_IO_NAME_GPIO_15/16` | `03-实验手册/实验附件/third_party/oled_ssd1306/` | 旧实验附件源码 | 2 | 只能作移植参考，不能直接依赖 |
| RTOS 线程 | CMSIS-RTOS2 线程 API | `课件/4.2 线程管理.pptx` | OpenHarmony 课程 | 4 | 当前 SDK 的线程栈和配置需确认 |
| 通用等待 | `osDelay` | `课件/4.3 通用等待功能.pptx` | CMSIS-RTOS2 课程 | 3-4 | Tick 频率和调用上下文需确认 |
| 软件定时器 | `osTimerNew/Start/Stop/Delete` | `课件/4.4 定时器管理.pptx` | CMSIS-RTOS2 课程 | 4 | 回调不是线程，不能执行阻塞或复杂业务 |
| 互斥锁 | `osMutexNew/Acquire/Release/GetOwner` | `课件/4.5 互斥锁管理.pptx`、`课件/样例源码/mutex.c` | CMSIS-RTOS2 课程和源码 | 4 | 共享资源范围需业务设计，不能机械加锁 |
| 信号量 | CMSIS-RTOS2 semaphore API | `课件/4.6 信号量管理.pptx`、`semp.c`、`semp_basic.c` | 生产者消费者和计数信号量 | 4 | 头文件和超时单位需按 SDK 确认 |
| 消息队列 | `osMessageQueueNew/Put/Get` | `课件/4.7 消息队列管理.pptx`、`message.c` | FIFO、容量、消息大小、计数 | 4-6 | 消息结构、队列满策略和优先级需自行定义 |
| NFC | FM11NC08I 参考图、FM11NC08 手册 | `01-电路原理图/HiSpark_WiFi_IoT_NFC_VER.A.pdf`、`02-数据手册/...NFC.../` | I²C 通道芯片，默认 7 位地址 `0x57` 可配置 | 2、5 | 实物、对端、主动读卡能力及 WS63 驱动待核验 |
| SLE AT 流程 | AT 命令和建链流程 | `00-芯片手册/AT指令建链传输数据流程1.1.pdf`、`WS63V100 AT命令 使用指南*.pdf`、`document/HH-*/` | WS63 文档集合，版本待核实 | 5 | AT 流程不能直接当作应用层 SLE API |
| SLE 应用 API | `enable_sle`、`sle_start_seek`、`ssapc_write_req`、`ssaps_notify_indicate` | `sdkv102/application/samples/bt/sle/` 的 UUID 与 speed 两组 Client/Server | `include/middleware/services/bts/sle/` | 5 | [UUID 适配清单](SLE_DUAL_BOARD_TEST_PLAN.md#4-最小代码修改范围)，跨板待测 |
| 小熊派 SLE UART | `application/samples/products/sle_uart/` 的回调注册、通知返回码 | [小熊派官方仓库和教程](../references/INDEX.md#bearpi-pico-h3863-官方资料) | [D5.1 头文件对照](D5_SLE_COMPATIBILITY.md#开发环境与恢复) | 5 | 仅参考 SSAP 部分，项目用二进制固定帧 |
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

1. 完成 Phase 3.2 的固件内容审查、授权烧录和串口验证。
2. 验证 LDR 自动扫描和采样新鲜度。当前 V154 手动实现固定返回 0。FSR 先验证分压，记录单位、未滤波读数与时间。
3. 依次验证 OLED、GPIO/LED、PWM 蜂鸣器和按键，核对总线、引脚和有效电平。
4. 单板通过 OSAL 实现业务协同，软件定时器以信号量唤醒任务后再入队。CMSIS-RTOS2 用于课程对照。
5. 按条件验证 NFC 交互和 SLE 双板收发。双板通过后再接入座位事件队列。

每一步都保存构建命令、SDK 版本、板卡型号、固件文件名、串口日志和实际结果。任何未核对的 API、引脚、电压、地址或 SLE 连接能力都标记为待确认。
