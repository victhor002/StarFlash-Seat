# 项目路线图

## 当前交接

- **D3.4 真实业务版构建通过** · `feat/fsr-load-sensing` 从 D2 `9091033` 新建。硬件 `1efd4b7` → D1 `6505018` → D2 构建 `5d98d9e` → 034、035 已提交。2027-01-09 提交并答辩。SDK 副本已构建 `SF-D3-REAL-01 FSR`（源码 `c2a5bfd`），实板最近下载为 `SF-D3-GPIO-01 FSR_DIGITAL`（源码 `0bbe499`），D2 备用版为 `SF-D2-01 SIMULATED`。
- **证据** · [032](experiments/032_seat_flow/EXPERIMENT.md) 三种主机配置各通过 D1 11 组、D2 8 组，另有 14 个入口模拟用例和目标 GCC 语法检查。[033 构建](experiments/033_seat_build/EXPERIMENT.md) 549/549，[034 单次下载](experiments/034_seat_flash/EXPERIMENT.md)成功。[035](experiments/035_seat_serial/EXPERIMENT.md) 四段采集、五次复位，分段验证六态、两种到期和停采恢复。Q-013 启动告警持续。[036](experiments/036_fsr_gpio_host/EXPERIMENT.md) 新增 SF-D3-GPIO-01 FSR_DIGITAL，三配置主机模拟、目标语法和 D1/D2 回归通过。[037](experiments/037_fsr_gpio_build/EXPERIMENT.md) 547/547，核对唯一入口、GPIO10 普通上拉与[九项产物](experiments/037_fsr_gpio_build/artifacts.sha256)。[038](experiments/038_fsr_gpio_flash/EXPERIMENT.md) 手动 normal 单次下载成功。[039](experiments/039_fsr_gpio_serial/EXPERIMENT.md) 两轮空引脚验证各 16 条 RELEASED，平均采样间隔 20 ms，跳变和断档均为 0。[040](experiments/040_fsr_gpio_press/EXPERIMENT.md) 三轮按放及复验通过，最长 10.421 s，按住复位首报 PRESSED。[041](experiments/041_fsr_load_host/EXPERIMENT.md) 三套主机配置通过数字判定、040 报告回放和回归，目标 GCC 语法通过。[042](experiments/042_seat_real_host/EXPERIMENT.md) 已接入 GPIO10 与六态业务。三配置各 8 套测试通过，目标语法及独立 GN 三模式选择通过，复核 037 和 033 清单。[043](experiments/043_seat_real_build/EXPERIMENT.md) real 模式 550/550，核对四任务、GPIO10 普通上拉、唯一入口及[九项产物](experiments/043_seat_real_build/artifacts.sha256)。
- **器材与范围** · 用户确认只有一片长尾 FSR 裸片，无调理模块、独立电阻和万用表，HH-D01 由 USB 供电，FSR 两脚接 J6-9 GPIO10 和 J6-4 GND。课设优先手按演示，免座垫安装和预算。D-027 确认 GPIO10/ADC3、未来 GPIO02/PWM2、三电阻 ADC 设计、REAL 按键 C。D2 演示沿用 D-024、025。
- **下一步** · 待确认 043 产品 load_only 两项包单次手动 normal 下载、串口和实板手按闭环。先断电拆 FSR，核对 HH-D01、WS63、COM6、921600 与 043 包（1,386,196 B，SHA-256 `2ffbba1552cccbf1fc7dacfbcb20a4eeacfdc646dcef5bcc583a1cc5838e65b4`）。仅加载 Loader、覆盖应用，估计映射 `[0x230000, 0x37B000)`。串口 115200 8N1。037 恢复归档在 D3 工作树 `.local/experiments/043_seat_real_build/previous-037/`，033 在 037 的 previous-033/，028 在 D2 的 033 归档中。
- **授权** · D-019 至 D-023、D-026、D-030 单次下载均已使用。D-028 独立应用开发与 D-029 副本切换和构建已完成。D-030 空引脚启动验证已完成。D-031 断电接线、上电与手按测试已执行。D-032、D-033 主机开发与测试已完成。D-034 已完成真实版副本切换和构建。后续 BurnTool 界面由用户自行核对，无需发送截图，优先读取工具回显与日志。新下载、重试、恢复、Git 暂存、提交、推送分别授权。Auto burn 关，失败即停。禁止全片擦除、额外 NV 写入和 eFuse 操作。

## 课程 V1.0 进度（2026-12-30）

**阶段 C 已完成 LDR、板载 USER、OLED、GPIO/LED 和 PWM 蜂鸣器独立功能验证。** 实板最近验证版本为 `SF-D2-01 SIMULATED`。用户确认 **2027-01-09** 提交并答辩。阶段进度以[正式实验](EXPERIMENT_LOG.md)和[决策表](DECISIONS_AND_OPEN_QUESTIONS.md)为准。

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
| 阶段 D1 · 业务逻辑 | WSL2 模拟通过 | [031 事件与六态](experiments/031_seat_host/EXPERIMENT.md) 覆盖预约、签到、暂离、异常、过期和恢复。D2 复用该状态机。 |
| 阶段 D2 · 单板 RTOS | 实板模拟载荷六态验证完成 | [032 事件流](experiments/032_seat_flow/EXPERIMENT.md)、[033 构建](experiments/033_seat_build/EXPERIMENT.md)、[034 下载](experiments/034_seat_flash/EXPERIMENT.md)、[035 串口](experiments/035_seat_serial/EXPERIMENT.md)。队列饱和与同刻冲突仅有主机证据。 |
| 阶段 D3 · 真实载荷 | 真实业务版构建通过 | [039 空引脚](experiments/039_fsr_gpio_serial/EXPERIMENT.md)、[040](experiments/040_fsr_gpio_press/EXPERIMENT.md) 手按已实测。[041](experiments/041_fsr_load_host/EXPERIMENT.md) 数字判定已在主机回放。[042](experiments/042_seat_real_host/EXPERIMENT.md) 已接入业务，[043](experiments/043_seat_real_build/EXPERIMENT.md) 正式构建通过，RTOS 实板闭环待验。独立 ADC 另议。 |

## 课程倒排建议（待实施）

| 建议时间 | 目标与证据 |
| --- | --- |
| 12 月 29–31 日 | 两版基线固件与 011 构建证据已归档。跟踪 010 的早期 Flash、IRQ、LittleFS 和任务参数报错。阶段 C 已验证 LDR 自动扫描、板载 USER、OLED、单路 LED 和 PWM 蜂鸣器，详见[实施计划](COURSE_IMPLEMENTATION_PLAN.md)。 |
| 1 月 1–3 日 | 按确认的输入方式及安全条件验证裸片手按、保持与释放，单列 FSR ADC 验收进度。 |
| 1 月 4–6 日 | 4 日按实测做判定回放，5–6 日争取完成 RTOS 真载荷六态、停采恢复与多次复位。见[验收取证计划](D3_FSR_PLAN.md)。 |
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
