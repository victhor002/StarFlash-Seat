# 项目路线图

## 当前交接

- **阶段 D2** · 用 `git worktree list` 定位 `feat/seat-rtos-integration`，基于 D1 已提交的 `6505018`（父提交 `1efd4b7`）。先复核未提交源码、测试及文档。2027-01-09 提交并答辩。
- **证据** · [032](experiments/032_seat_flow/EXPERIMENT.md) 的 SF-D2-01 使用 SIMULATED 载荷。WSL2 三种构建各通过 D1 11 组和 D2 8 组，另有 14 个入口模拟用例和目标 GCC 语法检查。[033](experiments/033_seat_build/EXPERIMENT.md) 已完成副本切换与正式构建，549/549，SDK 副本为 SF-D2-01。实板最近验证仍为 [030](experiments/030_buzzer_serial/EXPERIMENT.md) 的 SF-028-01，Q-013 持续。[GPIO10 → SSL BEEP](HARDWARE_BUDGET.md#gpio10-与-ssl-蜂鸣器)，3V3、GND，GPIO07、GPIO09 空置，改线前断电。
- **下一步** · [D-024 业务规则与 D-025 单键方案 A](DECISIONS_AND_OPEN_QUESTIONS.md) 已确认。消抖释放后只执行一次，短于 1 秒执行业务动作，1 秒至不足 3 秒切换模拟载荷，至少 3 秒暂停或恢复采样。按[033 清单](experiments/033_seat_build/artifacts.sha256)核对产品 load_only 两项包、板型、Flash、接线、端口、覆盖范围和恢复方案。028 已在 D2 工作树的 .local/experiments/033_seat_build/previous-028/ 归档。烧录、串口实测及后续阶段分别确认。
- **授权** · D-019 至 D-023 均已使用。后续 BurnTool 界面由用户自行核对，无需发送截图，优先读取工具回显与日志。新下载、重试、恢复、Git 暂存、提交、推送分别授权。Auto burn 关，失败即停。禁止全片擦除、额外 NV 写入和 eFuse 操作。

## 课程 V1.0 进度（2026-12-30）

**阶段 C 已完成 LDR、板载 USER、OLED、GPIO/LED 和 PWM 蜂鸣器独立功能验证。** 实板最近验证版本为 `SF-028-01`。用户确认 1 月 9 日提交并答辩，按本次交接日期推定为 **2027-01-09**。阶段进度以[正式实验](EXPERIMENT_LOG.md)和[决策表](DECISIONS_AND_OPEN_QUESTIONS.md)为准。

| 阶段 | 状态 | 成果或通过条件 |
| --- | --- | --- |
| Phase 1 · SDK 审计 | 文档完成 | [接口、示例和构建树](WS63V102_SDK_AUDIT.md)已定位，具体限制见报告补充。 |
| Phase 2 · 课程工程规划 | 文档完成 | [技术规格](COURSE_PROJECT_SPEC.md)、[实施计划](COURSE_IMPLEMENTATION_PLAN.md)、[基线计划](BASELINE_BUILD_PLAN.md)和[双板计划](SLE_DUAL_BOARD_TEST_PLAN.md)已建立。 |
| Phase 3.1 · sdkv102 基线 | 产品构建与打包完成 | [实验 001 复核](BASELINE_BUILD_RESULT.md)识别旧演示和历史依赖。修正 003、004 的失败后，[实验 005](experiments/005_clean_baseline/EXPERIMENT.md)通过 `hb build`、应用入口及包内容核验。 |
| Phase 3.2 · 烧录与运行 | 007 两轮通过 | 005 下载后[循环重启](experiments/006_baseline_serial/EXPERIMENT.md)。[007 修正版](experiments/007_baseline_scheduler_fix/EXPERIMENT.md)首次下载[超时](experiments/008_scheduler_fix_flash/EXPERIMENT.md)，下一条操作[成功](experiments/009_scheduler_fix_flash/EXPERIMENT.md)。[010 两轮复测](experiments/010_scheduler_fix_serial/EXPERIMENT.md)各捕获 `SF-007-01` 和心跳 1–6，满足至少 3 条的要求。间隔 4.993–5.023 秒，未见处理器异常或意外重启。 |
| 阶段 C · LDR | 013 遮挡响应通过 | [独立 ADC3 候选](experiments/011_ldr_build/EXPERIMENT.md)已归档。已核对[同源供电与接线照片](HARDWARE_BUDGET.md)。[012](experiments/012_ldr_flash/EXPERIMENT.md) 窗口报告下载成功，[D-019](DECISIONS_AND_OPEN_QUESTIONS.md) 已使用。[013](experiments/013_ldr_serial/EXPERIMENT.md) 复位后 336 个连续窗口，两轮遮挡中位数均为 3273.5 mV。其他六段低于量程下限，无法定量分档。 |
| 阶段 C · USER | 018 第二轮与 019 通过 | [014 构建](experiments/014_button_build/EXPERIMENT.md)，[015 单次下载成功](experiments/015_button_flash/EXPERIMENT.md)，D-020 已使用。016、017 各有一个短按窗口无确认，018 首轮多一次实际长按。[最后两轮](experiments/019_button_confirm/EXPERIMENT.md)各 5 次短按、1 次长按，每次一对事件，长按只报一次 LONG。Q-013 持续。 |
| 阶段 C · OLED | 独立显示通过 | [022](experiments/022_oled_serial/EXPERIMENT.md) 两轮各连续 1–6 帧。实物视频可见 A 左、B 右、A 左，过渡时有局部新旧内容共存。 |
| 阶段 C · GPIO/LED | 单路闪烁通过 | [025](experiments/025_led_build/EXPERIMENT.md) 构建通过，[026](experiments/026_led_flash/EXPERIMENT.md) 单次下载成功。[027](experiments/027_led_serial/EXPERIMENT.md) 两轮前七段平均间隔均为 1011.29 ms。用户补采时确认红灯 D1 高有效，三态指示待集成。 |
| 阶段 C · PWM 蜂鸣器 | 短响和停止通过 | [028 构建](experiments/028_buzzer_build/EXPERIMENT.md)、[029 下载](experiments/029_buzzer_flash/EXPERIMENT.md)、[030 两轮串口与现场听感](experiments/030_buzzer_serial/EXPERIMENT.md)。波形待测。 |
| 阶段 D1 · 业务逻辑 | WSL2 模拟通过 | [031 事件与六态](experiments/031_seat_host/EXPERIMENT.md) 覆盖预约、签到、暂离、异常、过期和恢复。实板任务、队列与反馈待接入。 |
| 阶段 D2 · 单板 RTOS | 主机模拟与构建通过 | [032 事件流](experiments/032_seat_flow/EXPERIMENT.md) 覆盖 FIFO、模拟载荷、计时冲突与启动失败。[033](experiments/033_seat_build/EXPERIMENT.md) 已核对入口和两项包，实板 RTOS 运行待验证。 |

## 课程倒排建议（待实施）

| 建议时间 | 目标与证据 |
| --- | --- |
| 12 月 29–31 日 | 两版基线固件与 011 构建证据已归档。跟踪 010 的早期 Flash、IRQ、LittleFS 和任务参数报错。阶段 C 已验证 LDR 自动扫描、板载 USER、OLED、单路 LED 和 PWM 蜂鸣器，详见[实施计划](COURSE_IMPLEMENTATION_PLAN.md)。 |
| 1 月 1–3 日 | 确认分压安全后采集 FSR 空载、物品、坐下和离座样本。若电阻或仪表未到位，载荷验证单列待办。 |
| 1 月 4–6 日 | 联调按键预约、签到、暂离、载荷滤波和六态管理。检查预约超时、异常、采样过期与恢复，记录状态变化和实际使用的课程机制。 |
| 1 月 7–8 日 | 按[课程规格](COURSE_PROJECT_SPEC.md)复查源码、构建、烧录和实测记录。留出 1 月 8 日做断电重启、完整演示彩排和材料核对。 |
| 1 月 9 日 | 提交并答辩，按证据说明已验证功能与限制。 |

课程以按键为预约与签到入口。NFC 后续核实子板角色、可用对端与驱动。双端 SLE 非课程必需，取得第二块独立兼容板后另测发现、读写、通知、断连与重连。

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
