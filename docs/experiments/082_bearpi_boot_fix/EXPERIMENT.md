# 实验 082 · 小熊派启动计数修正与独立重建

2026-12-31，UTC+8。`feat/seat-sle-dual-board`，HEAD `0e3f327370ec25c2c1d2cba710caded887a22d71`，079 文档和 starflash_bearpi 四件修改中，暂存区空。BearPi-Pico H3863 RevA01 独立 USB，WS63 / evb，sdkv102 1.10.102，LiteOS，`ws63-liteos-app`，RISC-V GCC 7.3.0 ver105.010。Windows PowerShell 5.1.26100.10248、WSL2 Python 3.10.12。HH-D01 / COM6 维持 069 整插接线。

**结果**　18:29:48–18:30:27，独立构建退出 0。移除 [081](../081_bearpi_serial/EXPERIMENT.md) 定位到的 AON 访问，固件改标 `SF-D5-BEARPI-02`。主机回归和包验证通过。本次只构建和核包，用户下载和 COM7 两轮 RST 另验。

> 后续验证　[085](../085_bearpi_fix_flash/EXPERIMENT.md) 用户下载成功，[086](../086_bearpi_fix_serial/EXPERIMENT.md) 两轮启动和周期输出通过，boot 两次均为 1。该版本已保留为小熊派项目应用回退包。

## 修正与验证

- [应用](../../../src/platform/ws63v102/starflash_bearpi/) 去掉 system_boot_status_init 与 get_cpu_utils_reset_count。bearpi_boot.ld 仅附加到 ws63-liteos-app，保留 8 B NOLOAD，记录 32 位启动次数和反码。反码不符或达到 UINT32_MAX 时从 1 起。计数只覆盖记录有效的复位，RST 能否保留 SRAM 待实测。CONFIG_MEMORY_CUSTOMIZE_RSV 保持关闭，该开关会触发原生 main.c:576 的 Flash 擦除。应用无寄存器探测、NV、外设和 SLE 业务。
- 反汇编确认任务从 0xA30C64 读写计数。该处恰为 BSS 结束地址，readelf 显示 NOBITS [0xA30C64,0xA30C6C)，系统栈从 0xA30C70 起，DFX 保留段仍为 0xA85F00 起 252 B。链接断言检查大小与边界。链接报告中 *default* 的 10690672 对应地址数值 0xA32070，SRAM 用量按 MAP 从 0xA00000 至堆起点 0xA32070，204912/548608 B。ELF 中无 system_boot_status_init、hal_reboot_get_ulp_aon_no_poweroff_flag、get_cpu_utils_reset_count 符号。
- 主机 GCC 11.4.0、C11、严格警告和 UBSan，以真实 app_run 宏和 OSAL 桩验证 boot 1、2，反码损坏、上限回绕，两轮 seq 1–4、uptime_s 1/2/4/5，任务创建失败、优先级失败和句柄释放。五套单板测试及 040 回放通过。离线试链使用 078 的已生成依赖和独立输出。正式构建使用全新目录，源码、配置、编译器和依赖另核。

## 构建和核包

