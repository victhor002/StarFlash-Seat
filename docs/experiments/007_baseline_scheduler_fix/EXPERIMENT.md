# 实验 007 · HH-D01 启动调度修正与构建

2026-12-29 21:49:55–21:50:28（UTC+8）。针对[实验 006](../006_baseline_serial/EXPERIMENT.md)在初始化阶段反复发生的读异常，构建 `SF-007-01`。产品构建、封包、静态检查及主机模拟检查通过。本实验仅构建。后续下载记录见[008](../008_scheduler_fix_flash/EXPERIMENT.md)、[009](../009_scheduler_fix_flash/EXPERIMENT.md)，两轮启动结果见[010](../010_scheduler_fix_serial/EXPERIMENT.md)。

## 变更与环境

- 目标板为 HiHope HH-D01，WS63 系列，规格书标称 4 MB Flash。实物 Flash ID 与 PCB 修订待核实。006 在 `osKernelStart` 之前设置优先级，回溯经过 `LOS_TaskPriSet`、抢占调度和 `OsTaskSwitchCheck`，后者读取了零地址。
- [应用入口](../../../src/platform/ws63v102/starflash_baseline/baseline.c)参照 sdkv102 的 `application/samples/peripheral/blinky/blinky_demo.c` 第 38–51 行，在创建任务前调用 `osal_kthread_lock`。任务创建失败时先解锁再打印，创建成功时设置优先级并释放 detached 任务的 OSAL 句柄，再解锁并检查优先级设置结果。任务栈 4096 字节，优先级 24，心跳间隔配置 5000 ms。
- 构建时 `main`，HEAD `446c5274fb84ff39a49e8d97b468c24af9e5a416`。9 个文档和 `baseline.c` 有未暂存修改，实验 002 和 006 的记录未跟踪，暂存区为空。Git 快照和实际编译输入见本地证据。
- WSL2 Ubuntu 22.04.5，OpenHarmony 5.1.0.108，`nearlink_dk_3863`、`mini`、`liteos_m`，sdkv102 `1.10.102`，LiteOS 208.5.0，目标 `ws63-liteos-app`。沿用[构建计划](../../BASELINE_BUILD_PLAN.md)第 3、6 节环境。Python 3.10.12、ohos-build 1.0.0、GN 2023 (d823fd85)、Ninja 1.12.0、CMake 3.22.1、Make 4.3、RISC-V GCC 7.3.0（ver105.010）。

## 命令和结果

1. 在项目根运行 `python3 .local/experiments/007_baseline_scheduler_fix/run.py`。核对[实验 005 清单](../005_clean_baseline/artifacts.sha256)后将工作副本的 `out/`、sdkv102 的 `output/`、`interim_binary/ws63/libs/ohos/` 及原应用源码移入本地 `previous-005/`。核对新源码、`BUILD.gn` 与副本 `applications/sample/wifi-iot/app/starflash_baseline/` 一致。原树及副本的 14 对配置文件哈希与 005 记录相符，`out/ohos_config.json` 与 005 一致，产品 `args.gn` 仅两个时间字段有变化。
2. 脚本在 `~/near_link_sdk_starflash` 根运行 `hb set -p nearlink_dk_3863` 和 `hb build`，退出码均为 0。`build.log` 第 93、130、234、590、614、617 行分别记录应用编译、应用库与文件系统库归档、`sdkv102:run_sdk_build`、547/547 和产品构建成功。`sdk-build.log` 第 2020、2036 行记录目标构建成功和 `packet success!`。
3. 在项目根运行 `python3 .local/experiments/007_baseline_scheduler_fix/verify.py`。核查 59 份配置、Ninja、日志、链接与 MAP 文件，未检出原树路径、旧 SDK 路径和 OLED 演示入口。619 个 SDK 应用编译单元均位于副本 sdkv102。产品的 33 个静态库与 SDK 对应中间库一致，链接命令从该处引用 32 个，另一个为 `libmbedtls.a`。ELF、BIN、签名应用和 FWPkg 都包含新启动标识与心跳格式串，均未检出 003、004、005 标识及旧演示位图。
4. MAP 第 38918–38922、79854–79857 行显示唯一 `app_run` 指针来自 `libstarflash_baseline.a`。在应用输出目录用 `riscv32-linux-musl-objdump -s -j startup --start-address=0x2304a4 --stop-address=0x2304a8 ws63-liteos-app.elf` 读得 `f6ec3600`，小端对应 `starflash_baseline_entry` 的 `0x36ECF6`。用 `-d --disassemble=starflash_baseline_entry` 和 `-d --disassemble=baseline_task` 检查调用顺序。`0x36ED0A` 加锁，`0x36ED22` 创建任务，失败分支在 `0x36ED28` 解锁，成功分支在 `0x36ED4A` 设置优先级、`0x36ED52` 释放句柄、`0x36ED56` 解锁。`baseline_task` 位于 `0x36ED6E`，循环中先等待 5000 ms，再递增并打印。
5. 反汇编确认 OSAL 包装函数跳转到 `LOS_TaskLock` 和 `LOS_TaskUnlock`。`OsPreemptable` 检查锁计数，解锁时触发调度还需检查待调度标志及 `g_taskScheduled`。运行 `python3 .local/experiments/007_baseline_scheduler_fix/check-entry.py`，用主机 GCC 11.4.0 和模拟 OSAL 验证正常、创建失败、设置优先级失败三条路径。均成对加解锁，成功创建的句柄各释放一次，两个失败分支均在解锁后打印。模拟检查只覆盖入口的调用顺序与错误处理。
6. 初次复用 005 的包检查时，第 30 行查找 `SF-005-01 baseline started` 的断言失败。针对本次标识运行 `python3 .local/experiments/007_baseline_scheduler_fix/verify-package.py`，同时排除旧标识。包头 CRC16 重算为 `0xA79C`，长度、7 项边界、填充、Loader、参数表和签名应用均匹配。前六项元数据和内容与 005、001、套件 OLED 恢复候选逐字节相同。与 005 相比，第七项应用由 `0x148B80` 增至 `0x148BC0`，增加 64 字节。

