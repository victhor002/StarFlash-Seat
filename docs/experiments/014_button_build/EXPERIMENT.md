# 实验 014 · HH-D01 板载 USER 输入与软件消抖构建

2026-12-30 14:48:50–14:49:38（UTC+8）。**SF-014-01 产品构建、打包、静态核对和主机模拟通过。** 目标为独立验证 HiHope HH-D01 板载 USER 输入和任务消抖。烧录、串口及实板按键测试未执行。实板最近验证为 [SF-011-01](../013_ldr_serial/EXPERIMENT.md)。[D-019](../../DECISIONS_AND_OPEN_QUESTIONS.md) 已使用。

## 硬件和驱动核对

- HH-D01，WS63 系列，规格书标称 4 MB Flash。实物 Flash ID、容量、PCB 修订及引脚电压未独立测量。按[板级核对](../../HARDWARE_BUDGET.md)使用 S2、GPIO13 和 R18 外部上拉，预期释放高、按下低。仅主控 USB 供电，断电后拆除 DCL 三线和底板。GPIO04 上电使能 JTAG 会占用 GPIO13。保持 USER 释放启动，先核对空闲状态。
- 下文 SDK 路径相对副本 `device/soc/hisilicon/ws63v100/sdkv102/`。芯片驱动指南第 2 章的输入顺序与 `include/driver/gpio.h`、`include/driver/pinctrl.h` 相符。HiHope `07_gpiobutton` 代码把 13 配为上拉和下降沿中断，README 将 GPIO5 标在 Pegasus 名下，GN 还引用旧 SDK。sdkv102 的 `application/samples/peripheral/blinky/blinky_demo.c` 可核对复用和调度保护，输入读取另对照 `middleware/utils/at/at_plt_cmd/at/at_plt.c` 第 914–923 行。
- `drivers/chips/ws63/include/platform_core_rom.h` 定义 `GPIO_13=13`，`drivers/chips/ws63/porting/pinctrl/pinctrl_porting.h` 定义 GPIO 模式 0、禁用内拉 0，`pinctrl_porting_ws63.c` 第 55 行允许模式 0。最终 MAP 的 PINCTRL 设置与读回地址对应 `drivers/chips/ws63/rom_config/acore/acore.sym` 第 50–55 行，使用 ROM 接口。源树中的 PINCTRL 实现仅供对照。目标未启用 `CONFIG_PINCTRL_SUPPORT_IE`。实板需看配置读回与电平响应。
- `drivers/drivers/driver/gpio/gpio.c` 第 37–65、108–117 行和 `drivers/drivers/hal/gpio/v150/hal_gpio_v150.c` 第 48–90、139–149 行显示，设输入会启用硬件去毛刺位并关闭输出，读取走 `hal_gpio_get_inval`。GPIO 未初始化或 HAL 引脚解析失败也可能返回低。按 `drivers/chips/ws63/porting/gpio/gpio_porting.c`，GPIO13 属通道 1、组 0、组内位 5。初始化先检查方向设置返回值，再关闭内拉、选 GPIO，逐次读回模式、拉阻和方向。配置错误或变化则打印原因并退出。
- `application/ws63/ws63_liteos_application/main.c` 和 ELF 显示 PINCTRL、GPIO、TCXO 初始化调用在 `0x254556`、`0x25455A`、`0x254586`，早于 `app_tasks_init` 和 `osKernelStart`。调试 UART0 为 115200，`BOARD_ASIC` 的 `uart_port_config_pinmux` 使用 UART0 专用脚，UART2 用 GPIO07/08。GPIO13 的 UART2 设置在非 ASIC 分支。目标保留 `CONFIG_RADAR_SERVICE`，未开启 `CONFIG_SUPPORT_RADAR_STA_SAMPLE`，编译清单与 MAP 未见将 GPIO13 设为输出的 `radar_sta_sample.c`。预编译组件和上电实际复用仍须结合实板复核。

## 最小程序与判据

[button.c](../../../src/platform/ws63v102/starflash_button/button.c) 仅运行一个 4096 字节、优先级 24 的轮询任务。沿用 [007](../007_baseline_scheduler_fix/EXPERIMENT.md) 的调度锁。无按键中断、座位事件或 ADC 采集。每轮请求 `osal_msleep(10)`。LiteOS 为 100 Hz，ELF 中 `LOS_MS2Tick` 向上取整，`LOS_Msleep` 再加一 tick。实际周期用相邻报告的板端毫秒差除以采样序号差估计。TCXO 毫秒低 32 位做无符号差，间隔为零或超过 80 ms 打印 `INVALID` 并停止，避免跨采样空洞确认。

