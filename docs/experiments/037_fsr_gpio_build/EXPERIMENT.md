# 实验 037 · GPIO10 独立数字压力采集正式构建

2026-12-30（UTC+8）。按 D-029 将 SDK 副本从 D2 切换到 [starflash_fsr_gpio](../../../src/platform/ws63v102/starflash_fsr_gpio/)，验证 [036](../036_fsr_gpio_host/EXPERIMENT.md) 的独立应用能进入产品镜像。`hb build` 547/547，退出码 0。产物标识 `SF-D3-GPIO-01 FSR_DIGITAL`。目标为 HH-D01（标称 4 MB Flash）。本次仅构建和静态核查，最近一次实板记录见 [035](../035_seat_serial/EXPERIMENT.md)。

## 输入与隔离

- D3 工作树 `feat/fsr-load-sensing`，构建前干净，HEAD `0bbe4990e4c31b435a0b06fb8d31273f08f4c851`。036 快照 16/16，源码与 HEAD 一致。D2 工作树基线 `9091033`。
- WSL2 Linux 6.6.87.2，Python 3.10.12，ohos-build 1.0.0，GN 2023 (d823fd85)，Ninja 1.12.0，CMake 3.22.1，GNU Make 4.3，产品 RISC-V GCC 7.3.0 ver105.010（2024-06-18）。SDK 使用同套工具链的 `_fp/bin`。产品 `nearlink_dk_3863`，mini、liteos_m，`device/soc/hisilicon/ws63v100/sdkv102` 1.10.102，目标 `ws63-liteos-app`。
- 核对 [033](../033_seat_build/EXPERIMENT.md) 输入输出 66/66、产物 9/9、原件与独立备份各 74/74。比对 D2 应用和 common，保存 14 份配置和七版应用共 19 个源文件。连同九项产物复核 42/42。
- 副本 `out/`、sdkv102 下 `output/` 和 `interim_binary/ws63/libs/ohos/` 整体移至 D3 私有实验目录的 `previous-033/`。移动前后核对 1560、11054、68 个树条目，含子目录和链接。恢复 D2 时先隔离新输出，再成套恢复该归档的配置、应用和三处输出，按 033 清单复验。板上恢复另行授权。
- 从 `src/platform/ws63v102/starflash_fsr_gpio/` 同步 `BUILD.gn` 和 `fsr_gpio.c` 至副本 `applications/sample/wifi-iot/app/starflash_fsr_gpio/`。产品 `app/BUILD.gn` 及 sdkv102 的 `build/config/target_config/ws63/config.py`、`libs_url/ws63/cmake/ohos.cmake` 各一处把 `starflash_seat` 改为 `starflash_fsr_gpio`。核对三处差异，产品 `args.gn` 较 033 仅两个时间字段变化。原始 SDK 仅作对照。

## 命令与结果

下列为 D3 工作树根目录执行记录，脚本随本次私有快照保存，含一次性归档操作。

```bash
D=.local/experiments/037_fsr_gpio_build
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
hb build
```

22:17:26 选产品成功，同秒开始构建，22:18:06 退出。两条命令均返回 0。`build.log` 第 102、129 行编译和归档应用，第 614、617 行记录完成。`sdk-build.log` 第 430、831、2020、2036 行分别确认 flashboot、loaderboot、liteos_app 和封包成功。

## 静态核查

- 从 Ninja `-w dupbuild=warn -t commands` 提取编译参数，目标 GCC `-M` 和 `-fsyntax-only` 通过。C99、`-fshort-enums -Werror`、ilp32f、rv32imfc。GPIO V150、PINCTRL、TCXO、OSAL、app_init 来自 sdkv102。SDK 编译单元 619/619，产品与 OHOS 中间库 33/33 一致，链接 32 项，余 `libmbedtls.a`。复查 59 项配置、构建文件及日志，排除旧 SDK 路径和旧应用选择。
- MAP 第 38920–38922 行唯一 4 B `app_run` 槽位于 `0x2304A4`，来自 `libstarflash_fsr_gpio.a(libstarflash_fsr_gpio.fsr_gpio.o)`。ELF 指向 `starflash_fsr_gpio_entry`（`0x36ED86`）。反汇编确认调度锁、创建、失败解锁、优先级设置、释放与解锁路径。`SeatFSR` 栈 4096 B，优先级 24，`fsr_task` 位于 `0x36EE48`。调试 UART0、115200，100 tick/s。
- `0x36EE90` 调用 `uapi_gpio_set_dir(10, 0)`，`0x36EE9A` 调用 `uapi_pin_set_pull(10, 3)`（`PIN_PULL_TYPE_UP`）。检查 `input_configured`、TCXO、`osal_msleep(10)` 和 `uapi_gpio_get_val(10)`。应用库和 BIN 均含 `SeatFSR`、`PRESSED`、`RELEASED`、`UNKNOWN`。ELF、BIN、签名 BIN 和固件包已核 D3 标识，未发现旧模拟模式、历史独立应用标识或旧 OLED 位图。

