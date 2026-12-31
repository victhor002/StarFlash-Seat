# 实验记录总表

本文件只登记已经执行并保存证据的正式实验。未执行的烧录、串口启动和硬件功能验证不计入构建成功结论。 [D3.1 电气设计](D3_FSR_HARDWARE.md)仅为准备工作，正式电测及后续实验执行时再核对最新编号。

实验 002 沿用预留编号。005 构建后依次执行 002 烧录和 006 串口验证。007 修正后构建 `SF-007-01`，同一 BurnTool 会话的两条下载记录分别编号 008、009，随后 010 复测启动。一次授权与两条工具记录的差异见 [D-018](DECISIONS_AND_OPEN_QUESTIONS.md)。

| 编号 | 日期 | 实验 | 实际结果 | 证据目录 | 限制 |
| --- | --- | --- | --- | --- | --- |
| 001 | 2026-12-28 | WS63V102 `ws63-liteos-app` 原生基线构建 | 构建命令退出码 0，ELF、MAP 和 FWPkg 均生成 | `docs/experiments/001_baseline_build/` | 未烧录，未采集串口启动日志，未进行硬件运行验证 |
| 002 | 2026-12-29 | HH-D01 烧录 005 全包 | BurnTool 5.0.39，COM6、921600、normal，7 项，21:34:30–21:35:12，工具报告成功 | [实验 002](experiments/002_baseline_flash/EXPERIMENT.md) · [镜像清单](experiments/002_baseline_flash/FLASH_PREPARATION.md) | 已存操作日志、主日志与截图。未回读 Flash，启动见 006 |
| 003 | 2026-12-29 | 隔离副本首次 `hb build` | 退出 255，任务函数缺返回语句，应用编译失败 | [实验 003](experiments/003_clean_baseline/EXPERIMENT.md) | 未生成应用库或固件包 |
| 004 | 2026-12-29 | 修正返回值并检查 SDK 链接 | 退出 255，应用已归档，缺 `libfsmanager_static.a`，链接清单还引用旧 OLED 库 | [实验 004](experiments/004_clean_baseline/EXPERIMENT.md) | 未生成应用 ELF、MAP 或固件包 |
| 005 | 2026-12-29 | 最小应用产品构建及静态核验 | 退出 0，547/547，入口指向项目应用，两处 FWPkg 一致 | [实验 005](experiments/005_clean_baseline/EXPERIMENT.md) · [校验清单](experiments/005_clean_baseline/artifacts.sha256) | 保留 SDK 警告，后续烧录见 002 |
| 006 | 2026-12-29 | 005 下载后两轮串口启动 | COM6、115200、8N1。两轮各 35.014 秒，均在初始化调度检查时发生读异常并重启，启动标识和心跳均为 0 | [实验 006](experiments/006_baseline_serial/EXPERIMENT.md) | 验收失败，已留存原始字节和时间戳。复位按键时刻未单独采集 |
| 007 | 2026-12-29 | 启动时加调度锁并构建 `SF-007-01` | `hb build` 退出 0，547/547。入口三条路径模拟检查通过，前六项镜像与 005 一致，签名应用增加 64 字节 | [实验 007](experiments/007_baseline_scheduler_fix/EXPERIMENT.md) · [校验清单](experiments/007_baseline_scheduler_fix/artifacts.sha256) | 未独立验签。后续下载见 008、009 |
| 008 | 2026-12-29 | 007 首次下载 | COM6、921600，22:07:38–22:08:12，失败，错误码 14。窗口提示 `Wait SELoader ACK overtime` | [实验 008](experiments/008_scheduler_fix_flash/EXPERIMENT.md) | 可能部分写入，具体扇区及超时根因未知 |
| 009 | 2026-12-29 | 007 第二条下载记录 | COM6、921600，22:08:25–22:08:57，7 项，BurnTool 报告成功 | [实验 009](experiments/009_scheduler_fix_flash/EXPERIMENT.md) | 触发方式未确认，未回读 Flash |
| 010 | 2026-12-29 | 007 两次 RST 串口复测 | COM6、115200、8N1，两轮各 1 条启动标识、连续心跳 1–6，10 个间隔均值 5009.2 ms，未见循环重启 | [实验 010](experiments/010_scheduler_fix_serial/EXPERIMENT.md) | 启动及心跳通过。早期 Flash、IRQ、LittleFS 和任务参数错误待查 |
| 011 | 2026-12-29 | HH-D01 独立 LDR 自动扫描构建 `SF-011-01` | `hb build` 退出 0，547/547。入口、V154、两项包和全包已核对，21 项主机模拟通过，007 已归档 | [实验 011](experiments/011_ldr_build/EXPERIMENT.md) · [校验清单](experiments/011_ldr_build/artifacts.sha256) | GPIO10 / ADC3 方案。未独立验签，构建时未上板，下载见 012 |
| 012 | 2026-12-30 | `SF-011-01` 两项包 normal 下载 | COM6、921600，窗口显示一段 `StartBurn`、`0x149840`、`All images burn successfully`，D-019 已使用 | [实验 012](experiments/012_ldr_flash/EXPERIMENT.md) | `StartBurn` 前有两条 `Load Fail!`。optLog 仅记启停，未回读 Flash。串口见 013 |
| 013 | 2026-12-30 | `SF-011-01` 启动与 DCL 四种光照两轮验证 | ADC3 注册成功，复位后序号 1–336，无 INVALID。板端平均间隔 540.021 ms，两轮遮挡各 19 个稳态 IN，中位数均 3273.5 mV | [实验 013](experiments/013_ldr_serial/EXPERIMENT.md) | 其他六段均低于量程下限。两槽独立新鲜度、绝对电压未验证，Q-013 告警仍在 |
| 014 | 2026-12-30 | HH-D01 独立 USER 按键构建 `SF-014-01` | `hb build` 退出 0，547/547。唯一入口、GPIO V150、两项包与恢复包核对通过，主机模拟 7 组通过 | [实验 014](experiments/014_button_build/EXPERIMENT.md) · [清单](experiments/014_button_build/artifacts.sha256) | 未独立验签。构建时未下载、未采集实板按键，后续授权见 D-020 |
| 015 | 2026-12-30 | HH-D01 下载 `SF-014-01` 两项包 | COM6、921600、normal。窗口一段 StartBurn，应用 0x148EC0，All images burn successfully。D-020 已使用 | [实验 015](experiments/015_button_flash/EXPERIMENT.md) | 未回读 Flash，optLog 缺逐项结果，实板见 016–019 |
| 016 | 2026-12-30 | SF-014-01 启动与板载 USER 两轮验证 | 两轮 5、6 对 PRESS/RELEASE，LONG 各一次，22 个边沿跨 40 ms 确认 | [实验 016](experiments/016_button_serial/EXPERIMENT.md) | 首轮第 2 个短按窗口无 RAW，另两次在完成标记后才收到事件，原因未定 |
| 017 | 2026-12-30 | 同一应用只读复测 | 两轮 6、5 对，LONG 各一次。次轮首个低样本 20 ms 后已读高，未生成按键事件 | [实验 017](experiments/017_button_repeat/EXPERIMENT.md) | 未达两轮各 6 对。采样间隔无法确定物理脉宽，Q-013 仍在 |
| 018 | 2026-12-30 | 提示松开，两轮只读复测 | 各 6 对，第一轮两次按住超过 1 秒，各一次 LONG。第二轮 5 短 1 长，符合计划 | [实验 018](experiments/018_button_guided/EXPERIMENT.md) | 首轮第一短按实际确认 3821 ms，未按提示完成 5 短 1 长 |
| 019 | 2026-12-30 | 同样提示单轮补采 | 与 018 第二轮连续两轮均 5 短 1 长，各 6 对，LONG 均在 PRESS 后 1000 ms 仅报一次。019 一次低候选在第三个采样点反转，未多报 | [实验 019 及汇总](experiments/019_button_confirm/EXPERIMENT.md) | 逻辑响应通过，机械抖动与软硬件去抖贡献未量化，Q-013 持续 |
| 020 | 2026-12-30 | HH-D01 独立 OLED 构建 `SF-020-01` | `hb build` 退出 0，547/547。V150、唯一入口、两项包和三版恢复包已核对。主机模拟 6 帧及 278 个故障位置通过 | [实验 020](experiments/020_oled_build/EXPERIMENT.md) | 未独立验签。实板见 021、022 |
| 021 | 2026-12-30 | HH-D01 手动下载 SF-020-01 两项包 | COM6、921600、normal。窗口一段 StartBurn，应用 0x149740，All images burn successfully。D-021 已使用 | [实验 021](experiments/021_oled_flash/EXPERIMENT.md) | optLog 仅记启停，未回读 Flash |
| 022 | 2026-12-30 | SF-020-01 独立 OLED 串口与画面 | 两轮复位各连续 1–6 帧，前六帧平均间隔 2141.6、2144.4 ms。独立视频显示 A 左、B 右、A 左 | [实验 022](experiments/022_oled_serial/EXPERIMENT.md) | 视频与串口分时采集，过渡帧有新旧内容共存。Q-013 持续 |
| 023 | 2026-12-30 | GPIO07 独立 LED 首次构建 SF-023-01 | SDK 封包后产品 phone_parts_list 在 535/547 失败，hb 退出 255 | [实验 023](experiments/023_led_build/EXPERIMENT.md) | 单步复跑成功，原因未定，排除本包 |
| 024 | 2026-12-30 | 隔离重建 SF-024-01 | hb 退出 0，547/547。SDK flashboot 的 GENERAT_MEM 退出 139，flashboot.mem 为空 | [实验 024](experiments/024_led_rebuild/EXPERIMENT.md) | 内存统计单独复跑成功，原因未定，排除本包 |
| 025 | 2026-12-30 | HH-D01 GPIO07 独立输出 SF-025-01 | hb 退出 0，547/547，三个 SDK 子目标、封包、唯一入口、V150 和主机模拟通过 | [实验 025](experiments/025_led_build/EXPERIMENT.md) · [清单](experiments/025_led_build/artifacts.sha256) | 未独立验签。用户已确认三线接法。下载与实测见 026、027 |
| 026 | 2026-12-30 | HH-D01 手动 normal 下载 SF-025-01 两项包 | COM6、921600，窗口一段 StartBurn，应用 0x148E00，All images burn successfully，D-022 已使用 | [实验 026](experiments/026_led_flash/EXPERIMENT.md) | optLog 仅记启停，未回读 Flash |
| 027 | 2026-12-30 | SF-025-01 两轮复位及 SSL 红灯 D1 观察 | 两轮连续 1–10、1–9，前七段各平均 1011.29 ms。补采 130–145，用户确认低灭高亮至少三次完整亮灭 | [实验 027](experiments/027_led_serial/EXPERIMENT.md) | 初次两轮未看清，实物依据为补采时现场观察。Q-013 持续，未测电压 |
| 028 | 2026-12-30 | GPIO10 / PWM2 独立蜂鸣器 SF-028-01 | hb 退出 0，547/547，三个 SDK 子目标、封包、唯一入口、V151 和主机模拟通过 | [实验 028](experiments/028_buzzer_build/EXPERIMENT.md) · [清单](experiments/028_buzzer_build/artifacts.sha256) | 用户已确认断电改线，授权见 D-023。028 未实测发声、停止或波形 |
| 029 | 2026-12-30 | HH-D01 手动 normal 下载 SF-028-01 两项包 | 窗口末帧一次 StartBurn、应用 0x1496C0、All images burn successfully，D-023 已使用 | [实验 029](experiments/029_buzzer_flash/EXPERIMENT.md) | 未回读 Flash，实板见 030 |
| 030 | 2026-12-30 | SF-028-01 两轮复位及 SSL B1 短响观察 | 两轮各一声短响，随后安静。软件窗口均为 138 ms，3010 ms 后低回读通过 | [实验 030](experiments/030_buzzer_serial/EXPERIMENT.md) | Q-013 持续。频率、占空比和声长未用仪器测量 |
| 031 | 2026-12-30 | D1 单座位 SeatEvent 与六态状态机 WSL2 模拟 | GCC C11 优化版与 ASan/UBSan 版各通过同一组 11 项测试，覆盖超时冲突、离线恢复与异常确认 | [实验 031](experiments/031_seat_host/EXPERIMENT.md) | 主用策略已按 D-024 确认。未验证实板采样或 RTOS 联调 |
| 032 | 2026-12-30 | D2 SF-D2-01 单板事件流主机模拟、SDK 只读预检 | 三种主机配置各通过 D1 11 组、D2 8 组。入口模拟 14 例与目标 GCC 语法检查通过，028 清单匹配 | [实验 032](experiments/032_seat_flow/EXPERIMENT.md) | SIMULATED 载荷，实验后确认单键方案 A（D-025）。未构建固件、烧录或实测 |
| 033 | 2026-12-30 | D2 单板 RTOS 应用 SF-D2-01 正式构建 | hb build 退出 0，549/549。三个 SDK 子目标、唯一入口、四任务、OSAL 调用和两处封包核验通过 | [实验 033](experiments/033_seat_build/EXPERIMENT.md) · [九项清单](experiments/033_seat_build/artifacts.sha256) | SIMULATED 载荷。028 已归档，实板仍为 030 验证的 SF-028-01。烧录与串口待授权，Q-013 持续 |
| 034 | 2026-12-30 | HH-D01 手动 normal 下载 SF-D2-01 产品两项包 | 操作日志一条成功，窗口末帧一次 StartBurn，应用 0x14A600，D-026 已使用 | [实验 034](experiments/034_seat_flash/EXPERIMENT.md) | 未回读 Flash，启动和业务见 035 |
| 035 | 2026-12-30 | SF-D2-01 SIMULATED 单板 RTOS 六态串口验证 | 五次复位四任务初始化成功，分段验证预约、签到、入座、暂离返回、两种到期、异常确认及停采恢复 | [实验 035](experiments/035_seat_serial/EXPERIMENT.md) | 前三段脚本中止，第四段计时补采完成。Q-013 持续，真实 FSR 待标定 |
| 036 | 2026-12-30 | SF-D3-GPIO-01 FSR_DIGITAL 独立 GPIO10 采集主机模拟 | 三配置通过，GN 格式和目标 GCC 语法、依赖检查通过。D1/D2 优化版 11/8 组通过 | [实验 036](experiments/036_fsr_gpio_host/EXPERIMENT.md) | 合成输入。关闭泄漏检查，未构建固件或实测手按 |
| 037 | 2026-12-30 | SF-D3-GPIO-01 FSR_DIGITAL 独立采集正式构建 | hb build 547/547，唯一入口、GPIO10 输入和上拉、九项产物与两处封包核对通过 | [实验 037](experiments/037_fsr_gpio_build/EXPERIMENT.md) | D2 已归档。未烧录，真实手按待测 |
| 038 | 2026-12-30 | HH-D01 手动 normal 下载 SF-D3-GPIO-01 产品两项包 | 末帧一次 StartBurn，应用 0x149040，工具报告成功，D-030 已使用 | [038](experiments/038_fsr_gpio_flash/EXPERIMENT.md) | optLog 仅记启停，未回读 Flash。启动见 039 |
| 039 | 2026-12-30 | SF-D3-GPIO-01 FSR_DIGITAL 空引脚串口验证 | 两次复位各 16 条 RELEASED，跳变与断档均为 0，平均轮询间隔 20 ms | [039](experiments/039_fsr_gpio_serial/EXPERIMENT.md) | Q-013 持续。真实手按待测 |
| 040 | 2026-12-30 | SF-D3-GPIO-01 单片 FSR 手按 | 三轮按放及复验完整，最长保持 10.421 s，按住复位首报 PRESSED。97 条报告无断档 | [040](experiments/040_fsr_gpio_press/EXPERIMENT.md) | 轻压和复位准备期间短暂释放 60–80 ms。Q-013 持续 |
| 041 | 2026-12-30 | D3.3 GPIO 数字载荷判定、040 报告回放及主机回归 | 97 条报告、23 个完整区间，4 段短低与 3 段短高被过滤。三配置下 D1、D2、入口和 GPIO 回归及目标语法通过 | [041](experiments/041_fsr_load_host/EXPERIMENT.md) | 试验值，非逐次实板记录。业务队列和整机时序待测 |
| 042 | 2026-12-31 | D3.4 GPIO10 接入六态业务与 RTOS 主机验证 | 三配置各 8 套通过，含真实、故障、模拟入口，截止与失效冲突，目标语法和独立 GN 选版检查通过 | [042](experiments/042_seat_real_host/EXPERIMENT.md) | 真实模式使用合成电平。产品构建和实板闭环待验 |
| 043 | 2026-12-31 | D3.4 SF-D3-REAL-01 FSR 真实载荷业务正式构建 | real 模式 hb build 550/550，四任务、唯一入口、GPIO10 输入上拉、三子目标及两处封包核对通过 | [043](experiments/043_seat_real_build/EXPERIMENT.md) · [清单](experiments/043_seat_real_build/artifacts.sha256) | 037 已归档，实板下载及六态联调待验 |
| 044 | 2026-12-31 | SF-D3-REAL-01 FSR 单次 normal 下载 | BurnTool 在 COM6 报告成功，应用 0x14AB80，操作日志和窗口均已核实 | [044](experiments/044_seat_real_flash/EXPERIMENT.md) | 首次读取窗口时已完成，未回读 Flash |
| 045 | 2026-12-31 | 真实业务版空引脚启动 | 2 次 RST，四任务正常初始化，均在 447 ms 从 OFFLINE 进入 FREE | [045](experiments/045_seat_real_serial/EXPERIMENT.md) | Q-013 仍在，高电平与开路无法区分 |
| 046 | 2026-12-31 | 单片 FSR 与 USER 六态实板闭环 | 9 次按键业务动作全接受，暂离返回、两种异常及解除、预约与暂离空载到期均通过，分别耗时 30001、20001 ms | [046](experiments/046_seat_real_press/EXPERIMENT.md) | 真实数字手按，未注入停采 |
| 047 | 2026-12-31 | 真实业务版边界补测 | 分段验证按住复位、短触过滤、恢复原预约和有载暂离 20011 ms 转异常，最终确认至 FREE | [047](experiments/047_seat_real_edges/EXPERIMENT.md) | 前三段提示流程中止，第四段完成，非连续录制 |
| 048 | 2026-12-31 | D4.1 OLED 实时业务显示集成 | 三配置通过六态、计时、新鲜度、046 的 110 条管理摘要回放和 1409 个写故障位置测试。GN 四模式与 RISC-V 对象检查通过 | [048](experiments/048_seat_oled_host/EXPERIMENT.md) | 主机模拟，产品构建、刷新耗时和实屏联调待验 |
| 049 | 2026-12-31 | D4.1 SF-D4-OLED-01 FSR 正式构建 | real_oled 模式 hb build 552/552，唯一入口、五任务、I2C1 V150、静态内存与两处封包核验通过 | [049](experiments/049_seat_oled_build/EXPERIMENT.md) · [九项清单](experiments/049_seat_oled_build/artifacts.sha256) | 043 已归档。未独立验签，实板下载、运行栈和实屏联调待验 |
| 050 | 2026-12-31 | SF-D4-OLED-01 FSR 单次 normal 下载 | BurnTool CLI、COM6、921600，加载 Loader 并写入应用 0x14C080。控制台、操作日志和主日志均报告成功 | [050](experiments/050_seat_oled_flash/EXPERIMENT.md) | 未回读 Flash。CLI 改写的工具默认芯片已恢复为 WS63，启动与实屏验证另记 |
| 051 | 2026-12-31 | SF-D4-OLED-01 FSR 单次复位串口核验 | 五任务创建成功，456 ms 转 FREE。OLED 命令写入返回 0x80001314，显示退出后业务继续 | [051](experiments/051_seat_oled_serial/EXPERIMENT.md) | 0 帧，Q-013 持续。同版复测见 052 |
| 052 | 2026-12-31 | D4.1 OLED 与 USER、FSR 四轮联调 | 用户确认五种在线画面和两种倒计时。86 帧均与业务摘要吻合，预约 30011 ms、暂离 20011 ms 到期回 FREE | [052](experiments/052_seat_oled_live/EXPERIMENT.md) | OFFLINE 仅见串口，051 应答错误未复现，Q-013 持续 |
| 053 | 2026-12-31 | 049 固件三次 RST 与 OLED 实屏 | 3/3 均在 456 ms 进入 FREE，470 ms 首帧，逐轮实屏确认 | [053](experiments/053_seat_oled_reset/EXPERIMENT.md) | 051 ACK 错误 0/3，根因未定，Q-013 持续 |
| 054 | 2026-12-31 | D4.2 三色反馈主机与目标编译 | 三组十套回归、每组 11 项联合场景、OLED 故障回放、五模式目标检查通过 | [054](experiments/054_seat_led_host/EXPERIMENT.md) | GPIO 和故障均用桩模拟 |
| 055 | 2026-12-31 | D4.2 SF-D4-LED-01 FSR 正式构建 | real_led 553/553，七单元、六任务、唯一入口、包与 049 归档通过 | [055](experiments/055_seat_led_build/EXPERIMENT.md) · [九项清单](experiments/055_seat_led_build/artifacts.sha256) | 未独立验签，实板另验 |
| 056 | 2026-12-31 | D4.2 下载前核对 | 055、049 回退、WS63 配置、Windows 包和端口核对通过 | [056](experiments/056_seat_led_preflight/EXPERIMENT.md) | 只读，未写板 |
| 057 | 2026-12-31 | 下载前串口版本核验 | 复位仍为 SF-D4-OLED-01，采集按版本检查中止 | [057](experiments/057_seat_led_serial/EXPERIMENT.md) | 未验证 LED |
| 058 | 2026-12-31 | 用户手动写入 SF-D4-LED-01 | COM6、921600、normal、两项包，窗口和操作日志成功 | [058](experiments/058_seat_led_flash/EXPERIMENT.md) | 未回读，Auto burn 勾选值未独立取证 |
| 059 | 2026-12-31 | 055 启动与三路复用 | 六任务，07/02/08 均模式 0，284 ms OFF、473 ms GREEN、497 ms OLED 首帧 | [059](experiments/059_seat_led_serial/EXPERIMENT.md) | 目视 Cancel，Q-013 持续 |
| 060 | 2026-12-31 | EXB 左中右三板整插 | 空载 GPIO10 持续低，ABNORMAL，实物红常亮黄闪 | [060](experiments/060_seat_led_lights/EXPERIMENT.md) | 第二次手动 RST 后停止，逐灯未通过 |
| 061 | 2026-12-31 | 只移除右槽 SSL 对照 | GPIO10 恢复高，464 ms FREE，OLED 实屏确认 | [061](experiments/061_seat_led_isolate/EXPERIMENT.md) | 干扰与右槽相关，具体网络待测 |
| 062 | 2026-12-31 | SSL 五线逐灯确认 | 三色高有效，用户确认五项亮灭、互斥和静默，异常红路记录间隔 990–1000 ms | [062](experiments/062_seat_led_polarity/EXPERIMENT.md) | 无仪器波形 |
| 063 | 2026-12-31 | 五线四轮联调 | 90 帧、41 条灯色回读，预约 30011 ms、暂离 20011 ms，实屏与灯色均确认 | [063](experiments/063_seat_led_live/EXPERIMENT.md) | Q-013 持续，启动离线另验 |
| 064 | 2026-12-31 | 带载复位与恢复 | 启动全灭、异常红慢闪、确认恢复绿灯，均目视通过 | [064](experiments/064_seat_led_offline/EXPERIMENT.md) | OFFLINE 有写屏记录，未目视看到 |
| 065 | 2026-12-31 | 运行期样本过期 | 两次 DATA_STALE，LED 样本年龄 1010/1000 ms 离线，恢复 FREE 绿灯 | [065](experiments/065_seat_led_stale/EXPERIMENT.md) | 全灭目视确认，OFFLINE 文字未看见 |
| 066 | 2026-12-31 | 载荷待定熄灯补测 | 8 次待定均回读 OFF，恢复 FREE 绿灯 | [066](experiments/066_seat_led_recovery/EXPERIMENT.md) | 本轮未再次触发运行期离线 |
| 067 | 2026-12-31 | 右槽选版与主机回归 | 六模式 GN 与目标编译，五线 33/33、整插 45/45 | [067](experiments/067_seat_slot_host/EXPERIMENT.md) | 引脚对应和静默待实板 |
| 068 | 2026-12-31 | 右槽版首次产品构建 | SDK 打包后产品层 Python 段错误，退出 255 | [068](experiments/068_seat_slot_build/EXPERIMENT.md) | 排除产物，重建见 069 |
| 069 | 2026-12-31 | 整插版全量重建 | 553/553，七单元、六任务、唯一入口及两项包核验通过 | [069](experiments/069_seat_slot_rebuild/EXPERIMENT.md) | 上电和实物另验 |
| 070 | 2026-12-31 | 整插版下载前核对 | 069 的 96 项、两项包和 055 恢复包通过，COM6 正常 | [070](experiments/070_seat_slot_preflight/EXPERIMENT.md) | 先移除 SSL 和 FSR |
| 071 | 2026-12-31 | 用户单次下载整插版 | BurnTool 成功，COM6 断开，应用长度 0x14C840 | [071](experiments/071_seat_slot_flash/EXPERIMENT.md) | 启动另验 |
| 072 | 2026-12-31 | 整插版空槽启动 | 六任务，P02 上拉、P10 和 P11 下拉读低，471 ms FREE | [072](experiments/072_seat_slot_serial/EXPERIMENT.md) | 灯路仅核对锁存 |
| 073 | 2026-12-31 | SSL 整插逐灯与复位观察 | 三色单亮、红慢闪、互斥及静默通过，FSR 改 P02 | [073](experiments/073_seat_slot_lights/EXPERIMENT.md) | 用户复位时见红灯短亮 |
| 074 | 2026-12-31 | 三板整插四轮业务联调 | 87 帧与 36 条灯色通过，预约 30001 ms、暂离 20001 ms | [074](experiments/074_seat_slot_live/EXPERIMENT.md) | Q-013 持续 |
| 075 | 2026-12-31 | 整插版快点过期与恢复 | 两次样本满 1000 ms 熄灯，均恢复 FREE 和绿灯 | [075](experiments/075_seat_slot_offline/EXPERIMENT.md) | OFFLINE 文字有写屏记录，用户未看见 |
| 076 | 2026-12-31 | BearPi RevA01 出厂串口只读采集 | COM7 一次 RST，744 B，SSB、Flashboot 初始化成功，flashboot 1.10.102 | [076](experiments/076_bearpi_factory_serial/EXPERIMENT.md) | 早期 0x80001341，应用、实物 Flash 和恢复镜像待核 |
| 077 | 2026-12-31 | BearPi 路线 A 原生独立构建 | Flashboot、Loader 成功，应用因 LFS 开关残留缺 littlefs_adapt.h，退出 1 | [077](experiments/077_bearpi_build/EXPERIMENT.md) | 未生成应用包，保留失败现场 |
| 078 | 2026-12-31 | BearPi 最小应用独立重建与核包 | 新副本关闭 LFS，退出 0，SF-D5-BEARPI-01 唯一入口，两项包 1310740 B，头 CRC 与载荷摘要通过 | [078](experiments/078_bearpi_rebuild/EXPERIMENT.md) | 镜像签名字段为摘要加零，实物、NV 和恢复待核，未下载或启动 |
| 079 | 2026-12-31 | BearPi 首次应用下载前核对 | D-048 课设优先，078 两项包 WSL 与 Windows 哈希一致，CH340 COM7 枚举 OK | [079](experiments/079_bearpi_preflight/EXPERIMENT.md) | 实物分区和 NV 状态未读回，下载和启动见 080、081 |
| 080 | 2026-12-31 | BearPi 用户首次写入 078 | COM7、921600、normal、两项包，工具确认单次成功 | [080](experiments/080_bearpi_flash/EXPERIMENT.md) | 未回读 Flash，Auto burn 勾选值未独立取证 |
| 081 | 2026-12-31 | BearPi 078 启动失败 | COM7 捕获 36 组一致异常，BearPiBoot 读 0x5702C014 后循环复位，标识 0 次 | [081](experiments/081_bearpi_serial/EXPERIMENT.md) | 首轮提前停止，排除 078 |
| 082 | 2026-12-31 | BearPi 改用独立 SRAM 计数 | SF-D5-BEARPI-02，正式重建退出 0，独立两项包 1310164 B，主机和两端核包通过 | [082](experiments/082_bearpi_boot_fix/EXPERIMENT.md) | 下载和启动见 083–086 |
| 083 | 2026-12-31 | BearPi 082 下载记录一 | COM7，工具报告失败，错误码 17 | [083](experiments/083_bearpi_flash_error17/EXPERIMENT.md) | 起点同 080，结束时有串口未打开警告，写入范围未知 |
| 084 | 2026-12-31 | BearPi 082 下载记录二 | COM7、921600，工具报告失败，错误码 4 | [084](experiments/084_bearpi_flash_error4/EXPERIMENT.md) | 未取得当时窗口，失败阶段待查 |
| 085 | 2026-12-31 | BearPi 082 用户下载成功 | COM7、921600、normal、两项包，工具和用户确认成功 | [085](experiments/085_bearpi_fix_flash/EXPERIMENT.md) | Auto burn 勾选值和实际擦除范围未独立核实 |
| 086 | 2026-12-31 | BearPi 082 两轮 RST | 每轮唯一 SF-D5-BEARPI-02，复位后 84 + 66 条连续心跳，未见额外复位 | [086](experiments/086_bearpi_fix_serial/EXPERIMENT.md) | 两轮 boot=1，平台告警保留，SLE 未测 |
| 087 | 2026-12-31 | D5.3 双角色固定帧主机模拟 | 优化与 ASan/UBSan 两配置各两角色通过，5 套单板回归通过 | [087](experiments/087_sle_host/EXPERIMENT.md) | SDK 头文件和主机桩，未上板 |
| 088 | 2026-12-31 | BearPi Server 原生构建 | SF-D5-BEARPI-SERVER-01，唯一入口，两项包 1315156 B，Windows 与 WSL 哈希一致 | [088](experiments/088_sle_server/EXPERIMENT.md) | 广播与收发待测 |
| 089 | 2026-12-31 | HH-D01 Client 产品构建 | SF-D5-HH-CLIENT-01，549/549，唯一入口，两项包 1386708 B，双端哈希复核 | [089](experiments/089_sle_client/EXPERIMENT.md) | 扫描、发现与通信待测 |
| 090 | 2026-12-31 | 小熊派写入 088 | COM7、normal，用户操作，工具报告一次成功 | [090](experiments/090_sle_server_flash/EXPERIMENT.md) | 启动见 091 |
| 091 | 2026-12-31 | 小熊派 088 独立启动 | 单次 RST，服务添加成功，属性注册 0x80006003，操作位 0x10D 超界 | [091](experiments/091_sle_server_boot/EXPERIMENT.md) | 未开始广播 |
| 092 | 2026-12-31 | 小熊派 Server 02 修正构建 | 改用 0x0D，主机和原生重建通过，两项包 1315156 B | [092](experiments/092_sle_server_ops/EXPERIMENT.md) | 启动和广播另验 |
| 093 | 2026-12-31 | 小熊派下载 092 | COM7、921600、normal，工具报告成功 | [093](experiments/093_sle_server_flash/EXPERIMENT.md) | 未回读 |
| 094 | 2026-12-31 | Server 02 独立启动 | 属性和描述符注册通过，板时 209 ms 广播回调成功 | [094](experiments/094_sle_server_boot/EXPERIMENT.md) | 待 Client 扫描确认 |
| 095 | 2026-12-31 | HH-D01 下载 089 | COM6、921600、normal，工具报告成功 | [095](experiments/095_sle_client_flash/EXPERIMENT.md) | 未回读 |
| 096 | 2026-12-31 | Client 独立启动 | 注册 ID 1，187 ms 扫描回调成功，目标断电 | [096](experiments/096_sle_client_boot/EXPERIMENT.md) | Q-013 持续 |
| 097 | 2026-12-31 | Client 先启动后复接 Server | 7 代配对、发现、写入和通知双端对应。读回句柄 0 被过滤，6 次超时后重连 | [097](experiments/097_sle_client_first/EXPERIMENT.md) | 完整通过 0，需改 Client |
| 098 | 2026-12-31 | Client 02 修正读回 | 在途请求校验与主机回归通过，549/549，产品两项包 1386900 B | [098](experiments/098_sle_client_read/EXPERIMENT.md) | 收发待测 |
| 099 | 2026-12-31 | HH-D01 下载 098 | COM6、921600、normal，工具成功 | [099](experiments/099_sle_client_flash/EXPERIMENT.md) | 未回读 |
| 100 | 2026-12-31 | Server 先运行，Client 02 启动 | 33/33，主动断开至重连 1760 ms，至第二组完成 2125 ms | [100](experiments/100_sle_server_first/EXPERIMENT.md) | 初始 pair=1 |
| 101 | 2026-12-31 | 固定帧连续验证 | 64/64，写间隔均值 1114.492 ms，整组均值 72.328 ms | [101](experiments/101_sle_frames/EXPERIMENT.md) | 72 s 窗口 |
| 102 | 2026-12-31 | 通信中小熊派 RST | 重新连接后 10 次配对拒绝，Client 停止重试 | [102](experiments/102_sle_server_rst/EXPERIMENT.md) | 自动恢复失败 |
| 103 | 2026-12-31 | 拒绝后 HH-D01 RST | 恢复配对，29/29 完整匹配 | [103](experiments/103_sle_client_rst/EXPERIMENT.md) | 人工干预 |
| 104 | 2026-12-31 | Client 03 受限停启 | 主机和 549/549 通过，产品两项包 1387348 B | [104](experiments/104_sle_client_recover/EXPERIMENT.md) | 待实测 |
| 105 | 2026-12-31 | HH-D01 下载 104 | COM6、921600、normal，工具成功 | [105](experiments/105_sle_client_flash/EXPERIMENT.md) | 未回读 |
| 106 | 2026-12-31 | Client 03 通信中 RST | 小熊派 760 ms 后重播，复位后 17/17 | [106](experiments/106_sle_client_recover_boot/EXPERIMENT.md) | Server RST 另测 |
| 107 | 2026-12-31 | 小熊派 RST 复验 | Client 自动停启后配对成功，3 次 MTU 等待超时 | [107](experiments/107_sle_server_rst_retest/EXPERIMENT.md) | 自动恢复失败 |
| 108 | 2026-12-31 | Client 04 构建失败 | 主机通过，链接后生成 .du 报 139，hb 退出 255 | [108](experiments/108_sle_client_callbacks/EXPERIMENT.md) | 无候选 |
| 109 | 2026-12-31 | Client 04 隔离重建 | 双角色、单板回归及 549/549 通过，产品两项包 1387412 B | [109](experiments/109_sle_client_rebuild/EXPERIMENT.md) | 回调补注册依赖当前 SDK 内部符号 |
| 110 | 2026-12-31 | HH-D01 下载 109 | COM6、921600、normal，工具成功 | [110](experiments/110_sle_client_flash/EXPERIMENT.md) | 未回读 |
| 111 | 2026-12-31 | Client 04 独立启动 | 187 ms 扫描回调成功，复位后无匹配 | [111](experiments/111_sle_client_only/EXPERIMENT.md) | 小熊派暂时断电 |
| 112 | 2026-12-31 | Client 04 先运行，复接小熊派 | 首组、主动重连及后续共 27/27 | [112](experiments/112_sle_client_first/EXPERIMENT.md) | Server 短连接 0x1C，COM7 开头截断 |
| 113 | 2026-12-31 | 通信中小熊派 RST | 自动停启、补注册和重新发现，断开后 3785 ms 完成首组，恢复段 23/23 | [113](experiments/113_sle_server_recovery/EXPERIMENT.md) | 一次配对拒绝，重发 39 |
| 114 | 2026-12-31 | 通信中 HH-D01 RST | 小熊派先运行，断开后 760 ms 重播，1500 ms 接受连接，22/22 | [114](experiments/114_sle_client_recovery/EXPERIMENT.md) | 复位后序号从 1 开始 |
| 115 | 2026-12-31 | 小熊派 RST 重复验证 | 断开后 4125 ms 完成首组，恢复段 19/19 | [115](experiments/115_sle_server_repeat/EXPERIMENT.md) | 一次配对拒绝，重发 39 |
| 116 | 2026-12-31 | 最终组合连续传输 | 242 s，217/217，序号 255→0→1，整组均值 70.452 ms | [116](experiments/116_sle_continuous/EXPERIMENT.md) | 双端原始字节按窗口核对 |
| 117 | 2026-12-31 | 小熊派 GPIO 采集与判定主机验证 | 三配置、040 回放、五套单板及双角色回归通过 | [117](experiments/117_bearpi_fsr_host/EXPERIMENT.md) | 首次归档脚本混用 092 与 109 共享文件，改按各自快照复核通过 |
| 118 | 2026-12-31 | 小熊派独立数字采集构建 | SF-D5-BEARPI-FSR-01，唯一入口，原生两项包 1312532 B | [118](experiments/118_bearpi_fsr_build/EXPERIMENT.md) | 含停采及失败诊断，Windows 和 WSL 核包通过 |
| 119 | 2026-12-31 | 用户下载 118 | COM7、921600、normal，工具记录成功 | [119](experiments/119_bearpi_fsr_flash/EXPERIMENT.md) | Auto burn 勾选值未独立读取 |
| 120 | 2026-12-31 | 小熊派 GP10 空脚两次 RST | 7816 次真实读数均高，模拟停采和失败后均用 160 ms 重新稳定 | [120](experiments/120_bearpi_fsr_open/EXPERIMENT.md) | 空脚也可判 EMPTY，实片与共存另验 |
| 121 | 2026-12-31 | 实片手按与保持偏差 | 4682 次，3 个稳定低段，短低段未触发 | [121](experiments/121_bearpi_fsr_press/EXPERIMENT.md) | 正常第 2 轮全高，第 3 轮未保持 |
| 122 | 2026-12-31 | 三轮按放与长按复测 | 4223 次，5 个稳定低段，最长连续低 13.301 s | [122](experiments/122_bearpi_fsr_repeat/EXPERIMENT.md) | 前两轮各两段，末段高至少 14.880 s |
| 123 | 2026-12-31 | 短触和带载复位初测 | 3643 次，两次启动均从高开始，末段有两次完整响应 | [123](experiments/123_bearpi_fsr_edges/EXPERIMENT.md) | 指定短触与复位前未采到低，待实测触发复验 |
| 124 | 2026-12-31 | 实测触发短触与带载复位 | 4 次短低均过滤，重启首样低，412 ms 判有载，松手 160 ms 判空载 | [124](experiments/124_bearpi_fsr_trigger/EXPERIMENT.md) | 复位前调整出现分段，松手后 20 ms 回跳 |
| 125 | 2026-12-31 | 实片断电拆离后开路对照 | 复位后 1006 次均高，173 ms 确认 EMPTY | [125](experiments/125_bearpi_fsr_disconnect/EXPERIMENT.md) | 开路与接片松手无法区分 |
| 126 | 2026-12-31 | 断电复接和三轮响应 | 2599 次，第三轮连续未定 1001 ms 后失效，重建用 400 ms | [126](experiments/126_bearpi_fsr_reconnect/EXPERIMENT.md) | 真实跳变，无超长间隔，重复性复测 |
| 127 | 2026-12-31 | 三轮连续手按复验 | 1969 次，三轮 400 ms 判有载、最终高后 160 ms 判空载 | [127](experiments/127_bearpi_fsr_stable/EXPERIMENT.md) | 末轮首次转高到判空载含回跳共 260 ms |
| 128 | 2026-12-31 | 共存选版主机复核 | 双采集选版、SLE 三配置、五套单板和回退材料通过 | [128](experiments/128_bearpi_fsr_sle_host/EXPERIMENT.md) | 模拟采样 126 s 共存版无注入 |
| 129 | 2026-12-31 | 共存版原生构建 | SF-D5-BEARPI-FSR-SLE-01，唯一入口，1317844 B | [129](experiments/129_bearpi_fsr_sle_build/EXPERIMENT.md) | 双侧核包，定时注入关闭 |
| 130 | 2026-12-31 | 129 下载记录一 | COM7 工具成功，22:10:38 | [130](experiments/130_bearpi_fsr_sle_flash/EXPERIMENT.md) | 第二条另见 132 |
| 131 | 2026-12-31 | 共存空脚首次复位 | 复位前 49 组，65 在途，复位后 GP10 恢复 | [131](experiments/131_bearpi_fsr_sle_open/EXPERIMENT.md) | HH 十次配对拒绝达重试上限，实测在 132 之后 |
| 132 | 2026-12-31 | 补登 129 下载记录二 | COM7 工具成功，22:21:10 | [132](experiments/132_bearpi_fsr_sle_second_flash/EXPERIMENT.md) | 同一包两次记录，原因未确认 |
| 133 | 2026-12-31 | HH 复位与主动重连 | 26/26，小熊派保持运行、恢复广播 | [133](experiments/133_bearpi_fsr_sle_hh_reset/EXPERIMENT.md) | 清除 131 重试停机状态 |
| 134 | 2026-12-31 | 空脚小熊派复位复测 | 重发 49，3926 ms 完成首组，恢复段 22/22 | [134](experiments/134_bearpi_fsr_sle_retry/EXPERIMENT.md) | 一次拒绝，主机分块跨界改按字节复核 |
| 135 | 2026-12-31 | 接片连续共存 143.58 s | 7090 次采样，按放两轮，写读通知 129/129 | [135](experiments/135_bearpi_fsr_sle_continuous/EXPERIMENT.md) | 开窗已 lost=1，窗内无新增失效 |
| 136 | 2026-12-31 | 接片松手小熊派复位 | 160 ms 重建 EMPTY，3736 ms 恢复首组，后段 28/28 | [136](experiments/136_bearpi_fsr_sle_wired_reset/EXPERIMENT.md) | 一次配对拒绝，重发 29 |
| 137 | 2026-12-31 | 接片从 gen=8 复位 | 复位前七组全匹配，GP10 180 ms 恢复 | [137](experiments/137_bearpi_fsr_sle_gen8/EXPERIMENT.md) | 重现 131 十次配对拒绝与重试上限 |
| 138 | 2026-12-31 | HH 复位恢复接片共存 | 两次配对及发现通过，30/30，2620 次均高 | [138](experiments/138_bearpi_fsr_sle_restore/EXPERIMENT.md) | HH 109、小熊派 129，双口释放 |
| 139 | 2026-12-31 | 小熊派连续短间隔 RST | 首轮 3780 ms 恢复，第二轮从 gen=4 断开后十次配对拒绝 | [139](experiments/139_sle_consecutive_resets/EXPERIMENT.md) | 两轮 GPIO 均正常，排除必须到 gen=8 |
| 140 | 2026-12-31 | 仅 HH 复位恢复 | 21/21，1530 个高样本 | [140](experiments/140_sle_client_recovery/EXPERIMENT.md) | 小熊派持续运行 |
| 141 | 2026-12-31 | 同一 HH 启动内拉长间隔四轮小熊派 RST | 四轮均自动恢复，3775、3796、3885、3736 ms。完整 260 组，15620 次全高 | [141](experiments/141_sle_spaced_resets/EXPERIMENT.md) | 每轮一次拒绝，无法保证最小恢复间隔 |
| 142 | 2026-12-31 | 135 历史失效离线回放 | 129 源码核对，四组通过，三种时序条件得到同一健康记录 | [142](experiments/142_bearpi_fsr_loss_replay/EXPERIMENT.md) | 前 1480 样本合成，无法唯一还原原因 |
