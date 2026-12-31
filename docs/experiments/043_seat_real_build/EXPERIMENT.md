# 实验 043 · D3.4 真实载荷业务正式构建

2026-12-31（UTC+8）。按 D-034 将 SDK 副本切换到 [starflash_seat](../../../src/platform/ws63v102/starflash_seat/) 的 `real` 配置。`hb build` 完成 550/550，退出码 0。产物标识 `SF-D3-REAL-01 FSR`。目标 HH-D01，WS63，标称 4 MB Flash。最近一次下载为 [038](../038_fsr_gpio_flash/EXPERIMENT.md) 独立数字采集版，手按实测见 [040](../040_fsr_gpio_press/EXPERIMENT.md)。本次新固件的启动与六态业务待上板。

## 输入与隔离

- D3 工作树 `feat/fsr-load-sensing`，HEAD `c2a5bfd370cf044855b4dfbc441d96e36d71762e`，构建前工作树和暂存区干净。核对 [042](../042_seat_real_host/EXPERIMENT.md) 快照 57/57，应用和 common 共九件均与快照及 HEAD 一致。
- WSL2 Linux 6.6.87.2，Python 3.10.12，ohos-build 1.0.0，GN 2023 (d823fd85)，Ninja 1.12.0，CMake 3.22.1，GNU Make 4.3，RISC-V GCC 7.3.0 ver105.010。SDK 子目标用同套工具链的 `_fp/bin`。产品 nearlink_dk_3863、mini、liteos_m，device/soc/hisilicon/ws63v100/sdkv102 1.10.102，目标 ws63-liteos-app。
- 在 D3 根运行 `python3 -u .local/experiments/042_seat_real_host/selection.py`。复核 [037](../037_fsr_gpio_build/EXPERIMENT.md) 63/63 和 [033](../033_seat_build/EXPERIMENT.md) 66/66，产物各 9/9。保存 037 的 14 份配置和八版应用共 21 件源码及 GN，连同九项产物验过 44/44。副本 out/、sdkv102 的 output/ 和 interim_binary/ws63/libs/ohos/ 整体移至本次私有目录 previous-037/，移动前后比对树条目 1557、11054、68 项，含目录与链接。恢复 037 时先隔离新输出，按归档成套恢复三处输出、配置和旧版应用目录，再核对 037 清单。
- 同步 seat_app.c、seat_flow.c、seat_flow.h 和 BUILD.gn，应用 common/ 下同步 sf_event.h、sf_seat_state.c/.h、sf_fsr_load.c/.h。副本 applications/sample/wifi-iot/app/BUILD.gn 和 sdkv102 下 build/config/target_config/ws63/config.py、libs_url/ws63/cmake/ohos.cmake 各一处由 starflash_fsr_gpio 切为 starflash_seat。产品 args.gn 较 037 增加 `starflash_seat_mode = "real"` 并更新时间字段。

## 命令与结果

下列为 D3 工作树根目录执行记录，脚本随本次私有快照保存，含一次性归档操作。

```bash
D=.local/experiments/043_seat_real_build
python3 -u "$D/run.py" --check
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
hb build --gn-args starflash_seat_mode=real
```

12:06:42 选产品成功并开始构建，12:07:30 构建成功，两条命令均返回 0。build.log 第 95、104、109、139 行编译四份应用 C，第 149 行归档 libstarflash_seat.a，第 617、620 行记录完成。sdk-build.log 第 430、831、2020、2036 行分别确认 flashboot、loaderboot、liteos_app 和封包成功。flashboot.mem 非空。

## 静态核查

- 从 Ninja `-w dupbuild=warn -t commands` 还原四条编译命令。均含 SF_SEAT_REAL、C99、-fshort-enums、-Werror、ilp32f、rv32imfc。目标 GCC `-M` 与 `-fsyntax-only` 通过，确认项目 common 与 sdkv102 下 GPIO V150、pinctrl、TCXO、OSAL 和 app_init 依赖。SDK 编译单元 619/619 来自 sdkv102。产品库与 OHOS 中间库 33/33 一致，参与链接 32 项，余 libmbedtls.a。复核构建文件、MAP、日志等 59 项，旧 SDK 和旧应用路径命中 0。
- MAP 第 38927–38929 行仅一个 4 B app_run 槽，地址 0x2304A4，来自 libstarflash_seat.a(libstarflash_seat.seat_app.o)。ELF 中指向 starflash_seat_entry（0x36F630）。核对调度锁、创建、设优先级、释放、解锁。任务表为 SeatManager（0x36FC62，24）、SeatUser（0x36FB32，23）、SeatFSR（0x36F964，25）、SeatClock（0x36F7E4，26）。调试 UART0、115200，100 tick/s，动态队列。定时回调只释放信号量，时钟任务等待并重启单次定时器。队列按值写入和读取，管理任务经 seat_consume 调用 sf_seat_apply。
- 反汇编在 0x36F9CA 设置 GPIO10 输入，0x36F9D4 设置普通上拉，检查模式、方向和上拉，0x36FA26 请求休眠 10 ms，0x36FA3E 读取电平，读前后均取 TCXO 时间。核对 fsr_task → seat_fsr_step → sf_fsr_update。应用库、BIN 和固件含 SeatFSR 与 LOAD_PENDING。核对 ELF、BIN、签名 BIN 和两种包，排除 SeatSim、SIMULATED、FSR_DIGITAL、FSR FAULT 和老 OLED 位图。