| 日志 | 含义和复核方法 |
| --- | --- |
| `seq poll ms raw event` | 报告序号、轮询序号、TCXO 毫秒、GPIO 输入电平、事件。初值和每次采到的电平变化输出 RAW，约每秒补 STATUS，事件同轮优先。 |
| READY | 连续高至少 3 次且首末相隔至少 30 ms。上电按住时等待首次稳定释放。 |
| PRESS / RELEASE | 最近一次 RAW 起至少 3 个同值样本且跨度至少 30 ms，电平反转重新计时。仅稳定状态改变时报告，释放确认后才接收下一次按下。 |
| LONG | 从确认 PRESS 起至少 1000 ms，仍稳定低时仅报一次。释放候选期间暂停判断，持续时间按 PRESS 至 RELEASE 的确认时间差记录。 |

## 版本、命令与结果

1. 起始分支 `feat/ldr-adc-scan` 干净。只读检查期间共享目录切换到 `docs/task-context`，另有 5 份文档修改。在相同 HEAD `3dfd1d9a7a40009e0a3a10410d0a3b530113f3b1` 建独立工作树 `feat/user-button`，构建时仅本记录草稿、源码和 [BUILD.gn](../../../src/platform/ws63v102/starflash_button/BUILD.gn) 未跟踪，暂存区为空。证据根 `.local/experiments/014_button_build/` 通过工作树本地链接指向共享仓库同路径。
2. WSL2 Ubuntu 22.04.5，OpenHarmony 5.1.0.108，产品 `nearlink_dk_3863`，mini、liteos_m，LiteOS 208.5.0，sdkv102 宏 1.10.102，目标 `ws63-liteos-app`。Python 3.10.12、ohos-build 1.0.0、GN 2023 (d823fd85)、Ninja 1.12.0、CMake 3.22.1、Make 4.3、RISC-V GCC 7.3.0（ver105.010）。初次语法预检脚本漏取 GN 头文件目录，另有跨芯片宏的 `-Wundef`。修正目录提取，仅在引入 `gpio.h` 时局部屏蔽该诊断，应用保留 `-Werror`。
3. 在工作树根执行 `python3 .local/experiments/014_button_build/run.py`。复算 011 的 63 项输入与产物及 007、011 两处各 7/7、9/9 清单。按[应用切换步骤](../../BASELINE_BUILD_PLAN.md)归档 14 份配置、两版源码和 GN、产品和 SDK 输出及中间库，切换三处库名。副本根 `hb set -p nearlink_dk_3863`、`hb build` 均退出 0。与 011 的 `args.gn` 只差两个时间字段。终端 `build.log` 第 89、133、590、614、617 行见按键编译、归档、sdkv102、547/547 和成功信息，`sdk-build.log` 第 2036 行为 `packet success!`。
4. 依次核对本地 `python3 .local/experiments/014_button_build/verify.py`、`verify-package.py` 和 `check-button.py` 的输出。59 份配置、日志、链接及 MAP 检查无旧 SDK 路径、旧应用或雷达 STA 示例。619 个 SDK 应用编译单元均来自副本 sdkv102。产品 33 份静态库与中间库逐字节相同，链接引用 32 份，余 `libmbedtls.a`。以 `ninja -w dupbuild=warn -t commands` 取目标参数，交叉 GCC `-M` 复核 GPIO、PINCTRL、TCXO、OSAL 等头文件，`-fsyntax-only` 和 `gn format --dry-run` 通过。
5. MAP 第 38918–38922、79854–79861 行和 `riscv32-linux-musl-objdump -s -j startup --start-address=0x2304a4 --stop-address=0x2304a8 ws63-liteos-app.elf` 核对唯一 app_run 为 `d0ed3600`，指向 `starflash_button_entry` 的 `0x36EDD0`。`-d --disassemble=函数名` 确认加锁、创建、失败解锁、设置优先级、释放、成功解锁分别在 `0x36EDE4、0x36EDFC、0x36EE02、0x36EE24、0x36EE2C、0x36EE30`。任务 `0x36EE8E` 设置并轮询 13，消抖函数 `0x36ECF6`。ELF、BIN、签名应用和全包含新标识和报告格式，已排查旧标识和 OLED 位图。
6. 主机 GCC 11.4.0 使用实际驱动头文件和模拟 OSAL、GPIO、时钟，7 组断言通过。覆盖入口三条路径、三项设置失败及三项读回错误、时钟停滞、81 ms 断档、复用变化、按住启动、双边沿抖动、29/30 和 999/1000 ms 边界、长按去重、10 次短按、释放待确认和 32 位回绕。模拟包含直接调用消抖函数的合成时间序列。实板电平、抖动和调度时序待测。