## 产物与镜像清单

在副本根和本地 `artifacts/` 分别用 `sha256sum -c` 核对[相对路径与 SHA-256](artifacts.sha256)，均通过 7/7。另复核 005 备份 7/7 和 001 原树 3/3。两份新 FWPkg 逐字节相同。Windows PowerShell 通过 WSL 共享路径对产品包执行 `Get-Item` 和 `Get-FileHash -Algorithm SHA256`，结果一致。

**副本的同名产品路径现指向 007。** 文件为 `out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_all.fwpkg`，1,505,256 字节，SHA-256 为 `ae498657f24a15e3cf26dbe486150ed175ae5f4496ef6fecc87643fbfb66d4e3`。应用库 3,462 字节，ELF 17,391,416 字节，MAP 7,964,554 字节，BIN 1,345,728 字节，签名 BIN 1,346,496 字节。

| 包内镜像 | File Index | File Size | Burn Addr | Burn Size | Type | normal 估算影响的映射地址范围，右端不含 |
| --- | ---: | ---: | ---: | ---: | ---: | --- |
| `root_loaderboot_sign.bin` | `0x178` | `0x7AC0` | `0x0` | `0x200000` | 0 | 下载 Loader，单列 |
| `root_params_sign.bin` | `0x7C48` | `0x780` | `0x200000` | `0x780` | 1 | `[0x200000, 0x201000)` |
| `ssb_sign.bin` | `0x83D8` | `0x5480` | `0x202000` | `0x5480` | 1 | `[0x202000, 0x208000)` |
| `flashboot_sign.bin` | `0xD868` | `0xC1C0` | `0x220000` | `0xC1C0` | 1 | `[0x220000, 0x22D000)` |
| `flashboot_backup_sign.bin` | `0x19A38` | `0xC1C0` | `0x210000` | `0xC1C0` | 1 | `[0x210000, 0x21D000)` |
| `ws63_all_nv.bin` | `0x25C08` | `0x1000` | `0x5FC000` | `0x4000` | 1 | `[0x5FC000, 0x600000)` |
| `ws63-liteos-app-sign.bin` | `0x26C18` | `0x148BC0` | `0x230000` | `0x148BC0` | 1 | `[0x230000, 0x379000)` |

## 复测前的覆盖范围与恢复