## 产物与日志

[九项清单](artifacts.sha256) 的路径相对 SDK 副本根。两处同名固件包逐字节相同，表中各列一次。原始日志位于 D3 工作树 `.local/experiments/043_seat_real_build/`，inputs-outputs.txt 保存 80 项绝对路径、大小与哈希。主工作树 `.local/backups/20261231-seat-real/043_seat_real_build/` 保存独立备份。加录 Windows 只读核查后，两份 checksums.sha256 各通过 92/92。旧输出树 previous-037/ 单独保留在 D3 私有目录。

| 文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| libstarflash_seat.a | 47646 | e8e7683e851bc97c17d94bd90e54029701f246da9c3b2e1e51208ece0a490f9c |
| ws63-liteos-app.elf | 17401556 | c705f1843e3ec45eb1ba5f92c1952ae99e4d57b25fe2f3a5555e46e4d912999f |
| ws63-liteos-app.map | 7978013 | ef5dd07ad3a9e0b0949beb0596571d0d3c8c0b6af8d2b264d15f3f4007c9da88 |
| ws63-liteos-app.bin | 1353856 | 6cf1efd6963953591dd94efbd1b18158a8edbe4134f024b596a2f12377866b0e |
| ws63-liteos-app-sign.bin | 1354624 | 06e83ed3cf6a9429306a5f8ec2eb4a73f7768a783c3e5601c50c8bf338b29d71 |
| ws63-liteos-app_all.fwpkg | 1513384 | cb237aa322bf83884cdcc3d8f968c9da582fd6d333de8f2155aca8fa1a30ca14 |
| ws63-liteos-app_load_only.fwpkg | 1386196 | 2ffbba1552cccbf1fc7dacfbcb20a4eeacfdc646dcef5bcc583a1cc5838e65b4 |
| build.log | 77663 | ab8bfa0b0de5d8da056d9dba4b43d6e279d36987a37fde9cb593c0ef7c4e14cc |
| product-build.log | 159900 | bd57d3fe95e085cf61c045264cc4cde33a3e607e74b54c77244a583999a99440 |
| sdk-build.log | 152456 | f9f4c1f174c8ca8cc4f1fee49d03e7b7ed0bbb917f59dcbe546fa24dec70a122 |
| set.log | 0 | e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855 |

## 下载候选与边界

核对包头、CRC16、边界、填充、地址及载荷。全包 7 项（0x84ED），与 037 比较只有应用项改变。单次下载候选是产品目录 `out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg`，2 项（0xF3A2）。两项内容及烧录参数与全包对应条目相同。去除 Loader 0x380、应用 0x300 字节头后分别与对应 BIN 一致。未独立验签。

| 条目 | Type | 包内偏移 | 长度 | 地址 | Burn Size |
| --- | ---: | --- | --- | --- | --- |
| root_loaderboot_sign.bin | 0 | 0x74 | 0x7AC0 | 0 | 0x200000 |
| ws63-liteos-app-sign.bin | 1 | 0x7B44 | 0x14AB80 | 0x230000 | 0x14AB80 |

Loader 用于加载，应用终点 0x37AB80。按 [normal 擦除范围依据](../002_baseline_flash/FLASH_PREPARATION.md#normal-擦除范围的判断依据) 向上取整到 4 KiB，估计映射 `[0x230000, 0x37B000)`，物理 `[0x030000, 0x17B000)`，位于包内 0x20 应用分区 `[0x030000, 0x270000)` 内。两项包不含根参数、SSB、主备 flashboot、NV 或 eFuse 镜像。实际 Flash ID、板载分区与擦写范围待核。

12:10:09 使用 Windows PowerShell 只读查询 Get-CimInstance Win32_PnPEntity、Get-Process、Get-Item 和 Get-FileHash。CH340K COM6 状态 OK，BurnTool 进程查询无输出，Windows 端两项包大小和 SHA-256 与表中一致。完整命令和回显留在 windows-readonly.txt。下载前须再次核对实板、端口、工具和候选包，取得当次授权。恢复候选为 previous-037 下的[独立采集两项包](../037_fsr_gpio_build/artifacts.sha256)。

## 告警和待测项

按包含 `warning:` 或 `new failed1.` 的完整行及次数比较，产品 239 行、SDK 44 行均与 037 一致。含其他模块 9 处隐式声明，SDK 中 `new failed1.` 出现 18 次，含义待查。另见 ccache 缺失及 cjson NOTICE 重复规则。CONFIG_LFS_PARTITION_ID=51，Q-013 启动告警待复核。实板须验证真实按放、USER 短按、两种到期、异常与恢复、采集间隔和队列积压。本次构建选 real，定时停采注入在独立 fsr_fault 配置中。