产品日志仍有 GN 忽略 precise_branch、cjson NOTICE 重复、9 处隐式声明等告警。SDK 日志有 Kconfig 默认值、NV 中间文件缺失、coap_net.c 三处跨初始化跳转和 18 次 `new failed1.`。未独立验签。Q-013 的早期 Flash、IRQ 53/46、LittleFS、任务 11 和优先级告警留待本次串口逐项比对。

## 下载候选与恢复依据

[清单](artifacts.sha256)以 SDK 工作副本根为基准，副本与本地 artifacts/ 各通过 9/9。应用库 7,430 字节，ELF 17,391,504，MAP 7,965,119，BIN 1,346,496，签名应用 1,347,264。产品目录为 `out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/`，与 sdkv102 下 `output/ws63/fwpkg/ws63-liteos-app/` 的包逐字节相同。

仅申请 **ws63-liteos-app_load_only.fwpkg**，1,378,836 字节，SHA-256 `6bc7fa3eb54a5f429422c87b4ae5b1f945eb93d5fec4d8d83cb2e970d69f711b`，包头 CRC16 `0xCBB9`。sdkv102 的 `tools/pkg/chip_packet/ws63/packet.py` 第 278–282 行打包。已校验头、长度、填充、载荷和参数。两项分别与全包首尾项一致。

| 镜像 | File Index | File Size | Burn Addr | Burn Size | Type |
| --- | --- | --- | --- | --- | --- |
| root_loaderboot_sign.bin | 0x74 | 0x7AC0 | 0x0 | 0x200000 | 0 |
| ws63-liteos-app-sign.bin | 0x7B44 | 0x148EC0 | 0x230000 | 0x148EC0 | 1 |

