# 实验 049 · D4.1 OLED 实时业务显示正式构建

2026-12-31（UTC+8）。按 D-037 将 SDK 副本同步至 [D4.1 源码](../../../src/platform/ws63v102/starflash_seat/)，构建 real_oled 模式并核验最终镜像中的显示任务、驱动、资源及两项包。目标 HH-D01、WS63、标称 Flash 4 MB，GPIO10 数字 FSR、GPIO13 USER、HiSpark OLED VER.A。构建标识 SF-D4-OLED-01 FSR。最近实板版本仍为 [043](../043_seat_real_build/EXPERIMENT.md) 的 SF-D3-REAL-01 FSR，实测见 [045](../045_seat_real_serial/EXPERIMENT.md) 至 [047](../047_seat_real_edges/EXPERIMENT.md)。

## 基线与隔离

- feat/seat-oled-display，HEAD 57c04739d6ea8d400a0156b095868c1363e7da06，构建前工作树和暂存区干净。WSL2、ohos-build 1.0.0、GN 2023 d823fd85、Ninja 1.12.0、CMake 3.22.1、Make 4.3、RISC-V GCC 7.3.0 ver105.010。nearlink_dk_3863、liteos_m、sdkv102 1.10.102、ws63-liteos-app。
- 在 D4 根核对 D3 工作树 043 私有清单 80/80、公开产物 9/9。复制 14 件配置及八版应用共 23 件文件，将产品 out/、sdkv102 的 output/ 和 interim_binary/ws63/libs/ohos/ 整体移至私有 previous-043/。迁移前后按相对路径、类型、文件大小、哈希或链接目标逐项比对，分别 1561、11054、68 项。配置、源码和九项产物归档复核 46/46。回退时先隔离新输出，按 043 清单成套恢复配置、应用和三处输出。
- 对照 Git HEAD 和 [048 主机验证](../048_seat_oled_host/EXPERIMENT.md) 的源码快照。应用七件与 common 五件逐项核对后替换副本 applications/sample/wifi-iot/app/starflash_seat/，旧目录保存在 original-seat/。产品 BUILD.gn、config.py、ohos.cmake 均已唯一选用 starflash_seat，三份选择文件与归档逐字节相同。

## 命令与结果

下列为 D4 工作树根目录执行记录，脚本随本次私有快照保存，含一次性归档操作。

```bash
D=.local/experiments/049_seat_oled_build
python3 -u "$D/run.py" --check | tee "$D/precheck.txt"
python3 -u "$D/run.py"
python3 -u "$D/verify.py" > "$D/verification.txt" 2>&1
python3 -u "$D/verify-package.py" > "$D/package-check.txt" 2>&1
python3 -u "$D/postflight.py" > "$D/postflight.txt" 2>&1
python3 "$D/archive.py"
```

`run.py` 在 SDK 副本根目录按[构建计划 §3.1](../../BASELINE_BUILD_PLAN.md) 设置环境并执行以下命令。在选定产品后检查 `ohos_config.json`。

```bash
compiler="$PWD/device/soc/hisilicon/ws63v100/sdkv102/tools/bin/compiler/riscv/cc_riscv32_musl_105/cc_riscv32_musl/bin"
export PATH="$compiler:$HOME/.local/bin:/usr/local/bin:/usr/bin:/bin"
export PYTHONDONTWRITEBYTECODE=1 PYTHONFAULTHANDLER=1
hb set -p nearlink_dk_3863
hb build --gn-args starflash_seat_mode=real_oled
```

13:26:00 选产品成功并开始构建，13:26:46 构建完成，均返回 0。build.log 第 91、101、102、106、112、160 行编译六个应用单元，第 169 行归档应用库，第 619、622 行记录 552/552 与产品成功。sdk-build.log 第 430、831、2020、2036 行依次确认 flashboot、loaderboot、liteos_app 和封包成功，flashboot.mem 非空。

