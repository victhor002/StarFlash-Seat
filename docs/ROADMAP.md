# 项目路线图

## 当前交接

- **已确认器材 · D-014** · HH-D01、BearPi-Pico H3863 RevA01 均已到手。现有一片 FSR402B 长尾裸片、面包板和杜邦线，**没有独立固定电阻、万用表或调理模块**。除非用户更新库存，后续直接沿用。双板 SLE 固定帧验证可与 ADC 通道核查、滤波回放并行。FSR 分压接入须先具备合适电阻、核实输入限制并实测电压。
- **双板进度** · 跨板型 SLE 尚未实测。主工作树 `docs/task-context` 的 `docs/SLE_DUAL_BOARD_TEST_PLAN.md` 和 `references/INDEX.md` 有小熊派资料和两条 SDK 路线，接续时一并核对本地改动。069 为单板回归基线。
- **当前实板与 SDK 副本** · feat/seat-led-feedback，基线 67bfc30。按 [D-041](DECISIONS_AND_OPEN_QUESTIONS.md) 选 real_slot，SF-D4-SLOT-01 FSR。[067](experiments/067_seat_slot_host/EXPERIMENT.md) 六模式通过，[068](experiments/068_seat_slot_build/EXPERIMENT.md) 产品层 Python 段错误，[069](experiments/069_seat_slot_rebuild/EXPERIMENT.md) 同源全量重建成功。[070 核包](experiments/070_seat_slot_preflight/EXPERIMENT.md)、[071 用户写入](experiments/071_seat_slot_flash/EXPERIMENT.md)、[072 空槽复位](experiments/072_seat_slot_serial/EXPERIMENT.md) 均通过。
- **当前接线** · [EXB_3863_V0](HARDWARE_BUDGET.md#d42-静默三色指示) 左 HH-D01、中 OLED、右 SSL 整插，FSR 两线 P02 和 GND。红 11 黄 07 绿 08，P10 下拉静默，USER 13，OLED 15/16。[073](experiments/073_seat_slot_lights/EXPERIMENT.md) 逐灯互斥、上电和复位无蜂鸣，复位红灯短亮。
- **D4.2 验收** · [074](experiments/074_seat_slot_live/EXPERIMENT.md) 四轮联调，87 帧、36 条 LED 记录，两种倒计时和五态实屏通过。[075](experiments/075_seat_slot_offline/EXPERIMENT.md) 两次样本满 1000 ms 后离线全灭并恢复。OFFLINE 文字有写屏记录，用户未看到。Q-013 持续，复位波形及长时稳定性未测。最终 FREE / EMPTY 绿灯，COM6 已释放。
- **回退** · 068 私有目录 previous-055/ 保存 [055](experiments/055_seat_led_build/EXPERIMENT.md) real_led。切换前先断电拆下 SSL 和 FSR，确认运行版本后再断电按对应接线恢复。055 会驱动 P02，按 [062](experiments/062_seat_led_polarity/EXPERIMENT.md) 逐线接 SSL，FSR 接 P10。049 归档在 055 的 previous-049/。下一步先确认阶段范围，ADC、PWM 和双板另议。
- **操作边界** · 断电改线。D-039 由用户亲自烧录、重试和恢复。核对 WS63、normal 单次 load_only 两项包、Auto burn 关闭。失败即停，禁止全片擦除、额外 NV 写入及 eFuse 操作。下载成功且串口释放后直接测。Git 暂存、提交、推送分别授权。

## 课程 V1.0 进度（2026-12-31）

**阶段 C 已完成 LDR、板载 USER、OLED、GPIO/LED 和 PWM 蜂鸣器独立功能验证。** 当前实板 SF-D4-SLOT-01 FSR 已通过 OLED、SSL 三色灯、USER 和 FSR 四轮联调。用户确认 **2027-01-09** 提交并答辩。阶段进度以[正式实验](EXPERIMENT_LOG.md)和[决策表](DECISIONS_AND_OPEN_QUESTIONS.md)为准。

| 阶段 | 状态 | 成果或通过条件 |
| --- | --- | --- |
| Phase 1 · SDK 审计 | 文档完成 | [接口、示例和构建树](WS63V102_SDK_AUDIT.md)已定位，具体限制见报告补充。 |
| Phase 2 · 课程工程规划 | 文档完成 | [技术规格](COURSE_PROJECT_SPEC.md)、[实施计划](COURSE_IMPLEMENTATION_PLAN.md)、[基线计划](BASELINE_BUILD_PLAN.md)和[双板计划](SLE_DUAL_BOARD_TEST_PLAN.md)已建立。 |
| Phase 3.1 · sdkv102 基线 | 产品构建与打包完成 | [实验 001 复核](BASELINE_BUILD_RESULT.md)识别旧演示和历史依赖。修正 003、004 的失败后，[实验 005](experiments/005_clean_baseline/EXPERIMENT.md)通过 `hb build`、应用入口及包内容核验。 |
| Phase 3.2 · 烧录与运行 | 007 两轮通过 | 005 下载后[循环重启](experiments/006_baseline_serial/EXPERIMENT.md)。[007 修正版](experiments/007_baseline_scheduler_fix/EXPERIMENT.md)首次下载[超时](experiments/008_scheduler_fix_flash/EXPERIMENT.md)，下一条操作[成功](experiments/009_scheduler_fix_flash/EXPERIMENT.md)。[010 两轮复测](experiments/010_scheduler_fix_serial/EXPERIMENT.md)各捕获 `SF-007-01` 和心跳 1–6，满足至少 3 条的要求。间隔 4.993–5.023 秒，未见处理器异常或意外重启。 |
| 阶段 C · LDR | 013 遮挡响应通过 | [独立 ADC3 候选](experiments/011_ldr_build/EXPERIMENT.md)已归档。已核对[同源供电与接线照片](HARDWARE_BUDGET.md)。[012](experiments/012_ldr_flash/EXPERIMENT.md) 窗口报告下载成功，[D-019](DECISIONS_AND_OPEN_QUESTIONS.md) 已使用。[013](experiments/013_ldr_serial/EXPERIMENT.md) 复位后 336 个连续窗口，两轮遮挡中位数均为 3273.5 mV。其他六段低于量程下限，无法定量分档。 |
| 阶段 C · USER | 018 第二轮与 019 通过 | [014 构建](experiments/014_button_build/EXPERIMENT.md)，[015 单次下载成功](experiments/015_button_flash/EXPERIMENT.md)，D-020 已使用。016、017 各有一个短按窗口无确认，018 首轮多一次实际长按。[最后两轮](experiments/019_button_confirm/EXPERIMENT.md)各 5 次短按、1 次长按，每次一对事件，长按只报一次 LONG。Q-013 持续。 |
| 阶段 C · OLED | 独立显示通过 | [022](experiments/022_oled_serial/EXPERIMENT.md) 两轮各连续 1–6 帧。实物视频可见 A 左、B 右、A 左，过渡时有局部新旧内容共存。 |
| 阶段 C · GPIO/LED | 单路闪烁通过 | [025](experiments/025_led_build/EXPERIMENT.md) 构建通过，[026](experiments/026_led_flash/EXPERIMENT.md) 单次下载成功。[027](experiments/027_led_serial/EXPERIMENT.md) 两轮前七段平均间隔均为 1011.29 ms。用户补采时确认红灯 D1 高有效，集成验收见 D4.2。 |
| 阶段 C · PWM 蜂鸣器 | 短响和停止通过 | [028 构建](experiments/028_buzzer_build/EXPERIMENT.md)、[029 下载](experiments/029_buzzer_flash/EXPERIMENT.md)、[030 两轮串口与现场听感](experiments/030_buzzer_serial/EXPERIMENT.md)。波形待测。 |
| 阶段 D1 · 业务逻辑 | WSL2 模拟通过 | [031 事件与六态](experiments/031_seat_host/EXPERIMENT.md) 覆盖预约、签到、暂离、异常、过期和恢复。D2 复用该状态机。 |
| 阶段 D2 · 单板 RTOS | 实板模拟载荷六态验证完成 | [032 事件流](experiments/032_seat_flow/EXPERIMENT.md)、[033 构建](experiments/033_seat_build/EXPERIMENT.md)、[034 下载](experiments/034_seat_flash/EXPERIMENT.md)、[035 串口](experiments/035_seat_serial/EXPERIMENT.md)。队列饱和与同刻冲突仅有主机证据。 |
| 阶段 D3 · 真实载荷 | 手按六态实板闭环通过 | [039 空引脚](experiments/039_fsr_gpio_serial/EXPERIMENT.md)、[040](experiments/040_fsr_gpio_press/EXPERIMENT.md) 手按已实测。[041](experiments/041_fsr_load_host/EXPERIMENT.md) 数字判定已在主机回放。[042](experiments/042_seat_real_host/EXPERIMENT.md) 已接入业务，[043](experiments/043_seat_real_build/EXPERIMENT.md) 正式构建通过。[044](experiments/044_seat_real_flash/EXPERIMENT.md) 单次下载成功，[045](experiments/045_seat_real_serial/EXPERIMENT.md) 两次复位均在 447 ms 进入 FREE。[046](experiments/046_seat_real_press/EXPERIMENT.md) 手按六态闭环通过，[047](experiments/047_seat_real_edges/EXPERIMENT.md) 分段补测按住复位、点按、恢复原预约及暂离有载到期。独立 ADC 另议。 |
| 阶段 D4.1 · OLED | 五种在线画面实测通过 | [048](experiments/048_seat_oled_host/EXPERIMENT.md) 六态、倒计时、过期、046 摘要回放、写失败隔离和目标对象检查通过。[049](experiments/049_seat_oled_build/EXPERIMENT.md) real_oled 构建 552/552，[050](experiments/050_seat_oled_flash/EXPERIMENT.md) 下载成功。[051](experiments/051_seat_oled_serial/EXPERIMENT.md) 启动后 OLED 无应答。[052](experiments/052_seat_oled_live/EXPERIMENT.md) 同版复测通过，预约和暂离分别在 30011 ms、20011 ms 后释放。 |
| 阶段 D4.2 · 静默三色指示 | 实板六态灯色通过 | [074](experiments/074_seat_slot_live/EXPERIMENT.md) 整插五态与静默，[075](experiments/075_seat_slot_offline/EXPERIMENT.md) 离线与恢复。输出故障隔离见 [054](experiments/054_seat_led_host/EXPERIMENT.md) 主机模拟。 |

## 课程倒排建议（待实施）

| 建议时间 | 目标与证据 |
| --- | --- |
| 12 月 29–31 日 | 两版基线固件与 011 构建证据已归档。跟踪 010 的早期 Flash、IRQ、LittleFS 和任务参数报错。阶段 C 已验证 LDR 自动扫描、板载 USER、OLED、单路 LED 和 PWM 蜂鸣器，详见[实施计划](COURSE_IMPLEMENTATION_PLAN.md)。 |
| 1 月 1–3 日 | D4.2 联调 OLED、SSL 三色灯、USER 和 FSR 数字手按，单列 FSR ADC 验收进度。 |
| 1 月 4–6 日 | 核对整机联调与故障场景证据，见[验收取证计划](D3_FSR_PLAN.md)。 |
| 1 月 7–8 日 | 按[课程规格](COURSE_PROJECT_SPEC.md)复查源码、构建、烧录和实测记录。留出 1 月 8 日做断电重启、完整演示彩排和材料核对。 |
| 1 月 9 日 | 提交并答辩，按证据说明已验证功能与限制。 |

课程以按键为预约与签到入口。NFC 后续核实子板角色、可用对端与驱动。双端 SLE 非课程必需，两板分别核对固件后另测发现、读写、通知、断连与重连。

## V2.0：竞赛强化

目标：扩大节点规模，证明通信和系统可靠性。

边界：V2.0 只有在 V1.0 有真实验收证据后才开始。连接数量、节点数量和性能指标按实际 SDK 配置与实验结果填写，不预先写固定上限。

任务：
- [ ] 增加 1～3 个独立 WS63 Server（按实际硬件和官方连接资源限制）。
- [ ] 节点注册、编号和状态管理。
- [ ] 心跳/超时、断线重连、重复包检测、状态快照同步。
- [ ] 加入 PIR 辅助信号（仅在接口验证后）。
- [ ] 做空座、真人、静坐、书包、临时离座场景测试。
- [ ] 提供本地看板或多座位可视化演示（可选）。
- [ ] 制作自习室模型与答辩展示流程。
- [ ] 建立性能测试日志和可复现实验脚本。

退出条件：多节点场景稳定、异常情况可演示、创新点可通过对照实验说明。

## V3.0：本科毕业设计

目标：以技术问题与实验为主线，形成可审查、可复现的毕业设计。

边界：V3.0 研究内容建立在 V1.0 和 V2.0 的真实数据上，不把课程作业的功能数量直接当作论文结论。

建议研究主线：

A. 多源传感器与时间窗口状态机对座位占用判别的改善效果；
B. WS63 SLE 多节点事件上报、超时恢复与系统实时性/可靠性。

任务：
- [ ] 明确研究问题、基线方法和评价指标。
- [ ] 设计可重复场景和标注流程，收集原始数据。
- [ ] 对压力阈值、迟滞、滤波、时间窗口等进行消融/对照实验。
- [ ] 测量不同节点规模下的延迟、有效收包率、重连时间和资源占用。
- [ ] 完成测试结果统计、可视化和误差分析。
- [ ] 撰写系统设计、关键技术、实验与结论。

退出条件：论文结论由真实实验支持，不以功能数量代替研究深度。

## 阶段管理要求

每个 Phase 开始前，由 Codex 先提供计划与风险；完成后更新本文件及 `DECISIONS_AND_OPEN_QUESTIONS.md`，附实际执行命令和测试记录。不要自动跨阶段实施。