- Type 0 加载 Loader。Type 1 应用有效载荷止于 `0x378EC0`。按 [normal 擦除依据](../002_baseline_flash/FLASH_PREPARATION.md#normal-擦除范围的判断依据)以 4 KiB 向上取整，估算映射 **[0x230000, 0x379000)**，物理 **[0x030000, 0x179000)**，位于分区 0x20 的 [0x030000, 0x270000) 内。比 011 少一扇区，[0x379000, 0x37A000) 可能留有旧数据。实际板上分区与擦写范围未回读。
- 两项包无根参数、分区表、SSB、主备 flashboot、NV 或 eFuse 镜像。对照全包 1,506,024 字节，CRC16 0x8C76，前六项与 007、011 逐字节一致。全包涉及首扇区、启动区和 16 KiB 运行 NV，排除在申请外。两项包依赖 [009](../009_scheduler_fix_flash/EXPERIMENT.md) 的启动链和分区。原厂启动仍含 `uapi_efuse_init` 和 NV 初始化路径，按键任务无 eFuse、NV 或 ADC 调用。系统运行期 NV 行为未验证。
- Windows PowerShell 读取本地 windows-command.txt 执行 `Get-Item`、`Get-FileHash -Algorithm SHA256`、`Get-CimInstance` 和 `Get-Process`。14:52:23 副本及归档 014、两版恢复包与 WSL 哈希一致，COM6/CH340 匹配 0，BurnTool 进程 0。套件 BurnTool 5.0.39 EXE 哈希与 [002](../002_baseline_flash/FLASH_PREPARATION.md) 相同，配置文件为 WS63（13）和 921600。现场端口、GUI 和实际尝试次数须另核。
- 首选恢复为本地 `previous-011/` 下同产品路径的 011 两项包，1,381,268 字节，SHA-256 `f34a440b7d6af4e4f08209ad4a9eb90d2cef3940b0a3dcc3a84510ddaea8a0f5`。备用为 [011 归档](../011_ldr_build/EXPERIMENT.md) 的 `previous-007/` 下 007 两项包，1,378,068 字节，SHA-256 `1fddbc14a19c1cd4f4b208ab3b1a647166ffd30e7c21f91e2f26d45e5320a32c`。各自与对应全包载荷一致。恢复能力未实测，无法靠应用包找回原 NV。异常先保留日志并核实可否重入下载模式。
- 2026-12-30 补记，用户已授权[实验 015](../015_button_flash/EXPERIMENT.md) 一次下载，见 [D-020](../../DECISIONS_AND_OPEN_QUESTIONS.md)。仅同一 HH-D01、CH340K COM6、921600、normal、Auto burn 关闭、Auto disconnect 开启、单次手动。禁止全片擦除、额外 NV 写入和 eFuse 操作。失败即停，重试或恢复另取授权。[015](../015_button_flash/EXPERIMENT.md) 已使用该授权，工具报告成功，串口记录见 [016](../016_button_serial/EXPERIMENT.md)、[017](../017_button_repeat/EXPERIMENT.md)、[018](../018_button_guided/EXPERIMENT.md) 和 [019](../019_button_confirm/EXPERIMENT.md)。

## 实板测试计划（014 构建时未执行）

1. 仅在下载成功、工具释放端口后用 COM6、115200、8N1、无流控、DTR/RTS 关，只读采集复位前后的原始字节、接收块时间戳、偏移和长度，记录操作标记与实际完成次数。每轮短按一次 RST，USER 保持释放，按启动边界剔除复位前数据。要求 `SF-014-01 USER started pin=13 active=0 debounce_ms=30 long_ms=1000`、RAW 高、READY，空闲 5 秒无按键事件。逐项摘录 Q-013。
2. 每轮 5 次短按（每次约 0.2–0.5 秒，完全松开至少 1 秒），再按住约 3 秒、松开，静置 5 秒。重复两轮。按人工标记逐次核对按下低、释放高、每轮 6 对 PRESS/RELEASE、仅长按有一次 LONG，静置和持续按住无额外动作。人工标记允许反应延迟，不能直接用于计算电气延时。
3. 检查 seq 连续、poll 及 ms 推进。从每个确认事件回溯到最近的同电平 RAW，复核 poll 差至少 2、ms 差至少 30，LONG 距 PRESS 至少 1000 ms。统计未达门限就反转的 RAW 候选、漏报、重复和长按次数。若无额外 RAW 跳变，只报告本轮操作与事件的一致性。轮询可能遗漏短脉冲，硬件去毛刺和软件消抖贡献无法单独量化。遇到配置异常、INVALID、意外重启或丢行时保留失败证据，相关区间单列。

## 本地原件

证据根内的 `inputs-outputs.txt` 记录 50 项路径、大小和哈希。`checksums.sha256` 覆盖 49 份原件和配置，另在 `.local/backups/20261230-button/014_button_build/` 备份本轮原件与产物，两处均通过清单校验。旧输出另存 previous-011/。公开摘要省略个人路径、设备标识、原始照片、SDK 源码与完整日志。

| 原件 | 字节 | SHA-256 |
| --- | ---: | --- |
| button.c | 4769 | `415c4c93fd85ef8575348acaf74279cb825efc4aafc8bc8525b71f287d89751f` |
| BUILD.gn | 476 | `9fd99a4acfb651c855b8f803a90b5323cdbd260dd06248531cd65e893de02467` |
| build.log | 77171 | `8159d727bce78e8efd0de0480503546d523c07be2b7034a54f120ec143ad3946` |
| product-build.log | 159468 | `b863fea75037452dad2d4e05486c9e2ebc7ef11bb9b6e9470c00e7425b8166eb` |
| sdk-build.log | 152456 | `e4bb7eaf2970d497a4602a769353e740dab602dba5f817bfd0b6166913090442` |
| exit-codes.txt | 232 | `6d38f27d5853a07d768955c587b1e1c14adae628b45e5bb6e170045ede0e2108` |
| sdk-config.diff | 1825 | `4d35538d888ec834d64e083a9bf0fa402e47d61e1ed376d22ad0957b29cc2bee` |
| inputs-outputs.txt | 9338 | `e50a1e3fbf107d169f60bd04375fab9a404702ff9e037597a837b73676611646` |
| verification.txt | 2931 | `c140eb841c737f001adbfc5e1b3779aa9d2f9e362cfc5c2a48bb8442f0650cb6` |
| entry-objdump.txt | 19078 | `6e93509e2524eb1dd2fcce6564ab4f6336912c988110dd8c1bc9ba74ae320fe8` |
| check-button.txt | 441 | `8fcec39ca39a16492b61b923cd51df02327bcb5c665884b4e083720d3099a41a` |
| package-check.txt | 3416 | `1e7e01a910ad6ac02dab3a492b7509b5e6b48098d1d7081c75dd3fa62163e2fe` |
| windows-check.txt | 379 | `2fd0a6b001ccb52b5e054aa3b9ad156a56682be8618186a269a2675ab31f64c2` |
| artifacts.sha256 | 1400 | `b81505fd25db67ea1d7bd0b6ba6c59b41c822fd38901b89d196a87a9c2b945c4` |
| checksums.sha256 | 4949 | `44c45edf8b028209a295a14b0ffe6427fdf6b1a872b603921fff08707dbc4123` |
