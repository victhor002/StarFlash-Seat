# 实验 005 · 星闪联座最小应用构建通过

2026-12-29 18:53:10–18:53:40（UTC+8）。验证从项目 C 源码、OpenHarmony 产品库到 sdkv102 启动入口和全量包的完整构建流程。

## 环境和命令

- 项目 `main`，HEAD `f73f38387c203f314d855f098b86b65690bc60f2`。构建时 22 个文档有未暂存修改，`starflash_baseline` 下的两个文件尚未跟踪，暂存区为空。源码以本次快照和校验值为准。
- 硬件为 1 块 WS63 主控，修订与 Flash 待核实。仅在 WSL2 Ubuntu 22.04.5 构建，未执行烧录、串口启动或外设测试。
- 工作副本 `~/near_link_sdk_starflash`，OpenHarmony 5.1.0.108（API 18），`nearlink_dk_3863`、`mini`、`liteos_m`，sdkv102 `1.10.102`，LiteOS 208.5.0，目标 `ws63-liteos-app`。应用标识 `SF-005-01`。
- Python 3.10.12、ohos-build 1.0.0、GN 2023 (d823fd85)、Ninja 1.12.0、CMake 3.22.1、Make 4.3、RISC-V GCC 7.3.0（ver105.010）。进程环境与配置位置见[构建步骤](../../BASELINE_BUILD_PLAN.md)。

在副本根依次执行 `hb set -p nearlink_dk_3863`（退出码 0）和 `hb build`（退出码 0）。核对 `out/ohos_config.json` 中产品、内核和输出路径，按日志追踪应用编译和归档。

归档[实验 004](../004_clean_baseline/EXPERIMENT.md)的三处输出后，首次使用[第 6 节的完整配置](../../BASELINE_BUILD_PLAN.md)。[应用](../../../src/platform/ws63v102/starflash_baseline/baseline.c)和 [GN 目标](../../../src/platform/ws63v102/starflash_baseline/BUILD.gn)与副本逐字节一致。`hm_build.sh` 调用 `python3 build.py -c ws63-liteos-app -nhso`。本次耗时 30 秒。

## 构建和静态检查

1. `build.log` 第 88、129、241、590、614、617 行依次记录应用编译、应用库归档、`libfsmanager_static.a` 归档、`sdkv102:run_sdk_build`、547/547 和 `nearlink_dk_3863 build success`。`sdk-build.log` 第 2020、2036 行分别报告目标成功和 `packet success!`。
2. 复核 59 份 Ninja、配置、日志、链接及 MAP 文件，未检出原树绝对路径、`ws63v100/sdk/`、`ws63v100/sdkv100/`、旧 OLED 示例库名或入口标识。SDK 应用 `compile_commands.json` 的 619 个编译单元源文件均位于副本 sdkv102 内。产品的 33 个静态库与应用中间目录逐个比对均一致，`link.txt` 从该目录引用 32 个，`libmbedtls.a` 使用 SDK 路径。厂商预编译库仍参与链接。
3. MAP 第 38918–38922 行的 `.zinitcall.app_run0.init` 只有一个 4 字节指针，来自 `libstarflash_baseline.a`。`riscv32-linux-musl-objdump -s -j startup --start-address=0x2304a4 --stop-address=0x2304a8 ws63-liteos-app.elf` 得到 `f6ec3600`，小端解码为 `0x36ECF6`。与 MAP 第 79854–79857 行的 `starflash_baseline_entry` 匹配，任务 `baseline_task` 位于 `0x36ED62`。
4. ELF、BIN、签名应用、全量包均含 `[StarFlash-Seat] SF-005-01 baseline started` 和心跳格式串，未检出 003、004 的标识。用实验 001 签名应用确认旧演示的 768 字节位图可检出，再查新四项均无此位图。原树实验 001 三项 SHA-256 在副本构建前后均通过校验。
5. 两个全量包逐字节一致。按 SDK 封包定义解析 7 项，长度、边界、16 字节填充和头部 CRC16（`0x6A24`）均匹配。包内应用与签名 BIN 一致，另外 6 项与实验 001 对应项一致。[烧录准备稿](../002_baseline_flash/FLASH_PREPARATION.md)列出地址和写入范围。

## 产物

