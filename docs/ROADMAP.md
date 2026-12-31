# 项目路线图

## 当前交接

- **D5.4 手按与共存通过，重复复位自动恢复部分通过 · 2026-12-31** · feat/seat-sle-dual-board，补测基线 532c4b6，路线 A，sdkv102 1.10.102。HH-D01 CH340K COM6 运行 [109 SF-D5-HH-CLIENT-04](experiments/109_sle_client_rebuild/EXPERIMENT.md)。小熊派 RevA01 CH340 COM7 运行 [129 SF-D5-BEARPI-FSR-SLE-01](experiments/129_bearpi_fsr_sle_build/EXPERIMENT.md)。唯一 FSR402B 母母线直连 GP10 和本板 GND，两板各自 USB，EXB、OLED、SSL 隔离。最后实板 [141](experiments/141_sle_spaced_resets/EXPERIMENT.md) 同一 HH 启动内四轮小熊派复位均恢复，末段 55 组通过，圆片松开，双串口已释放。
- **证据** · [117–129](EXPERIMENT_LOG.md) 两轮主机与两次构建。独立 118 验证 400/160 ms 窗口、短触、长按、带载复位、模拟失效恢复、断电开路与复接。开路也可判 EMPTY。129 同包有 130、132 两条工具成功记录。[135](experiments/135_bearpi_fsr_sle_continuous/EXPERIMENT.md) 连续 143.58 s 两轮按放，7090 个样本，原固定帧 129/129。[142 回放](experiments/142_bearpi_fsr_loss_replay/EXPERIMENT.md) 将 135 首条累计失效缩小到时序检查，触发点未捕获。131–141 共十次受控小熊派 RST，采样和广播均恢复，七次通信自动恢复。131、137、139 第二轮分别达十次配对拒绝，仅复位 HH 后 133、138、140 均恢复。见[共存复测](SLE_DUAL_BOARD_TEST_PLAN.md#d54-共存复测条件)。
- **构建与回退** · 隔离副本 .local/d54/fsr129/sdkv102、.local/d54/fsr118/sdkv102、.local/d53/hh109 和 .local/d53/server092/sdkv102。使用同编号私有 source 和固件清单核对，双份材料在本树 .local/experiments 和主树 .local/backups/20261231-seat-sle。按 [D-048](DECISIONS_AND_OPEN_QUESTIONS.md#双板答辩决策) 保留 [082](experiments/082_bearpi_boot_fix/EXPERIMENT.md) 同板回退，[086](experiments/086_bearpi_fix_serial/EXPERIMENT.md) 两轮 boot 均为 1，排除 078。HH 单板课程保底为 [069](experiments/069_seat_slot_rebuild/EXPERIMENT.md) real_slot / SF-D4-SLOT-01 FSR，已验 [073–075](EXPERIMENT_LOG.md)。恢复时要按[单板恢复](D5_SLE_COMPATIBILITY.md#单板恢复)切回固件和接线。双板回退包已复核，未执行恢复写入。Q-013、单板复位红灯短亮和 OFFLINE 文字目视待跟踪。
- **下一步** · 本轮止于 D5.4。Q-004 保留。短间隔失败与长间隔成功均已留证，安全间隔未知。若需保证无人值守重连，先确认 HH 客户端专项范围。进入 D5.5 前确认人工恢复边界与阶段范围，首项实测写入和读响应各 25 B、数字通知 34 B 的容量。当前仅交换原固定帧，载荷在小熊派本地判定。
- **操作** · D-039 用户亲自写入、重试和恢复，成功且端口释放后直接采集。逐板核包，失败即停。Flash 回读、清配对、改存储、改工具链或换 SDK 路线另议。Git 暂存、提交、推送分别授权。

## 课程 V1.0 进度（2026-12-31）

**阶段 C 已完成 LDR、板载 USER、OLED、GPIO/LED 和 PWM 蜂鸣器独立功能验证。** 单板保底 SF-D4-SLOT-01 FSR 已通过 OLED、SSL 三色灯、USER 和 FSR 四轮联调。用户确认 **2027-01-09** 提交并答辩。阶段进度以[正式实验](EXPERIMENT_LOG.md)和[决策表](DECISIONS_AND_OPEN_QUESTIONS.md)为准。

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
| D5.1 · 双板核验 | 只读采集与设计完成 | [076 出厂串口](experiments/076_bearpi_factory_serial/EXPERIMENT.md)、[双板计划](SLE_DUAL_BOARD_TEST_PLAN.md)。独立固件和互通分别见 D5.2、D5.3。 |
| D5.2 · 独立应用 | 已完成 | [082 构建](experiments/082_bearpi_boot_fix/EXPERIMENT.md)、[085 下载](experiments/085_bearpi_fix_flash/EXPERIMENT.md)、[086 启动](experiments/086_bearpi_fix_serial/EXPERIMENT.md)。069 和 082 双份归档已核验。 |
| D5.3 · 双板固定帧 | 实板通过 | [实验总表](EXPERIMENT_LOG.md)、[双串口验收](SLE_DUAL_BOARD_TEST_PLAN.md#7-日志观测和记录表)。 |
| D5.4 · 数字载荷 | 手按、共存通过，重复复位部分通过 | [手按验证](D5_SLE_COMPATIBILITY.md#d54-手按与共存证据)、[固定帧共存](SLE_DUAL_BOARD_TEST_PLAN.md#d54-共存复测条件)。 |

## 课程倒排建议

| 建议时间 | 目标与证据 |
| --- | --- |
| 12 月 29–31 日 | 单板实验记录至 075，069 恢复包与 076 出厂串口已核，继续跟踪 Q-013。 |
| 1 月 1–3 日 | 复核双板重复复位恢复边界，确认下一阶段范围。 |
| 1 月 4–6 日 | D5.5 获确认后接入 HH-D01，核对远端载荷、预约、签到、暂离及异常确认。 |
| 1 月 7–8 日 | 彩排掉电重连、心跳正常但采样停滞、快照恢复。若业务闭环仍有缺口，用 069 单板完成完整演示，双板只展示已取证的环节。复核材料和恢复步骤。 |
| 1 月 9 日 | 提交并答辩，按证据说明已验证功能与限制。 |

按[课程规格](COURSE_PROJECT_SPEC.md#11-功能验收标准)核对交付项，双板的实物动作、预期状态和取证要求见[答辩彩排](SLE_DUAL_BOARD_TEST_PLAN.md#答辩彩排与验收)。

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
