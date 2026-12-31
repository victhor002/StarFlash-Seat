# 实验 055 · D4.2 SF-D4-LED-01 FSR 正式构建

2026-12-31（UTC+8），WSL2，feat/seat-led-feedback，HEAD 3b7b7ff2579e552076aa61d627c88b7bdab42201，暂存区空。目标 HH-D01，WS63，标称 4 MB Flash。nearlink_dk_3863，liteos_m，sdkv102 1.10.102，ws63-liteos-app，ohos-build 1.0.0，RISC-V GCC 7.3.0 ver105.010。14:30:34–14:31:13。GN 2023 d823fd85、Ninja 1.12.0、CMake 3.22.1、Make 4.3、Python 3.10.12。工作树为 [054](../054_seat_led_host/EXPERIMENT.md) 的未暂存源码和测试，13 件输入与其快照一致。目标是验证 real_led 生产链接与可恢复的下载候选。

## 输入、隔离和命令

[049](../049_seat_oled_build/EXPERIMENT.md) 92 项和九项产物复核通过。previous-049/ 归档 14 份配置、八版应用与 out、sdkv102/output 和 interim_binary/ws63/libs/ohos 三处旧输出，逐树对比，49 项匹配。原应用另存 original-seat/。副本同名应用同步 13 件，产品 GN、config.py、ohos.cmake 三处各选一次 starflash_seat。恢复时隔离新产物后按归档原相对位置恢复三树、应用和配置并核对 049 清单。板端回退由用户按 D-039 操作 049 两项包。

工作树根用 python3 -u 依次运行 .local/experiments/055_seat_led_build/ 内的 run.py --check、run.py、verify.py、verify-package.py、postflight.py、archive.py。命令及重定向见 commands.txt。run.py 按[构建计划](../../BASELINE_BUILD_PLAN.md#31-课程应用使用-hb-build)设置进程环境和 PYTHONFAULTHANDLER=1，在副本根执行下列命令。

~~~bash
hb set -p nearlink_dk_3863
hb build --gn-args starflash_seat_mode=real_led
~~~

## 结果

- 均退出 0，553/553。flashboot、loaderboot、liteos_app、flashboot.mem 与封包通过。619 个 SDK 编译单元均位于 sdkv102，产品库与中间库 33 个逐字节相同，链接 32 个。七个项目单元逐项核对 C99、短枚举、ILP32F、Werror、SF_SEAT_REAL、SF_SEAT_OLED、SF_SEAT_LED、I2C 主机和实际依赖。MAP 第 38802 行只有一项 app_run，ELF 0x2304A4 指向 starflash_seat_entry 0x36FDF2。无旧应用标识、模拟或停采标志。
- GPIO/I2C V150。BOARD_ASIC，UART0 DEBUG/AT、UART1 LOG、UART2 WVT，动态绑定启用。main.c 的 WVT 启动依赖 DEVICE_ONLY，本次命令未定义，MAP 找到 uart_port_config_pinmux 和 at_uart_init，未找到 wvt_uart_init、blinky_task。动态 NV 选路和复用仍须上板核实。[硬件核对](../../HARDWARE_BUDGET.md#d42-静默三色指示)。
- 定时器回调仅唤醒，管理任务消费队列。SeatLed 按 trylock → 解锁 → TCXO → 视图 → 灯色 → GPIO 执行，SeatDisplay 单独刷新。七个 -fstack-usage 对象与产品一致。管理、按键、FSR、时钟、OLED、LED 单函数静态栈帧依次 352、192、304、240、176、176 B，各任务申请 4096 B。ITCM 13256/16384，DTCM 15260/16384，SRAM 249424/548608，PROGRAM 1359864/2357504 B。堆区域 0x490B0，运行余量待测。
- ccache 未找到。产品和 SDK 日志按 warning: 与 new failed1. 匹配的 239、44 行与 049 计数及内容相同。产品 9 行 implicit declaration，SDK 18 行 new failed1. 含义待查。未发现项目应用编译警告。Q-013 留待启动核查。

## 两项包与回退

[九项清单](artifacts.sha256) 以 SDK 副本根为基准。SDK 与产品两处全包及两处 load_only 分别一致。全包 CRC16 0xB43D，较 049 仅应用项变动。产品 out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg 为 1393236 B，SHA-256 688344a26e3bc6b841b258aa24ded37bf76f473510e4a55d029078a8ad5c2b96，CRC16 0x1EB9。核对条目、填充、分区及载荷，Loader 与应用去除 0x380、0x300 字节头后匹配各自 BIN。未独立验签。

- root_loaderboot_sign.bin 类型 0，长度 0x7AC0，Burn Size 0，加载地址 0x200000。ws63-liteos-app-sign.bin 类型 1，地址 0x230000，长度及 Burn Size 0x14C700。按 [normal](../002_baseline_flash/FLASH_PREPARATION.md#normal-擦除范围的判断依据) 及 4 KiB 对齐估计映射 [0x230000, 0x37D000)，物理 [0x030000, 0x17D000)，落在 0x20 应用分区内。无根参数、SSB、主备 flashboot、NV 和 eFuse 项。实际 Flash ID、板上分区和擦写范围未读回。
- 96 项输入输出清单及 049 回退包已复核。另以 python3 -u .local/experiments/preflight-055/preflight.py 复核两份私有备份、两处候选、回退、BurnTool 5.0.39、WS63 默认配置与 921600。下载前须复核实物与 COM6，用户 normal 单次，关闭 Auto burn，失败即停。烧录、串口和灯色实测另记。

## 证据

工作树 .local/experiments/055_seat_led_build/ 与主工作树 .local/backups/20261231-seat-led/055_seat_led_build/ 均通过 sha256sum -c checksums.sha256（各 121 项）。绝对路径和完整清单见 manifest.txt，原始文件和脚本仅留本地。

| 私有目录相对路径 | 字节 | SHA-256 |
| --- | ---: | --- |
| build.log | 78069 | cae40b252b62a3a28f898cc9fc7c7968715f1019baaea27fe891163f66c2483d |
| sdk-build.log | 152456 | 9800b89e68f9da135f09ef556f9390410cb3829752072c2cc25071091bb0d64b |
| product-build.log | 160247 | d5f8b405c6fcb186b109846529111b8c9c03fb22b83d8cbbc01ac89f7dc4142d |
| verification.txt | 4371 | 00cba77e891955fb97ff763ae410eb27d5385337c65a3c5e58d32de7fc495c63 |
| postflight.txt | 2564 | 269b007311f4c231d7e4d96b4dc41446509708cc38b86671e0f93aa0fc06503d |
| package-check.txt | 1932 | f5c1eee7c8a4a7724a9fa188039f51c87ac39384d7ca5a1529fbbf30dca0d1ad |