## 静态核验

- 核对 GN 选版和 Ninja 的 SF_SEAT_REAL、SF_SEAT_OLED、CONFIG_I2C_SUPPORT_MASTER=1。复用 Ninja 参数执行 -M 和 -fsyntax-only，六个单元全部通过 C99、rv32imfc、ilp32f、短枚举和 -Werror 检查。GPIO、I2C、pinctrl、TCXO、OSAL 和 app_init 头来自 sdkv102。I2C 主机轮询、V150、动态队列、100 Hz tick。619 个 SDK 应用编译单元全部来自 sdkv102。33 份产品库与 OHOS 中间库逐字节相同，链接其中 32 份，余 libmbedtls.a。检查 59 份配置、日志、链接及 MAP 文件，未见旧 SDK 和旧应用路径误入。
- MAP 第 38805–38806 行和 ELF 确认 0x2304A4 处仅一条 4 B 注册，指向 libstarflash_seat.a 中 0x36FD0E 的 starflash_seat_entry。任务表依次为 SeatManager、SeatUser、SeatFSR、SeatClock，优先级 24、23、25、26。反汇编 0x36FC62 加载 display_task 地址 0x36FE3E，创建 SeatDisplay 并设置优先级 27，随后解调度锁。五任务各请求 4096 B。时钟回调仅释放信号量，主任务消费队列并调用状态机，FSR 仍为 GPIO10 普通上拉输入。
- 显示任务请求等待 200 ms 后初始化，0x36FE90 加锁，复制后 0x36FEDE 解锁，再取 TCXO、生成视图和刷新。0x36FF4A 请求休眠 100 ms。GPIO16/15 均模式 2，I2C1、100000 Hz、七位地址 0x3C。写前读回复用。MAP 第 77625、78285 行可见 I2C 写及 V150 主机实现。ELF、BIN、签名 BIN、两类包包含 D4 标识与五任务名，排除旧版标识、模拟、停采模式及旧 OLED 位图。

## 内存与栈

取 sdk-build.log 第 1870–1877 行和 MAP 的静态链接结果。

| 区域 | 已用 B | 容量 B | 余量 B | 较 043 已用变化 B |
| --- | ---: | ---: | ---: | ---: |
| ITCM | 13256 | 16384 | 3128 | 0 |
| DTCM | 15260 | 16384 | 1124 | +8 |
| SRAM | 249408 | 548608 | 299200 | +1152 |
| PRESERVE_SHARE_MEM | 252 | 256 | 4 | 0 |
| PROGRAM_STARTUP | 480 | 1024 | 544 | 0 |
| PROGRAM | 1358176 | 2357504 | 999328 | +5364 |

MAP 中 previous 帧缓存占 1024 B，g_intheap_size = 0x490C0（299200 B），含运行时任务和系统分配空间。postflight.py 将六条 Ninja 编译命令附加 -fstack-usage 并输出到私有 stack/，六个对象均与产品对象逐字节一致。单函数静态栈帧分别为 SeatManager 352 B、SeatUser 192 B、SeatFSR 304 B、SeatClock 240 B 和 SeatDisplay 176 B。seat_oled_refresh 为 176 B，update_page 为 80 B，oled_write 为 64 B。完整调用链峰值、实板剩余堆栈与调度延迟待测。

## 产物与日志

[九项清单](artifacts.sha256)以 SDK 副本根为基准。产品和 SDK 的同类包逐字节一致。以下按文件名列出，两处同名包合并展示。