## 产物与日志

[九项清单](artifacts.sha256) 中的文件路径相对 SDK 副本根。原始日志位于 D3 工作树 `.local/experiments/037_fsr_gpio_build/`。`inputs-outputs.txt` 保存 63 项路径、大小和哈希。主工作树 `.local/backups/20261230-fsr-gpio/037_fsr_gpio_build/` 保存独立备份。两处 `checksums.sha256` 各通过 75/75。旧输出树 `previous-033/` 单独保留在 D3 私有实验目录。

| 文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| libstarflash_fsr_gpio.a | 8138 | d364370cfdf3ced2d451e87b058f96f49f11e4846edefaad68df19a62508cc35 |
| ws63-liteos-app.elf | 17390836 | c8cbf8b697b0a3d0216322a3767d90d3ea9bf889332c2f85508a1b0eed0ed0d6 |
| ws63-liteos-app.map | 7965322 | f9b8d60d822105f916d3e12e218a2577ef38fce3ad1f837baf1cf6f062c097c5 |
| ws63-liteos-app.bin | 1346880 | 5c9ff077a4314cab19e778cea86cddf15eec03c22d0541a7579b370d5ad2f11c |
| ws63-liteos-app-sign.bin | 1347648 | 9128debd067be06bfd9bff2e18dc087e8923cb80f8ec4af04a58ea557841fa45 |
| SDK ws63-liteos-app_all.fwpkg | 1506408 | 1f54f38d4e778f9ea21edbf6216e6b098290abce55846671e3c30edc6f8ea281 |
| 产品 ws63-liteos-app_all.fwpkg | 1506408 | 1f54f38d4e778f9ea21edbf6216e6b098290abce55846671e3c30edc6f8ea281 |
| SDK ws63-liteos-app_load_only.fwpkg | 1379220 | 1278b657784e58b78271c20114083e421cc247b14bf1061ddef235ceb68a8830 |
| 产品 ws63-liteos-app_load_only.fwpkg | 1379220 | 1278b657784e58b78271c20114083e421cc247b14bf1061ddef235ceb68a8830 |
| build.log | 77179 | 85dc825e4b242ed0c9b14b6b2d3ae64eda2b882ba9a825174d059fc0072ba031 |
| product-build.log | 159476 | 330721054d21504b838e2f5fa825adabc257b640e191c4ecef31f9a9789e3fe2 |
| sdk-build.log | 152456 | 4403e83b0db683964310ae42c3da8d4ef591dffd2a6cc799b1116c0203a24fe2 |
| set.log | 0 | e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855 |


## 固件包与范围

两处同名包逐字节一致。校验包头、CRC16、条目边界、填充、载荷及地址。全包 7 项（`0xB39F`），与 033 比较仅应用改变，包含启动区与 NV。后续单次下载候选为产品目录 `out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg`，2 项（`0x66CC`）。

| 条目 | Type | 包内偏移 | 长度 | 地址 | Burn Size |
| --- | ---: | --- | --- | --- | --- |
| root_loaderboot_sign.bin | 0 | 0x74 | 0x7AC0 | 0 | 0x200000 |
| ws63-liteos-app-sign.bin | 1 | 0x7B44 | 0x149040 | 0x230000 | 0x149040 |

Loader 用于加载，应用映射结束于 `0x379040`。去除各自 0x380、0x300 字节头后载荷与对应 BIN 一致，未独立验签。两项包无根参数、SSB、flashboot、NV 和 eFuse 镜像。按 [normal 擦除范围依据](../002_baseline_flash/FLASH_PREPARATION.md#normal-擦除范围的判断依据) 将应用按 4 KiB 对齐，估算映射 `[0x230000, 0x37A000)`，物理 `[0x030000, 0x17A000)`，在包中分区表的 0x20 分区 `[0x030000, 0x270000)` 内。较 033 短一个扇区，未来覆盖时旧版尾部可能残留。实际板载分区、Flash ID 和擦写范围待核。

## 告警与待验证项

- 观察到 ccache 缺失、PRELOAD 默认 arm、GN 无效参数、依赖告警、cjson NOTICE 重复、其他模块 9 处隐式声明、Kconfig 默认值、NV 中间文件缺失提示及 18 次 `new failed1.`，后者含义待查。按包含 `warning:` 或 `new failed1.` 的完整行及出现次数比较，产品日志 239 行、SDK 日志 44 行与 033 一致。`CONFIG_LFS_PARTITION_ID=51`，Q-013 启动告警待复查。
- 本次未烧录、接线或采集。至少 3 个同值样本且跨 30 ms、间隔超过 80 ms 重新确认均为试验初值。上电方向、端子接触、按下与释放重复性待[实板核验](../../D3_FSR_PLAN.md)。高电平也可能源于断线。ADC 标定和六态业务接入另行验证。