- 按[擦除依据](../002_baseline_flash/FLASH_PREPARATION.md#normal-擦除范围的判断依据)以 4 KiB 向上取整。六段范围与 005 相同，均在标称容量内，互不相交。根参数与分区表所在首扇区包括参数分区外的 `[0x200800, 0x201000)`。包内没有 Type 3 或 eFuse 镜像。工具实际擦除长度未实测。
- 运行 NV 文件为 4 KiB，可能擦除整个 16 KiB 运行 NV 分区，原有设置或校准数据可能丢失。按包内分区表估算，避开客户工厂区和 NV 备份区。用户此前确认 A，无需备份个人配置或数据。
- 复核[恢复候选](../002_baseline_flash/FLASH_PREPARATION.md#恢复准备与授权范围) `01_oled_demo-2026-2-4.fwpkg`，1,509,672 字节，SHA-256 为 `f651f27d234cab9c5ce8f8293d4c0a0e18f27b94abf1d0ebfd75447f709ecadd`。仅用于恢复演示，无法找回个性化 NV。中断或持续异常时保留日志，先核实能否重新进入下载模式。实板恢复能力未验证，恢复写入另行授权。
- 005 的一次授权已在[实验 002](../002_baseline_flash/EXPERIMENT.md)使用。007 的单次授权见[实验 008](../008_scheduler_fix_flash/EXPERIMENT.md)。断开连接并关闭 Auto burn，重新用 Select file 选择新包，核对 WS63、COM6、921600、normal、7 行和末行两个 `0x148BC0`。禁止全片擦除和 eFuse 操作。

## 警告与验收判据

产品日志仍有 GN 忽略 `precise_branch`、9 处隐式函数声明，SDK 日志有 `coap_net.c` 三处跳过初始化和 18 次 `new failed1.`。签名工具该提示含义待查，未独立验签。复测时比对 006 的早期 Flash 初始化、IRQ 53、LittleFS 与持久化错误。

两次 RST 分别从复位前开始录制 COM6、115200、8N1、无流控的原始字节和时间戳。每轮应出现 `[StarFlash-Seat] SF-007-01 baseline started`，随后 `[StarFlash-Seat] SF-007-01 heartbeat 1`、`heartbeat 2`、`heartbeat 3` 连续递增，间隔约 5 秒，期间无异常或意外重启。分别记录计数、间隔和错误输出。

## 本地证据

相对项目的 `.local/experiments/007_baseline_scheduler_fix/`。公开摘要省略账号、绝对路径和完整编译输出，原始文件保留本地。`checksums.sha256` 核验目录下 27 个文件，含命令脚本、退出码、Git 快照、编译输入清单、配置及日志。`artifacts/` 存七项产物，旧版本备份见 `.local/experiments/005_clean_baseline/artifacts/`。

| 原件 | 字节 | SHA-256 |
| --- | ---: | --- |
| `baseline.c` | 1271 | `97165a84517fbd6906e553b8d5fcdbfbdf8405dcc2a047ccbe7cfbb1fc9280e3` |
| `BUILD.gn` | 295 | `e6bb5667b914b9cc3a7d6e4f4ab00c655e12a717cd08d83cc68c740bf7b968f7` |
| `build.log` | 77179 | `e9b375ef058d94d909280c3c81e6c94b71c729a499ce4725d8e590cbad990f05` |
| `product-build.log` | 159476 | `70e803aa6af9b4674f79694e342ef94f3adf793c4373ee3053d9cecd5e11499f` |
| `sdk-build.log` | 152456 | `b6966299f4245eeb6c6e0adf09a33ec5f8fab4024dc60f97ec53f934596778c6` |
| `verification.txt` | 2180 | `e4149c31c406cbbe954ff357045c8f1c2471161e0b1a755b47ab19cbd36ec9c6` |
| `package-check.txt` | 1962 | `2298d49e52a2172ebdbad443071aecae08c7d3ab7ded9db8c7cbb34701cf3c87` |
| `entry-objdump.txt` | 4580 | `371f30f0741883e0d70b26b8b1d70ef48cd50a8f190d0fbf4534a16a9dc7c9e4` |
| `scheduler-objdump.txt` | 3967 | `6a1f4879c27e628683cfd971b564693e69bc3a3c398fe169fcb7c2868d77ecaf` |
| `check-entry.txt` | 204 | `7b924eac0555bcc54a65f4746105cac14acbcfdb312ac63829b0bcfa27d80136` |
| `windows-check.txt` | 75 | `a8fdda34c626fe6bedc3ebcc69df3e2ccca06cd990b6aa453e97041630f4ea19` |