| 文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| libstarflash_seat.a | 67562 | bd8fd021d44e6b4059e8de96d7560ef6b0f51a14c877a32f75b0629131177e58 |
| ws63-liteos-app.elf | 17452968 | 874ee2064deeb0d21d0ed1660883f6bf083097113b4620983c94ed4b8a00457c |
| ws63-liteos-app.map | 7988015 | d3fb6a6bc76d6f433bf5c6fe261cc50a711ad5dcde0b2f7752a71347982adae0 |
| ws63-liteos-app.bin | 1359232 | 6afab505bfdebdc26f8f875c41b26eb0c70b7c8de1bd0138bc0ce44c69de3b83 |
| ws63-liteos-app-sign.bin | 1360000 | 86af6d02c7ebcd87011a37f313c639a6c6e6ecb48ea9e85f704608e7d6296eda |
| ws63-liteos-app_all.fwpkg | 1518760 | 1f6c02ebbc0a50cfec4ab32bdd3fda9d41d12426cf47e119979722642387fe7b |
| ws63-liteos-app_load_only.fwpkg | 1391572 | 53591033ac77438f88ccbe7560f5a503fbd76634bef8d801baee64684e512ca9 |
| set.log | 0 | e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855 |
| build.log | 77943 | fc7311a48aec36aa0db3ba8f8293b702228e098544f846b61bcc225336b43bb6 |
| product-build.log | 160140 | 1b997f143594f2c3cf359166018b9a938a07f3ba9701ed4166d1b3716548f923 |
| sdk-build.log | 152456 | 21cbbb78e5c8c20ff924f714883f2b3d80b341a9bd28fb962dc45e72559b9b38 |
| inputs-outputs.txt | 16648 | cce83c66503868767194010ac962cda21fd1d3ffcb02bc90bcc7212f50782a2f |
| checksums.sha256 | 11679 | 3efdfd522521691cb8f15f759aa0f5baac35225a2a7f56e723924da740ca25b1 |

D4 工作树 .local/experiments/049_seat_oled_build/ 保留完整命令、日志、配置、源码、产物、反汇编、依赖和绝对路径清单。inputs-outputs.txt 记录 92 项。主工作树 .local/backups/20261231-seat-oled/049_seat_oled_build/ 另存一份本次证据，两处 sha256sum -c checksums.sha256 均通过 112/112。previous-043/ 单独保存在 D4 私有实验目录，树记录见 previous-043-trees.txt。

## 封包核对与待测项

已检查包头、CRC16、条目顺序、边界、填充和分区。全包 7 项（0x1131），较 043 仅应用项有变化。下载候选为产品目录 out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg，2 项（0xBB70），载荷、地址、长度与全包对应项一致。去除 Loader 0x380、应用 0x300 字节头后分别匹配对应 BIN。未独立验签。

| 条目 | 类型 | 包内偏移 | 长度 | 地址 | burn size |
| --- | ---: | ---: | ---: | ---: | ---: |
| root_loaderboot_sign.bin | 0 | 0x74 | 0x7AC0 | 0 | 0x200000 |
| ws63-liteos-app-sign.bin | 1 | 0x7B44 | 0x14C080 | 0x230000 | 0x14C080 |

Loader 用于加载，应用终点 0x37C080。根据 [normal 范围依据](../002_baseline_flash/FLASH_PREPARATION.md#normal-擦除范围的判断依据) 按 4 KiB 向上取整，估计映射 [0x230000, 0x37D000)，物理 [0x030000, 0x17D000)，位于包内 0x20 应用分区 [0x030000, 0x270000)。两项包不含根参数、SSB、主备 flashboot、NV 或 eFuse 镜像。板载 Flash ID、分区和实际擦写范围待核。

按包含 warning: 或 new failed1. 的整行及次数核对，产品 239 行、SDK 44 行均与 043 一致。其他模块 9 条隐式声明、SDK 的 18 条 new failed1.、ccache 缺失和 cjson NOTICE 重复规则仍在。应用六单元未见编译告警。CONFIG_LFS_PARTITION_ID=51，Q-013 需复查。本实验未烧录、未采集串口或观察实屏。后续下载须另行授权。实板需验证五任务启动、GPIO15/16 与 UART1 复用、帧日志和六态画面、采样间隔、队列丢失及长时稳定性。
