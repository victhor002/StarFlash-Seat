# 星闪联座（StarFlash Seat）

**基于 OpenHarmony 与 WS63 的星闪互联自习室智能预约及防占座管理系统**

本科《嵌入式系统 - OpenHarmony》课程大作业，**1 月 9 日提交并答辩**。课程版用一块 WS63 管理一个座位，通过按键预约、签到和暂离，通过压力变化辅助判断使用状态。NFC 和双板星闪 SLE 留作后续扩展。

## 当前进度（2026-12-31）

| 阶段 | 证据与边界 |
| --- | --- |
| Phase 1 · SDK 审计 | 已定位 sdkv102 接口和示例。[审计报告](docs/WS63V102_SDK_AUDIT.md) |
| Phase 2 · 课程规划 | 已形成[技术规格](docs/COURSE_PROJECT_SPEC.md)和[实施计划](docs/COURSE_IMPLEMENTATION_PLAN.md)。 |
| Phase 3.1 · 基线构建 | [实验 005](docs/experiments/005_clean_baseline/EXPERIMENT.md) 已通过 `hb build` 和打包。MAP 中唯一的 `app_run` 入口来自项目最小应用，包内标识 `SF-005-01`，已排除实验 001 的旧 OLED 位图。 |
| Phase 3.2 · 基线烧录与运行验证 | **通过启动与心跳验证。** [实验 007](docs/experiments/007_baseline_scheduler_fix/EXPERIMENT.md)在任务创建与调优先级时加调度锁。[009 下载成功](docs/experiments/009_scheduler_fix_flash/EXPERIMENT.md)后，[实验 010](docs/experiments/010_scheduler_fix_serial/EXPERIMENT.md)两次 RST 均捕获 `SF-007-01` 和心跳 1–6，平均间隔 5.0092 秒，未见循环重启。 |
| 阶段 C · LDR 自动扫描 | [实验 011](docs/experiments/011_ldr_build/EXPERIMENT.md) 已构建 `SF-011-01`，21 项主机模拟检查通过。DCL 的上拉涉及 GPIO09 启动限制，实测使用独立 GPIO10 / ADC3。已核对[同源供电设计和三线照片](docs/HARDWARE_BUDGET.md)，[实验 012](docs/experiments/012_ldr_flash/EXPERIMENT.md) 工具报告下载成功。[实验 013](docs/experiments/013_ldr_serial/EXPERIMENT.md) 复位后 336 个连续窗口，两轮遮挡段中位数均为 3273.5 mV，其他六段低于 300 mV 量程下限。 |
| 阶段 C · 板载 USER | [实验 014](docs/experiments/014_button_build/EXPERIMENT.md) 已构建 `SF-014-01`，GPIO13 双边沿消抖和长按去重通过主机模拟。[015](docs/experiments/015_button_flash/EXPERIMENT.md) 单次下载成功。[016](docs/experiments/016_button_serial/EXPERIMENT.md) 首轮有一个窗口无 RAW，[017](docs/experiments/017_button_repeat/EXPERIMENT.md) 观察到单个低样本被过滤。[018](docs/experiments/018_button_guided/EXPERIMENT.md) 第二轮与 [019](docs/experiments/019_button_confirm/EXPERIMENT.md) 各完成 5 短 1 长，按下低、释放高，长按各一次 LONG。 |
| 阶段 C · OLED | [实验 020](docs/experiments/020_oled_build/EXPERIMENT.md) 构建 `SF-020-01`，主机模拟通过。用户确认[四线接法](docs/HARDWARE_BUDGET.md#oled-独立显示)，[021](docs/experiments/021_oled_flash/EXPERIMENT.md) 单次下载成功。[022](docs/experiments/022_oled_serial/EXPERIMENT.md) 两轮复位各连续报帧 1–6，独立视频可见 A 左、B 右交替。 |
| 阶段 C · GPIO/LED | [实验 025](docs/experiments/025_led_build/EXPERIMENT.md) 构建 `SF-025-01`，GPIO07 → SSL RED，主机模拟通过。[026 单次下载成功](docs/experiments/026_led_flash/EXPERIMENT.md)。[027](docs/experiments/027_led_serial/EXPERIMENT.md) 两轮命令与回读一致，用户补采时确认 D1 低灭高亮，至少三次完整亮灭。 |
| 阶段 C · PWM 蜂鸣器 | [实验 028](docs/experiments/028_buzzer_build/EXPERIMENT.md) 已构建 SF-028-01，GPIO10 → SSL BEEP，单次有限周期和停止路径通过主机模拟。[029 下载成功](docs/experiments/029_buzzer_flash/EXPERIMENT.md)，[030 两轮实测](docs/experiments/030_buzzer_serial/EXPERIMENT.md) 均一声短响后安静，低电平寄存器复查通过。 |
| 阶段 D1 · 单座位业务 | [SeatEvent 与六态状态机](src/common/sf_seat_state.c) 已通过 [031 WSL 模拟测试](docs/experiments/031_seat_host/EXPERIMENT.md) 11 组。[D-024 演示规则](docs/COURSE_PROJECT_SPEC.md#73-d1-课程演示规则) 已确认，D2 复用同一份状态机。 |
| 阶段 D2 · 单板事件队列 | [任务与模拟载荷](src/platform/ws63v102/starflash_seat/seat_app.c) 已完成源码和[032 主机验证](docs/experiments/032_seat_flow/EXPERIMENT.md)。已确认[单键方案 A](docs/DECISIONS_AND_OPEN_QUESTIONS.md)，[033 正式构建](docs/experiments/033_seat_build/EXPERIMENT.md)通过。[034 下载](docs/experiments/034_seat_flash/EXPERIMENT.md)成功，[035 实板](docs/experiments/035_seat_serial/EXPERIMENT.md)用 SIMULATED 载荷验证六态、到期和离线恢复。 |
| 阶段 D3 · 数字载荷 | [046](docs/experiments/046_seat_real_press/EXPERIMENT.md) 通过 GPIO10 的 FSR 手按和 USER 六态联调。 |
| 阶段 D4 · 图书馆静默反馈 | [主控、OLED 和 SSL 三板整插](docs/HARDWARE_BUDGET.md#d42-静默三色指示)，FSR 两线接 P02 与 GND。复位时红灯短亮，全程无蜂鸣。[074](docs/experiments/074_seat_slot_live/EXPERIMENT.md) 四轮联调与[075](docs/experiments/075_seat_slot_offline/EXPERIMENT.md) 过期熄灯和恢复通过。OLED 五种在线画面及两种倒计时目视确认，离线文字待目视。 |

实物主控为 HiHope HH-D01，规格书标称 4 MB Flash。CH340K（COM6）下载用 921600，启动日志用 115200、8N1、无流控。005 的初始化读异常、007 首次下载超时及后续成功分别留档。启动日志仍有早期 Flash、IRQ、LittleFS 和任务参数报错，持久化与外设功能待验证。[实验总表](docs/EXPERIMENT_LOG.md)

## 课程 V1.0

- 已有 HH-D01 和 BearPi-Pico H3863 RevA01 两块主控。现有 FSR402B 裸片、面包板和杜邦线，缺独立固定电阻和万用表。新增硬件预算目标为 100 元以内，采购前单独确认。[硬件与预算](docs/HARDWARE_BUDGET.md)
- 课程演示使用 FSR402B 裸片数字手按。ADC 另有 LDR 实验，FSR 分压接入前须独立电测。压力只能作为载荷证据。
- `Seat_Manager_Task` 统一更新座位状态。OLED 显示详情，SSL 三色灯按状态指示。采样过期或失联标记为 `OFFLINE`，保留最后有效状态并熄灯。蜂鸣器仅用于已归档的独立 PWM 实验。
- ADC、定时器、信号量、消息队列和互斥锁按实际需求尽量使用，课程不强制集齐五项。双端通信按[双板计划](docs/SLE_DUAL_BOARD_TEST_PLAN.md)单独实测。

## 工程与资料

仓库保留[007 基线](src/platform/ws63v102/starflash_baseline/baseline.c)、[011 LDR 应用](src/platform/ws63v102/starflash_ldr/ldr.c)、[014 USER 应用](src/platform/ws63v102/starflash_button/button.c)和[020 OLED 应用](src/platform/ws63v102/starflash_oled/oled.c)。[025 LED 应用](src/platform/ws63v102/starflash_led/led.c) 已备份。[028 蜂鸣器应用](src/platform/ws63v102/starflash_buzzer/buzzer.c) 已归档。实板和 WSL2 副本 `~/near_link_sdk_starflash` 最近验证的是 [SF-D4-SLOT-01 FSR](docs/experiments/069_seat_slot_rebuild/EXPERIMENT.md)。[055 五线版](docs/experiments/055_seat_led_build/EXPERIMENT.md) 会驱动 P02，切换前须断电拆下 FSR 和 SSL，核对新版本后断电按对应接线恢复。构建前将应用与 `BUILD.gn` 同步到副本 `applications/sample/wifi-iot/app/` 下的同名目录，核对产品 GN 和两份 SDK 库清单，在副本根运行 `hb build --gn-args starflash_seat_mode=real_slot`。产品 `nearlink_dk_3863` 调用 sdkv102 的 `ws63-liteos-app` 目标，宏 `SDK_VERSION="1.10.102"`。原树 `~/near_link_sdk` 仍选中 `01_oled_demo`。[应用切换与基线归档](docs/BASELINE_BUILD_PLAN.md)

- [路线图](docs/ROADMAP.md)记录阶段和验收条件，[决策表](docs/DECISIONS_AND_OPEN_QUESTIONS.md)记录已确认事项与待核实问题。
- [项目背景](docs/PROJECT_CONTEXT.md)和[技术方案](docs/TECHNICAL_PLAN.md)说明课程目标及后续研究方向。
- [资料指南](docs/REFERENCE_GUIDE.md)、[示例映射](docs/SDK_EXAMPLE_MAP.md)和[本地资料索引](references/INDEX.md)用于定位硬件手册与参考工程。原始资料仅在本地保存。
- 协作遵循 [AGENTS.md](AGENTS.md) 和[版本管理规范](docs/PROJECT_VERSIONING.md)。按公开仓库审查资料、日志、照片和固件。