[七项路径及 SHA-256](artifacts.sha256)以副本根为基准。SDK 的 ELF、MAP、BIN、签名 BIN 在 `device/soc/hisilicon/ws63v100/sdkv102/output/ws63/acore/ws63-liteos-app/`，包在同一 `output/ws63/` 下的 `fwpkg/ws63-liteos-app/`。产品库与包分别在 `out/nearlink_dk_3863/nearlink_dk_3863/` 的 `libs/` 和 `ws63-liteos-app/`。

| 文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| `ws63-liteos-app-sign.bin` | 1346432 | `e577a5f0cbd39e9d59ed378cc055342746ed11d9d96b1e7e5cad4338523ed249` |
| `ws63-liteos-app.bin` | 1345664 | `3e5adb9f224d3fc7a24c4613f607d30759063c27c2da7aafcd01b8c32b17176e` |
| `ws63-liteos-app.elf` | 17390720 | `e5b27f82404290b2878492bcff9b99037c040efe53af45547dd25fca333cc743` |
| `ws63-liteos-app.map` | 7964554 | `41636f7d5318fbdc75d57d992e80ad104ad35dffaad43aa1ffa030d757c495f1` |
| `ws63-liteos-app_all.fwpkg`（两份各自） | 1505192 | `6a31f46d632b917e5032bbc456162653e60f674df61fc8b52aae8d6579fd7b94` |
| `libstarflash_baseline.a` | 3354 | `44f031daa4010203413e5be2e55475da9ae4945a5c5a2466cd0c3e705bd81f26` |

从项目根记录清单位置，再在副本根执行校验。清单对应本次输出，后续重建另列哈希。

```sh
manifest="$PWD/docs/experiments/005_clean_baseline/artifacts.sha256"
cd ~/near_link_sdk_starflash
sha256sum -c "$manifest"
```

## 警告与上板判据

- 产品日志有 ccache 禁用、预加载默认 `arm`、GN 忽略 `precise_branch`、cJSON NOTICE 重复和缺少 `fs.yml` 跳过文件系统打包。`file` 确认 ELF 为 32 位小端 RISC-V。产品详细日志仍有 `-Wundef` 和 9 处隐式函数声明，涉及系统服务、升级、Wi-Fi、日志等，未见旧 I²C 主机 API 隐式声明。项目应用保留 `-Werror`。
- SDK 提示 Kconfig 默认值、`distutils` 弃用、部分预编译库回退、缺少部分 NV 中间文件和 `coap_net.c` 三处跳过初始化。签名工具打印 18 次 `new failed1.`，含义待核实。SDK 生成了签名镜像，未独立验签，板上兼容性待测。
- 反汇编显示任务调用 `osal_printk`、`osal_msleep(5000)` 并递增计数。预期每次复位后出现启动标识，约每 5 秒输出 `[StarFlash-Seat] SF-005-01 heartbeat 1`、`heartbeat 2` 等。待两次复位分别采集至少三条连续心跳。尚无硬件运行证据。

## 本地证据

以下路径相对项目的 `.local/experiments/005_clean_baseline/`。原始终端输出为 `build.log`，`set.log` 为空。`run.py`、`exit-codes.txt`、Git 状态、配置及 `local-manifest.txt` 留在本地。公开摘要省略绝对路径、个人信息和原始日志，行号与哈希对应本地原件。

| 文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| `baseline.c` | 1053 | `a7a2338334e87d4fba3d9ccd0bbfeb9a8a5dd564a256033f6b86cada84471e09` |
| `BUILD.gn` | 295 | `e6bb5667b914b9cc3a7d6e4f4ab00c655e12a717cd08d83cc68c740bf7b968f7` |
| `build.log` | 77178 | `83293bd7cf4ec5d911815cf4452e0a496dac423832daecba1b93d37746e71f7e` |
| `product-build.log` | 159476 | `223d8b5df67eec29e9e4769913f3edd408b60136adae61c65e4740018a556882` |
| `sdk-build.log` | 152456 | `0ab67423f77f7be2f25379c1d314b762c061542a6efa92ddb0299466c3fb6bb0` |

`artifacts/` 备份上述七项。`sdk-config.diff` 记录副本 14 个配置文件的差异，`inputs-outputs.txt` 记录原始路径和哈希。`verify.py`、`verification.txt`、`entry-objdump.txt` 保存检查方法和结果。