工作树根按 [078 构建方法](../078_bearpi_rebuild/EXPERIMENT.md#构建方法) 执行以下命令，复建换新目录。prepare.py 仍核对三个配置指纹，选择应用组件、隔离 OHOS、关闭 LFS 和动态 UART。新增同步应用链接片段。HH 的产品构建目录和原树仅供对照。

~~~bash
src=~/near_link_sdk_starflash/device/soc/hisilicon/ws63v100/sdkv102
sdk=.local/bearpi-082/sdkv102
mkdir -p "$sdk"
rsync -a --safe-links --ignore-existing --exclude=/output/ --exclude=/interim_binary/ws63/libs/ohos/ \
  --exclude=__pycache__/ --exclude=.git/ --stats "$src/" "$sdk/"
python3 src/platform/ws63v102/starflash_bearpi/prepare.py "$sdk"
cd "$sdk"
compiler="$PWD/tools/bin/compiler/riscv/cc_riscv32_musl_105/cc_riscv32_musl/bin"
PATH="$compiler:$HOME/.local/bin:/usr/local/bin:/usr/bin:/bin" PYTHONDONTWRITEBYTECODE=1 python3 build.py -c ws63-liteos-app -nhso
~~~

- CMake 3.22.1、Make 4.3。Flashboot、Loader 分别 159、141 条命令，rv32imc / ilp32。应用 618 条命令，cc_riscv32_musl_fp，`-std=gnu99 -Os -Wall -Wextra -Werror -march=rv32imfc -mabi=ilp32f --short-enums -DBOARD_ASIC -DPRE_ASIC`。615 份依赖、1349 个头文件、388 个包含路径均核对。144 个库含 89 个本次输出、17 个本次重建中间库、36 个预编译及 2 个编译器库，后两类与开发副本、原树同哈希。未链接 HH 产品库、点灯或其他项目应用。平台 AT、Wi-Fi、BT 和雷达仍由 SDK 初始化。
- ELF 入口 0x230300，唯一 app_run 槽 0x2304A4 指向 0x34D7BC，任务 0x34D756，未定义符号 0。libsamples.a 仅 bearpi_boot.c.obj。objcopy 与 unpatch.bin 一致，重放补丁后补 52 B 零与 BIN 一致。两包 CRC16 分别 0xB6E4、0xBE98，16 项分区匹配，6 个带头镜像的正文长度和 SHA-256 匹配。SignSuite=4，签名字段为摘要加零，未证明有效 ECDSA 签名。除应用外包内镜像与 078 相同。全包含启动区、根参数和 NV，排除使用。
- build.log 有 26 条 warning、18 条 new failed1.、16 条中间文件跳过、20 条 is not found，romboot 缺失，计数同 078。项目源无新增编译告警。准备私有辅助脚本时首次生成语法错误，重新生成后各检查通过。正式构建一次。

以下相对隔离 SDK 的 output/ws63/，归档另加 artifacts/ 前缀。

| 文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| acore/ws63-liteos-app/application/samples/libsamples.a | 13436 | `4f2a1b2820a310a2c9c8fd5e3f247d794413a1685006974aa5762ef198a7bb62` |
| acore/ws63-liteos-app/unpatch.bin | 1277772 | `033d19c5911dc6a4ddde176bf0049d32d815d4655dca05ccca4a2cedac56d458` |
| acore/ws63-liteos-app/ws63-liteos-app.elf | 17357140 | `23288b1e5517aeeb43ebed4f152f7dc2175dc48ca9310160c2ca8188f701263e` |
| acore/ws63-liteos-app/ws63-liteos-app.map | 7209064 | `1d07ceae8426a5400cc74917aaa70fa5c6ec92f8974b999e3d378c1fc994c665` |
| acore/ws63-liteos-app/ws63-liteos-app.bin | 1277824 | `548c806d6f7ed1e0b2c516c68af53a058b28b8adde40de84d07fed260799d25e` |
| acore/ws63-liteos-app/ws63-liteos-app-sign.bin | 1278592 | `d97279cd791b9425c9e11832997487270f394465bbb3148ec1e760de9c453c20` |
| acore/ws63-loaderboot/root_loaderboot_sign.bin | 31424 | `23d328f50dfb5573891f2737ba263b3d38f929121c3feed9cd84de043480d163` |
| fwpkg/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg | 1310164 | `fdd9770f4506c25aea4192185ecce08cb56dfb5bda5bb818a426db3dd86e3c47` |
| fwpkg/ws63-liteos-app/ws63-liteos-app_all.fwpkg | 1437352 | `befe0681280e5e156526526b5702e70acb3f2c96503bee81149ab80fdde6b32e` |

## 用户重试候选

仅限本板 `.local/experiments/082_bearpi_boot_fix/BearPi_COM7_082/BearPi-H3863_082_SF-D5-BEARPI-02_load_only.fwpkg`，1310164 B，SHA-256 `fdd9770f4506c25aea4192185ecce08cb56dfb5bda5bb818a426db3dd86e3c47`。Windows 与 WSL 复算一致，实际 BurnTool 与 080 同哈希。18:31:50 仅枚举到 COM6，复接后须重新确认 CH340 COM7。

| 文件 | 类型 | 包内偏移 | 长度 | 地址 | Burn Size |
| --- | ---: | ---: | ---: | ---: | ---: |
| root_loaderboot_sign.bin | 0 | 0x74 | 0x7AC0 | 0 | 0x200000 |
| ws63-liteos-app-sign.bin | 1 | 0x7B44 | 0x138280 | 0x230000 | 0x138280 |

Loader 加载至 RAM。按默认表应用物理分区 [0x030000,0x270000)，镜像止于 0x168280。normal 以 4 KiB 估算物理 [0x030000,0x169000)，映射 [0x230000,0x369000)。包内无启动区、分区表、NV、eFuse 写入。实物布局、校准状态、实际擦除范围未读回，平台可能修复 SR 或初始化 NV。原厂恢复可选，实测通过后保留同板项目包。

1. 用户自行决定重试。BurnTool 断开，关闭 Auto burn，重新 Select file 选上述 082，核对 WS63、921600、normal 和表内两项。排除 078 和 HH 包。
2. 接回小熊派 USB，核对 CH340 COM7。Connect 后短按一次小熊派 RST，见 Ready for download 再单次 Send file。禁止全片擦除、额外 NV 和 eFuse 操作。失败即停，保留日志。
3. 见 All images burn successfully 后 Disconnect。确认成功并释放 COM7 后按窗口分两轮 RST，每轮观察至少 60 s，核对唯一标识、版本、boot、递增 seq 和 uptime_s、告警与异常复位。

## 私有证据

在本次私有目录执行以下脱敏命令，`$base` 对应该目录的 UNC 路径。

~~~bash
powershell.exe -NoProfile -NonInteractive -Command '$base="<实验私有目录>"; [Console]::OutputEncoding=[Text.Encoding]::UTF8; & ([scriptblock]::Create([IO.File]::ReadAllText($base+"\windows.txt")))' > windows-result.txt 2>&1
~~~

私有目录的 Python 记录器 build.py 运行上述 SDK 命令。check069.py、precheck.py、host.py、regression.py、trial.py 在正式构建前运行，archive.py、verify-package.py、audit.py、post.py、finalize.py、candidate.py 在构建后运行。069 前后两份各 109 项、现用 96 项、产物 9 项一致。078、079 清单复算通过。082 SDK 和归档 39 项产物一致。本树 `.local/experiments/082_bearpi_boot_fix/` 和主树 `.local/backups/20261231-seat-sle/082_bearpi_boot_fix/` 两份各校验 1324 项通过，共用存储介质。绝对路径和命令见 manifest.txt、commands.txt。

| 文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| build.log | 155791 | `bd2fe6b176483a9ef86e76af3f0b4df3ff07ebdb2f38a05cfa2c2320d94bb7c9` |
| artifacts.sha256 | 4736 | `1d029f688b417d3eba61be3a085fcf574851ff8fa304a731a71274f425223c73` |
| windows-result.txt | 661 | `55e664a395b514489e140a8bbe54a257d1277911e23fd478b185090da8d96531` |
| checksums.sha256 | 205241 | `640ad296912094a29c867c54015d358508b9bfc8bdaaf32910f5ff7174f7487a` |
