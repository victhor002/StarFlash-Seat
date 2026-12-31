# 已确定决策与待确认事项

2026-12-31 更新。课程范围见 D-005、D-006、D-012，本地静默反馈见 D-040。详细证据见[构建复核](BASELINE_BUILD_RESULT.md)与[烧录准备](experiments/002_baseline_flash/FLASH_PREPARATION.md)。

## A. 已确定决策

| 编号 | 决策 | 原因/备注 |
|---|---|---|
| D-001 | 选题确定为「星闪联座」 | 用户在 2026-12-23 明确决定 |
| D-002 | 项目需兼顾课程大作业、嵌入式竞赛和本科毕设 | 用户明确目标 |
| D-003 | 额外硬件预算目标 100 元以内 | 用户明确约束 |
| D-004 | 已有 HH-D01 和 BearPi-Pico H3863 RevA01 两块独立主控，均已焊排针 | 两板实物已确认，跨板型互通见 Q-004，采购需另行确认 |
| D-005 | 课程 V1.0 管理一个逻辑座位，单板闭环作为保底交付 | 双板优先级按 [D-042](#双板答辩决策) 更新，两种部署分别验收 |
| D-006 | 课程采用按键预约、签到和暂离，NFC 后续扩展 | 用户选择方案 C。优先实现启动、FSR、六态管理及本地反馈。原蜂鸣器提醒由 D-040 取代 |
| D-007 | 后续竞赛版再扩展多个 Server 节点 | 以官方 SDK 实际支持和板卡数量为准 |
| D-008 | 本科毕设围绕多源占用判别和 SLE 多节点可靠性展开 | 形成可实验验证的研究内容 |
| D-009 | 课程作业 V1.0 正式开发基线选择 sdkv102 | 已定位 SLE、ADC、GPIO、I2C、PWM 和 target 配置。实验 005 通过产品层编译和链接核对，外设待实测 |
| D-010 | `Seat_Manager_Task` 是唯一业务状态写入者 | 采样、按键和超时事件由任务入队，显示读取快照。过期或离线优先于释放座位 |
| D-011 | 实验 001 保留作原生构建对照，Phase 3.2 验证实验 005 的固件和单板启动 | 001 包含旧 OLED 演示。烧录、运行、外设和课程验收分项取证 |
| D-012 | 1 月 9 日提交并答辩。五项知识点按实际用途尽量体现，课程不强制集齐 | D3 交接确认 2027 年。五项为 ADC、定时器、信号量、消息队列、互斥锁 |
| D-013 | 用户确认旧 OLED 演示程序无需保留 | 实验 002 的覆盖范围见 D-017 |
| D-014 | 用户确认只有一片 FSR402B 长尾裸片，无调理模块、独立电阻和万用表。已有面包板与杜邦线 | HH-D01 初始仅接 USB，数字演示接线见 D-031。商家资料见 [D3.1 核查](D3_FSR_HARDWARE.md) |
| D-015 | 授权独立 SDK 副本、项目最小应用、构建配置、`hb build`、固件检查及记录 | [实验 005](experiments/005_clean_baseline/EXPERIMENT.md)通过，候选标识 `SF-005-01`。烧录、Git 提交和推送分别确认 |
| D-016 | 用户选择 A，HH-D01 仅用于课程实验和示例，没有需要保留的个人配置或数据 | 用户明确无需备份个人配置或数据，接受演示恢复方案 |
| D-017 | 2026-12-29 用户授权[实验 002](experiments/002_baseline_flash/EXPERIMENT.md)一次 005 完整包 normal 烧录，已执行 | 范围包括根参数所在首扇区、分区表、SSB、主备 flashboot、应用和 16 KiB 运行 NV。禁止全片擦除及 eFuse 操作 |
| D-018 | 2026-12-29 用户授权同一块 HH-D01 一次 `SF-007-01` 完整包 normal 烧录，沿用情况 A、D-017 的覆盖范围与恢复方案。禁止全片擦除及 eFuse 操作 | 工具记录[008 超时](experiments/008_scheduler_fix_flash/EXPERIMENT.md)后又有[009 成功](experiments/009_scheduler_fix_flash/EXPERIMENT.md)。第二次触发方式未知，未见独立授权记录。后续写入须另行授权 |
| D-019 | 2026-12-30 用户允许原厂 ADC 驱动内部只读出厂校准参数。电气核验通过后，授权当前 HH-D01 一次 `SF-011-01` 的 `ws63-liteos-app_load_only.fwpkg` normal 烧录，仅加载 Loader 并覆盖应用，估算映射范围 `[0x230000, 0x37A000)` | [011 镜像清单](experiments/011_ldr_build/EXPERIMENT.md)对应 SHA-256 `f34a440b7d6af4e4f08209ad4a9eb90d2cef3940b0a3dcc3a84510ddaea8a0f5`。[实验 012](experiments/012_ldr_flash/EXPERIMENT.md) 已使用该次授权，工具报告成功。禁止全片擦除、额外 NV 写入、独立 eFuse 操作及任何 eFuse 写入。关闭 Auto burn，失败立即停止，重试或恢复另行授权 |
| D-020 | 2026-12-30 用户明确授权[实验 015](experiments/015_button_flash/EXPERIMENT.md)，当前 HH-D01 单次手动 normal 下载 `SF-014-01` 两项包 `ws63-liteos-app_load_only.fwpkg`，加载 Loader、仅覆盖应用，估算映射 `[0x230000, 0x379000)`。成功后进行 016 串口和 USER 验证 | [014 清单](experiments/014_button_build/artifacts.sha256) 对应 SHA-256 `6bc7fa3eb54a5f429422c87b4ae5b1f945eb93d5fec4d8d83cb2e970d69f711b`。关闭 Auto burn，禁止全片擦除、额外 NV 写入和 eFuse 操作。失败即停，重试或恢复另取授权。015 已使用本次授权，窗口报告下载成功 |
| D-021 | 2026-12-30 用户明确授权[实验 021](experiments/021_oled_flash/EXPERIMENT.md)，同一 HH-D01、COM6、921600，单次手动 normal 下载 SF-020-01 的 ws63-liteos-app_load_only.fwpkg。加载 Loader、仅覆盖应用，估算映射 [0x230000, 0x37A000) | [020 清单](experiments/020_oled_build/artifacts.sha256) 对应 SHA-256 da5cbb73c05fb58eaf76289996cee86b31a5ac42f1a75d5e1b42ac7da033b4e5。Auto burn 关、Auto disconnect 开。禁止全片擦除、额外 NV 写入和 eFuse 操作。失败即停，重试或恢复另取授权。工具报告成功，D-021 已使用 |
| D-022 | 2026-12-30 用户确认三线接法，授权[实验 026](experiments/026_led_flash/EXPERIMENT.md) 在当前 HH-D01 上手动 normal 下载一次 SF-025-01 的 ws63-liteos-app_load_only.fwpkg，仅加载 Loader、覆盖应用，估算映射 [0x230000, 0x379000)。成功后允许实验 027 串口及 LED 验证 | [025 清单](experiments/025_led_build/artifacts.sha256) 对应 SHA-256 `534fc2fc083ef9511b109cf8f8aae0e39a8e4a8488892b48ff2216dfda2bb64f`。Auto burn 关。禁止全片擦除、额外 NV 写入和 eFuse 操作。失败即停，重试或恢复另取授权。单次授权已使用，026 成功，实测见 [027](experiments/027_led_serial/EXPERIMENT.md) |
| D-023 | 2026-12-30 用户确认断电改线 3V3、GND、GPIO10 → SSL BEEP，GPIO07 和 GPIO09 空置。授权[实验 029](experiments/029_buzzer_flash/EXPERIMENT.md) 在当前 HH-D01 上使用 BurnTool 5.0.39、WS63、COM6、921600，Auto burn 关，手动 normal 一次下载 SF-028-01 两项包。成功后允许实验 030 串口和蜂鸣器验证 | [028 清单](experiments/028_buzzer_build/artifacts.sha256) 的 load_only 包 SHA-256 4e9ca2cab193b29696ac1da544a9fb564c65f1aead2ad98c41113f1447612bc1，仅加载 Loader、覆盖应用，估计映射 [0x230000, 0x37A000)。禁止全片擦除、额外 NV 写入和 eFuse 操作。失败即停，重试或恢复另取授权。单次授权已使用，029 下载成功 |
| D-024 | 2026-12-30 用户确认 Q-010 三项均选 A。预约 30 秒，暂离 20 秒。未申请暂离就稳定空载转异常，稳定空载后须按键确认解除 | 签到不延长预约，暂离期内先稳定空载再稳定有载才返回。到期时新鲜稳定空载释放、稳定有载转异常，过期或失联优先离线。见[课程规格 §7.3](COURSE_PROJECT_SPEC.md#73-d1-课程演示规则) |
| D-025 | 2026-12-30 用户确认 D2 采用方案 A，单个 USER 按键按时长分派。短于 1 秒执行业务动作，1 秒至不足 3 秒切换模拟空载与有载，至少 3 秒暂停或恢复采样 | 按消抖确认的按下与释放时刻计时，仅在释放时执行一个动作。业务按 D-024 判定。时长边界见[实验 032](experiments/032_seat_flow/EXPERIMENT.md)，[035](experiments/035_seat_serial/EXPERIMENT.md) 观察到三档动作，操作时用倒计时区分停采和切换载荷。 |
| D-026 | 2026-12-30 用户授权[实验 034](experiments/034_seat_flash/EXPERIMENT.md) 同一 HH-D01、COM6、921600、BurnTool 5.0.39 手动 normal 一次下载 SF-D2-01 产品 load_only 两项包，成功后进行 [035](experiments/035_seat_serial/EXPERIMENT.md) COM6 115200 8N1 串口启动和六态验证 | [033 清单](experiments/033_seat_build/artifacts.sha256) SHA-256 cc84050cfca6d9371b9f946dfacf0e58d6e8160cd2aaae9b2e50462195e6d1a6，加载 Loader，仅覆盖应用，估算映射 [0x230000, 0x37B000)。Auto burn 关、Auto disconnect 开。禁止全片擦除、额外 NV 写入和 eFuse 操作，失败即停。工具报告成功，授权已使用，重试或恢复另取授权 |
| D-027 | 用户确认 D3 引脚 A、三电阻 ADC 设计及 REAL 按键 C。课设优先裸片手按演示，免座垫安装，不做预算 | FSR 独占 GPIO10，ADC3 预案须先电测。原 BEEP 迁至 GPIO02 的计划由 D-040 取消。REAL 短按业务，长按预留，故障独立配置。ADC 电测、开发与实物操作另行确认 |
| D-028 | 2026-12-30 用户同意优先试 GPIO10 普通内部上拉的数字压力开关，开发独立采集应用 | [036](experiments/036_fsr_gpio_host/EXPERIMENT.md) 只做主机验证和静态检查。 |
| D-029 | 2026-12-30 用户授权修改 SDK 副本并执行 `hb build`，切换到 SF-D3-GPIO-01 FSR_DIGITAL | [037](experiments/037_fsr_gpio_build/EXPERIMENT.md) 已完成。D2 归档可供恢复，下载、接线、上电和采集另行确认 |
| D-030 | 2026-12-30 授权 [038](experiments/038_fsr_gpio_flash/EXPERIMENT.md) 同一 HH-D01、WS63、COM6、921600、BurnTool 5.0.39 单次手动 normal 下载 SF-D3-GPIO-01 产品 load_only 两项包，成功后 [039](experiments/039_fsr_gpio_serial/EXPERIMENT.md) 串口启动验证 | [037 清单](experiments/037_fsr_gpio_build/artifacts.sha256) SHA-256 `1278b657784e58b78271c20114083e421cc247b14bf1061ddef235ceb68a8830`。加载 Loader，仅覆盖应用，估算映射 `[0x230000, 0x37A000)`。Auto burn 关、Auto disconnect 开，禁止全片擦除、额外 NV 写入和 eFuse 操作。失败即停。下载成功，授权已使用，重试或恢复另取授权 |
| D-031 | 2026-12-30 用户同意单片 FSR 断电接线、上电和手按测试 | [040](experiments/040_fsr_gpio_press/EXPERIMENT.md) 沿用 038 固件，GPIO10 普通上拉，裸片接 GPIO10 与 GND。三轮按放及复验通过。D3.3 和 D3.4 另行确认 |
| D-032 | 2026-12-30 用户同意进入 D3.3 数字载荷判定与主机测试 | [041](experiments/041_fsr_load_host/EXPERIMENT.md) 已完成。按下 400 ms、松开 160 ms 是依据 040 选取的手按试验值。D3.4 业务接入另行确认 |
| D-033 | 2026-12-31 用户同意进入 D3.4 真实载荷业务集成 | [042](experiments/042_seat_real_host/EXPERIMENT.md) 已将 GPIO10 数字判定接入 D1 与 D2 的任务和队列，沿用 D-027 短按方案。主机验证完成。副本切换、产品构建、下载与串口测试另行确认 |
| D-034 | 2026-12-31 用户同意修改 SDK 副本并执行 D3.4 真实业务版 hb build | [043](experiments/043_seat_real_build/EXPERIMENT.md) 已归档 037，切换到 starflash_seat 的 real 模式，构建和静态核查通过。单次下载、串口及手按验证另行确认 |
| D-035 | 2026-12-31 用户同意 D3.4 真实业务版烧录、串口及手按闭环验证 | [043](experiments/043_seat_real_build/artifacts.sha256) 产品 load_only 两项包，HH-D01、WS63、COM6、921600，手动 normal 单次，仅加载 Loader 和覆盖应用，估计映射 [0x230000, 0x37B000)。Auto burn 关，禁止全片擦除、额外 NV 写入和 eFuse 操作，失败即停。[044](experiments/044_seat_real_flash/EXPERIMENT.md) 单次下载成功，[045](experiments/045_seat_real_serial/EXPERIMENT.md) 两次复位均在 447 ms 进入 FREE。[046](experiments/046_seat_real_press/EXPERIMENT.md) 手按六态闭环通过，[047](experiments/047_seat_real_edges/EXPERIMENT.md) 分段补测按住复位、点按、恢复原预约及暂离有载到期。单次写入授权已使用 |
| D-036 | 2026-12-31 用户要求开展 D4.1 OLED 实时业务显示集成 | [048](experiments/048_seat_oled_host/EXPERIMENT.md) 接入真实 FSR 的 real_oled 选版，独立显示任务读快照。主机验证通过。SDK 副本切换与正式构建待确认，下载须另行授权 |
| D-037 | 2026-12-31 用户授权实验 049 备份并修改 SDK 副本、同步 D4.1 源码及正式 hb build | [049](experiments/049_seat_oled_build/EXPERIMENT.md) 归档 043、同步 12 件文件、构建 real_oled 并完成静态与封包核验。新下载须另行授权 |
| D-038 | 2026-12-31 已由 D-039 取代。用户曾授权本项目常规烧录，完成核对后直接执行，免逐次确认 | 用于实验 050。当前 HH-D01 只用核对过的产品 load_only 两项包，normal 单次，关闭 Auto burn。需要复位时提示按 RST。禁止全片擦除、额外 NV 写入和 eFuse 操作。失败即停，重试或恢复另行授权。Git 暂存、提交、推送仍分别授权 |
| D-039 | 2026-12-31 用户撤销 D-038，今后亲自操作烧录、重试与恢复写入 | Codex 负责构建核验和提供下载候选。用户告知完成或工具记录确认成功后，端口释放即直接开始对应测试实验。[052](experiments/052_seat_oled_live/EXPERIMENT.md) 使用 050 已写入的 049 固件完成四轮联调 |
| D-040 | 2026-12-31 用户选择图书馆静默方案 A。减少对周围读者的干扰，暂离用户也可能听不到座位端提醒 | D4.2 用 SSL 红黄绿灯指示状态，OLED 显示详情。取消业务蜂鸣器及 GPIO02 迁移，保留 [028–030 独立 PWM 实验](experiments/030_buzzer_serial/EXPERIMENT.md)。LED 调光可选，SLE 远程上报留待后续。[六态映射](COURSE_PROJECT_SPEC.md#74-图书馆静默反馈) |
| D-041 | 2026-12-31 用户批准 D4.2 右槽整插实验，优先 EXB_3863_V0 三板整插 | 独立 real_slot，FSR 数字手按改 P02，允许 BEEP 随板接入，P10 保持下拉输入。红 11、黄 07、绿 08，沿用 D-040 静默和六态规则。仅此模式调整 D-027 接线，保留 [055 五线版](experiments/055_seat_led_build/EXPERIMENT.md)。[切换方法](HARDWARE_BUDGET.md#d42-静默三色指示) |

### 双板答辩决策

| 编号 | 2026-12-31 用户确认 | 对实施的影响 |
| --- | --- | --- |
| D-042 | 方案 B，分布式座位检测列为 1 月 9 日答辩重要目标，HH-D01 单板交付保底 | 更新 D-005 的双板优先级。保留 D-040 静默反馈和 D-041 整插版 069。固定帧通过后验证远端 FSR 采集及业务，见[双板计划](SLE_DUAL_BOARD_TEST_PLAN.md) |
| D-043 | 角色 A，HH-D01 为 SLE Central/Client，BearPi-Pico H3863 RevA01 为 SLE Server | 小熊派采集唯一一片 FSR402B 并上报。HH-D01 负责 USER、六态、OLED 和 SSL。远端失联或采样过期进入 `OFFLINE`，恢复需新鲜样本，断链重连还需新会话快照 |
| D-044 | SDK 路线 A，优先核实现有 `sdkv102` 对小熊派的适配，兼容性确认后尽量共用开发环境 | 两板分别核包。若证据不足，列出缺口，再由用户决定是否采用小熊派 SDK。适配与实测结果归 Q-004 |
| D-045 | 用户确认当前 HH-D01 为 COM6，BearPi 为 COM7，两根 Type-C 数据线可同时使用 | [076](experiments/076_bearpi_factory_serial/EXPERIMENT.md) 两端枚举 OK，每次实验重新核对角色与端口 |
| D-046 | 小熊派原固件保留方案 A，先记录出厂启动并核实恢复途径，后续可用于项目 | 076 已记录出厂启动。恢复范围由 D-048 更新，D-039 适用于两板 |
| D-047 | 小熊派优先用普通 GPIO 内部上拉验证 FSR 数字手按 | [候选与面包板](D5_SLE_COMPATIBILITY.md#数字载荷与面包板)待确认，ADC 独立电测和取证 |
| D-048 | 用户确认课设推进优先，恢复小熊派出厂固件改为可选 | 保留 076 出厂记录，以通过 [086 两轮 RST](experiments/086_bearpi_fix_serial/EXPERIMENT.md) 的 082 作为同板应用回退基线。排除 [081](experiments/081_bearpi_serial/EXPERIMENT.md) 启动失败的 078。HH-D01 保留 069。用户亲自决定并执行下载、重试和恢复 |

## B. 待核实事项

| 编号 | 问题 | 为什么重要 | 推荐验证方法 |
|---|---|---|---|
| Q-001 | 已识别 HH-D01，实板还有哪些信息待确认？ | 规格书列出 HH-SPARK_WS63E、4 MB Flash、CH340K。用户插拔确认 COM6，010 已验证应用启动 | PCB 修订、Flash ID 和实际容量按实物或工具结果登记。[硬件清单](HARDWARE_BUDGET.md) |
| Q-002 | 答辩是否需要现场编译？ | 影响演示时间及环境准备 | 如有书面要求再核对。产品构建已使用 `hb build`，见[基线计划](BASELINE_BUILD_PLAN.md) |
| Q-003 | 已解决（构建层）· 旧适配路径与 OLED 演示如何隔离？ | 单改产品应用仍会遇到 SDK 固定库清单 | 见 D-015。复查 005 的 GN、库来源、链接命令、MAP 和包内容，运行验证归入 Phase 3.2 |
| Q-004 | 双板固定帧及 GP10 共存已验证，重复复位自动恢复部分通过 | [112–116](EXPERIMENT_LOG.md) 通过。109 + 129 的十次小熊派受控复位中七次自动恢复。131、137、139 第二轮在配对阶段达重试上限，141 四轮恢复 | 仅 HH RST 后 133、138、140 均恢复。gen=4、8 均有成败，连续拒绝根因与安全间隔未知。保留当前库版本依赖，见[共存实测](SLE_DUAL_BOARD_TEST_PLAN.md#d54-共存复测条件)。配对持久化与回退写入未验证 |
| Q-005 | 已关闭 · FSR 与 BEEP 共用 GPIO10 | 旧版 028 将该脚设为 PWM 输出 | 055 五线版 GPIO10 由 FSR 独占，SSL BEEP 留空。D-041 整插版 FSR 独占 GPIO02。独立实验接线见 [028](experiments/028_buzzer_build/EXPERIMENT.md) |
| Q-006 | 同款额定及分压能否满足 ADC 条件？ | 三电阻方案已选，缺独立电阻和万用表 | [RP-C18.3-LT 尺寸接近](D3_FSR_HARDWARE.md)，核实梳形、端子与激励条件，实测分压后再接 ADC |
| Q-007 | 后续 NFC 选何种对端和交互方向？ | 参考图 U1 为 FM11NC08I，手册描述通道/标签角色，主动读卡能力缺少依据 | 扩展时核实实物、对端、CSN/IRQ、实际 I²C 地址和驱动 |
| Q-008 | PIR 子板能否接到独立座位节点？ | 决定多源感知是否需要另购传感器 | 检查接口、电压和安装位置 |
| Q-009 | SLE 连接数和角色配置的实际上限？ | 决定多座位规模 | 按实际 SDK 文档、Kconfig 和官方例程核实 |
| Q-010 | 已解决 · 演示时限、未申请离座与异常解除方式如何选择？ | 见 D-024，三项均选 A | [031 主机模拟](experiments/031_seat_host/EXPERIMENT.md) 已覆盖。实际采样窗口和过期参数待 FSR 标定 |
| Q-011 | 已解决（授权）· 是否接受恢复方案并授权一次 005 全包 normal 烧录？ | 见 D-016、D-017。套件 OLED 包仅作演示恢复候选，无法找回个性化 NV | [BurnTool 配置及镜像表](experiments/002_baseline_flash/FLASH_PREPARATION.md)已核对。实际下载与启动分别见实验 002、006 |
| Q-012 | 已复测 · 调度锁修正后 006 的初始化读异常是否复现？ | [010 两轮](experiments/010_scheduler_fix_serial/EXPERIMENT.md)均进入调度器并输出 `SF-007-01` 和连续心跳 1–6，未复现读异常 | 观察窗口各约 35 秒，长期稳定性另测 |
| Q-013 | 010 中早期 Flash、IRQ、LittleFS 和空任务句柄报错如何影响 ADC？ | [011 静态复核](experiments/011_ldr_build/EXPERIMENT.md) 发现 007 和 011 的 LittleFS 均选零长度分区 `0x33`，任务 11 为 `radar_demo` 空入口。IRQ 53、46 与 ADC 的 72 分属不同外设 | [013](experiments/013_ldr_serial/EXPERIMENT.md) 注册成功，336 个窗口 IRQ 增量均为正，未见序号断档和意外重启。[016–019](experiments/019_button_confirm/EXPERIMENT.md) 七次启动仍见同组告警，USER 任务持续运行。[022](experiments/022_oled_serial/EXPERIMENT.md) 两轮 OLED 仍有同组告警，均连续报帧。[027](experiments/027_led_serial/EXPERIMENT.md) 两轮同组告警仍在，GPIO 输出连续。[030](experiments/030_buzzer_serial/EXPERIMENT.md) 两轮同组告警持续，短响与停止通过。[035](experiments/035_seat_serial/EXPERIMENT.md) 五次启动同组告警持续，D2 四任务初始化和六态业务可观察。[039](experiments/039_fsr_gpio_serial/EXPERIMENT.md) 两次启动同组告警持续，GPIO10 空引脚采集连续。[045](experiments/045_seat_real_serial/EXPERIMENT.md) 至 [047](experiments/047_seat_real_edges/EXPERIMENT.md) 真实版复位仍见告警，四任务初始化及业务转换可观察。Flash ID、持久化、重复注册来源及两条空句柄优先级告警仍待查 |
| Q-014 | DCL 脱离底板后，PHO_RES 能否安全接入 HH-D01 的 GPIO10 / ADC3？ | [实物针位](HARDWARE_BUDGET.md)已核对，原槽 GPIO09 与 R11 上拉有冲突。照片无法给出实测电压 | VDDIO 与 DCL 上拉按图同源。三张接线照片中六个针位相符，未见其他供电或负载。013 已观察到两轮遮挡升高与恢复回落，其余状态低于量程下限。通断与电压极值未独立测量 |
| Q-015 | 已解决（授权）· 011 的一次应用包下载和原厂 ADC 校准项内部只读 | 见 D-019，单次下载以 Q-014 电气核验通过为前提 | 012 已执行。任何重试或恢复写入均需另行授权 |
| Q-016 | 已验证（逻辑响应）· 板载 USER 输入、消抖和重复性 | S2 接 GPIO13，R18 外部上拉。GPIO04 启动高电平可能使 JTAG 占用 GPIO13。[014](experiments/014_button_build/EXPERIMENT.md) 通过 7 组主机模拟 | [016–019 汇总](experiments/019_button_confirm/EXPERIMENT.md) 记录 40 对事件，确认间隔 39–41 ms。最后两轮各 5 短 1 长，按下低、释放高，长按单报。016 首轮一窗口无 RAW 原因未定，机械抖动波形未测 |
| Q-017 | OLED 子板能否按 0x3C 稳定刷新？ | [022](experiments/022_oled_serial/EXPERIMENT.md) 两轮串口各通过 6 帧，独立视频显示 A 左、B 右、A 左。短时功能通过，过渡帧可见局部新旧内容 | 缺同框逐帧对照。[051](experiments/051_seat_oled_serial/EXPERIMENT.md) 指令写入无应答，[052](experiments/052_seat_oled_live/EXPERIMENT.md) 同版复测连续 86 帧成功，用户确认五种在线状态及两种倒计时。[053](experiments/053_seat_oled_reset/EXPERIMENT.md) 三次 RST 首帧均在 470 ms，实屏均确认 FREE。上拉、地址选阻、波形与长时稳定性未测。底板及 UART1 日志共用问题另核 |
| Q-018 | GPIO07 能否控制独立 SSL 红灯？ | [设计核对](HARDWARE_BUDGET.md#gpio07-与红绿灯板)预期高有效。SSL 图纸和套件表针号方向不同，UART2 可占用 GPIO07 | [025](experiments/025_led_build/EXPERIMENT.md) 构建通过。已核 SSL VER.A 正反面与三线照片，用户已确认接线。[027](experiments/027_led_serial/EXPERIMENT.md) 两轮未见复用变化。补采时用户确认低灭高亮，单路验证通过，集成时避开 UART2_RXD |
| Q-019 | GPIO10 / PWM2 能否让独立 SSL B1 短响后停止？ | [028](experiments/028_buzzer_build/EXPERIMENT.md) 按 80 MHz PLL 推算约 2700 Hz，API 固定返回 40 MHz | [030](experiments/030_buzzer_serial/EXPERIMENT.md) 两轮均一声短响后安静，停组、GPIO 低回读和延时复查通过。实际波形、频率和电平待仪器验证 |
| Q-020 | 已确定 · REAL 模式 USER 交互 | 035 时长操作易混淆 | D-027 选 C，见[演示脚本](D3_FSR_PLAN.md) |
| Q-021 | V154 窗口活性、手按分离度与延迟能否支撑演示？ | 两槽可能夹旧值，断线可似空载 | 松手、按压、保持和释放，按独立采集、回放和实板业务取证 |
| Q-022 | 已验证常规手按 · GPIO10 普通内部上拉能否分辨手按和释放？ | 梳形外观、双公针，具体料号待核。轻压有短暂释放，开路也可读高 | [039](experiments/039_fsr_gpio_serial/EXPERIMENT.md) 空引脚稳定为高。[040](experiments/040_fsr_gpio_press/EXPERIMENT.md) 三轮按放及复验完整，轻压与复位准备阶段出现 60–80 ms 短暂释放。[041](experiments/041_fsr_load_host/EXPERIMENT.md) 主机回放过滤已知短脉冲。[046](experiments/046_seat_real_press/EXPERIMENT.md) 四次按住确认 420–640 ms，松开 180 ms。[047](experiments/047_seat_real_edges/EXPERIMENT.md) 记录短触过滤及按压未保持的情形。小熊派 [125](experiments/125_bearpi_fsr_disconnect/EXPERIMENT.md) 开路与松手同高，[127](experiments/127_bearpi_fsr_stable/EXPERIMENT.md) 三轮通过 |
| Q-023 | 已验证 · SSL 三路灯和 FSR、USER、OLED 共用 HH-D01 | EXB 三板整插出现空载异常。保留主控和 OLED 整插，SSL [五线接底板](HARDWARE_BUDGET.md#d42-静默三色指示)，BEEP 留空 | [062](experiments/062_seat_led_polarity/EXPERIMENT.md) 逐色、[063](experiments/063_seat_led_live/EXPERIMENT.md) 四轮、[065](experiments/065_seat_led_stale/EXPERIMENT.md) 过期熄灯与恢复通过。未见 UART2 抢占，其他动态绑定未测 |

## C. 需要谨慎对待的说法

- 「SLE 最多 8 路」不能脱离配置条件引用。WS63 官方硬件资料写明默认最多 4 条 SLE link，可选 8 条且与 BLE 共享连接数；需要按 SDK 与 BLE 使用情况验证。
- 「压力 + PIR 能识别人和书包」不成立。最多只能改善状态判别，不能保证识别真实身份或物体类型。
- 「节点断线后座位为空」不成立。应显示 OFFLINE/数据过期。
- 课程按键签到仅演示业务流程。后续 NFC 使用本地匿名映射，卡片标识无法单独证明身份。
- 「使用了互斥锁/信号量就有创新」不成立。必须说明并发问题、使用位置和测试证据。
- 所有准确率、延迟、丢包率、功耗数据都必须来自实测。
