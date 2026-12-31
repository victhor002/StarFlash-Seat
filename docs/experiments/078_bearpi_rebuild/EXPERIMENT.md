# 实验 078 · BearPi 最小应用独立重建与核包

2026-12-31，UTC+8，WSL2。`feat/seat-sle-dual-board`，HEAD `63784be5c285f63f1d76e246842524860bf843a3`，构建时仅有未跟踪的 `src/platform/ws63v102/starflash_bearpi/` 三件，暂存区空。目标 BearPi-Pico H3863 RevA01，WS63 / evb，sdkv102 1.10.102，LiteOS，Python 3.10.12、CMake 3.22.1、GNU Make 4.3、RISC-V GCC 7.3.0 ver105.010。HH-D01 保留 069 整插与 P02/GND。仅在主机执行，未接触设备、串口或下载模式。

**结果**　路线 A 原生构建成功，`SF-D5-BEARPI-01` 是唯一应用。两项包通过结构与载荷完整性检查。RevA01 首次写入暂缓，签名字段、NV 启动行为和实物恢复条件见下及[首次写入核验](../../D5_SLE_COMPATIBILITY.md#首次写入核验)。D5.2 实板验收待做。

## 构建方法

[077](../077_bearpi_build/EXPERIMENT.md) 失败后，从已核验的 069 开发副本重新复制。`prepare.py` 核对 069 三个文件指纹，拒绝旧输出、OHOS 中间库及已有 custom。仅在隔离副本改动 ws63/config.py 的应用组件、libs_url/ws63/cmake/ohos.cmake 的应用清单和 ws63_liteos_app.config。原生应用去掉 OHOS、LittleFS 及旧演示，选 cjson，关闭 `CONFIG_MIDDLEWARE_SUPPORT_LFS` 与 NV 动态串口选择。通过 `application/samples/custom` 同步[入口与 CMake](../../../src/platform/ws63v102/starflash_bearpi/)，不经过产品 GN、hm_build.sh 或 hb。HH 产品继续使用[基线流程](../../BASELINE_BUILD_PLAN.md#31-课程应用使用-hb-build)。

实际准备命令如下。复建另选空目录和新实验号，077、078 现场均已占用。

~~~bash
src=~/near_link_sdk_starflash/device/soc/hisilicon/ws63v100/sdkv102
sdk=.local/bearpi-078/sdkv102
mkdir -p "$sdk"
rsync -a --safe-links --ignore-existing --exclude=/output/ --exclude=/interim_binary/ws63/libs/ohos/ \
  --exclude=__pycache__/ --exclude=.git/ --stats "$src/" "$sdk/"
python3 src/platform/ws63v102/starflash_bearpi/prepare.py "$sdk"
~~~

私有目录执行 `python3 check069.py`、`python3 precheck.py`、`python3 host.py`、`python3 build.py`。最后一条为记录器，启动下列 SDK 命令并保存 stdout、stderr 及退出码。17:41:39–17:42:06，退出 0，Flashboot、Loader、应用和 packet 成功。

~~~bash
cd .local/bearpi-078/sdkv102
compiler="$PWD/tools/bin/compiler/riscv/cc_riscv32_musl_105/cc_riscv32_musl/bin"
PATH="$compiler:$HOME/.local/bin:/usr/local/bin:/usr/bin:/bin" PYTHONDONTWRITEBYTECODE=1 python3 build.py -c ws63-liteos-app -nhso
~~~

## 编译、链接和启动路径

- Flashboot、Loader 分别 159、141 条命令，rv32imc / ilp32，入口 0xA28300、0xA20380。应用 618 条命令，615 份 .obj.d，1349 个不同 .h，388 个归一化包含路径，源和依赖均在隔离 sdkv102。应用使用 cc_riscv32_musl_fp，`-std=gnu99 -Os -Wall -Wextra -Werror -march=rv32imfc -mabi=ilp32f --short-enums -DBOARD_ASIC -DPRE_ASIC`，强制包含本轮 mconfig.h 和 LiteOS menuconfig.h。版本取自 `SDK_VERSION`。
- 应用 MAP 的 144 个不同归档中，89 个在本次输出构建，17 个在 interim_binary/ws63/libs/wifi 重建（含 libcjson.a，逐库比对 ar 成员与生成命令），36 个预编译和 2 个编译器库与 069 副本及原树同路径哈希相同。后者包括 LiteOS、libplat_patch、libbt_host、libbgtp、libmbedtls 等。Flashboot 和 Loader 分别 65、52 个库。无 sdkv100、HiHope 产品库、starflash_seat、默认点灯或 LittleFS 入口。`OHOS_SystemInit` 为 SDK 弱空实现。SDK 基础 AT、Wi-Fi、BT 任务与 ADC 驱动配置仍存在，应用只做启动和计时输出。
- ELF32 RISC-V，RVC、单精度浮点 ABI，入口 0x230300，未定义符号 0。使用 `drivers/chips/ws63/rom_config/acore/acore.sym`、本轮 linker.lds 和 ROM patch。libsamples.a 只有 bearpi_boot.c.obj。`app_tasks_init` 先于 `osKernelStart`，唯一槽 [0x2304A4,0x2304A8) 在 ELF 与包内均指向 `bearpi_entry` 0x34DA1E，任务 0x34D9CE。重跑 objcopy 与 unpatch.bin 一致，独立重放 patch_riscv.py 后与 BIN 相差末尾 20 B 零填充，补齐后逐字节一致。未补齐长度 1278380 B，补丁修改 390 B，偏移 0x410–0xAC6。链接报告 ITCM 13256/16384、DTCM 14988/16384、SRAM 204928/548608、保留段 252/256 B。堆和任务栈运行余量待测。
- `osal_printk → ConsoleVprintf → OsVprintf → UartPuts → uapi_uart_write`，DEBUG/AT UART0 115200 8N1，LOG UART1 921600。`uart.c:1206` 按 bus 调用 `uart_port_config_pinmux`，BOARD_ASIC 选 UART0 TX/RX 对应 P17/18。`CONFIG_DYNAMIC_UART_ID_BINDDING` 关闭。参考图 USB 串口和排针 UART1 分开。实板输出待核。
- 任务 BearPiBoot，优先级 24，栈请求 4096 B。原生 main 未调用 show_reboot_info，应用一次调用 `system_boot_status_init`，`boot=get_cpu_utils_reset_count()+1`。SDK 使用 AON 标记与 .preserve，冷启动从 1 起，未新增持久写入。RST 后是否保留计数待测。seq 在每轮启动后从 1 起，间隔请求 1000 ms。uptime_s 由 64 位 `osal_get_jiffies` 和每秒 tick 数计算，配置 100 Hz，输出为 32 位秒。

## 产物与包边界

原生产品包只有 SDK 输出，归档路径加 `artifacts/` 前缀。按包内镜像名和下表哈希认定版本。

| SDK `output/ws63/` 下的路径 | 字节 | SHA-256 |
| --- | ---: | --- |
| `acore/boot_bin/ssb.bin` | 20864 | `75b42042212b4f673551f2f810c0b1e7010f6d18d41a491ab9bae6398289c86a` |
| `acore/boot_bin/ssb_sign.bin` | 21632 | `78370b024353332394cae878d99b7029fa679dfdc41491134e5e0d04269dd5eb` |
| `acore/nv_bin/ws63_all_nv.bin` | 4096 | `4b76ee83bc0e055071075e4b89c54adad5ce0b6956dfc672b5e2ffe6ca32e141` |
| `acore/param_bin/params.bin` | 1024 | `1876aafdcb66a3f66a87a8496eeb78f031f65a543147250b388115c4844b39c3` |
| `acore/param_bin/root_params_sign.bin` | 1920 | `72ea3a5eba4474777e13364977c8a8213f3e743fd52f3c59e3d84426e65ee845` |
| `acore/ws63-flashboot/flashboot.bin` | 48832 | `2e85ca85a775c1208059c1345381cb72a48e6e6cd4d6a6ba35ae405228b2d6eb` |
| `acore/ws63-flashboot/flashboot.elf` | 735372 | `17abb2dab3ed2e33340ecc288fc91ea6cfb8012160d295da542a1e7f4829383d` |
| `acore/ws63-flashboot/flashboot.map` | 499679 | `f7653c66ad005d446183ef8a571c973e30eb4be86d1ec872cafb43c503904f46` |
| `acore/ws63-flashboot/flashboot_backup_sign.bin` | 49600 | `9e1bc6ef5f72e952e1644a24aedc015406874e95bd3197f11c406c0b0551075d` |
| `acore/ws63-flashboot/flashboot_sign.bin` | 49600 | `775150b8110063cfe1ce0f81f98357dbb327241f794a9c92b14688f94b4380ba` |
| `acore/ws63-liteos-app/application/samples/libsamples.a` | 15892 | `39fdfb99c582c5f6ef491603bf2e0b34043a2fd453b9d394cb6e610933b4cf3d` |
| `acore/ws63-liteos-app/unpatch.bin` | 1278380 | `d8c1e9ab40df3044bada2144659a5b502120eb36028547bdc84783da7b5d4a31` |
| `acore/ws63-liteos-app/ws63-liteos-app-sign.bin` | 1279168 | `910302ec6b10ac013a3f4619ca3421d3d8ecd62f140440e9e428d50061ef576c` |
| `acore/ws63-liteos-app/ws63-liteos-app.bin` | 1278400 | `0c4ab62e53041d5ab4c8b4a9c3481d3b8f495d40465ea7d740e39c6901480e3e` |
| `acore/ws63-liteos-app/ws63-liteos-app.elf` | 17353964 | `ac59fddd6ecb0b67004ad4e4efe3d5ffbd746cad79bc8b30ec44b045710a493f` |
| `acore/ws63-liteos-app/ws63-liteos-app.map` | 7209237 | `add36f187c2a8857b56431843efa68ddeeec513379315415d6b1d679e476ea88` |
| `acore/ws63-loaderboot/loaderboot.bin` | 30528 | `f95dd20576b503c953827c3f526a05b4b250c74337feec65f94dd36bcac933d3` |
| `acore/ws63-loaderboot/loaderboot.elf` | 609848 | `1fcd7910bea92542589a4eceee2e48be748daf44d9ab31d59f1c0c5d83708cb6` |
| `acore/ws63-loaderboot/loaderboot.map` | 431170 | `95d4f5c60aea67287a6221ddc7ba8bf1b7f613d2b6995c45f06c971e4fb49d05` |
| `acore/ws63-loaderboot/root_loaderboot_sign.bin` | 31424 | `23d328f50dfb5573891f2737ba263b3d38f929121c3feed9cd84de043480d163` |
| `fwpkg/ws63-liteos-app/ws63-liteos-app_all.fwpkg` | 1437928 | `c94ab1d6b6c5907722578fd64c888817af6477ed64f2370df0105b32c9762434` |
| `fwpkg/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg` | 1310740 | `f1062ce351bf5ce84be4eb31bf287cb8d9bd9e274ab76ee4a58f73108bced53c` |

按 [002 的包格式与 normal 擦除依据](../002_baseline_flash/FLASH_PREPARATION.md#normal-擦除范围的判断依据)检查。两包 magic、总长、记录偏移、16 B 尾部、头 CRC16（全包 0x313D、两项 0xB10D）通过。全包根参数去掉 0x380 头与 params.bin 相同，16 项分区全部匹配 JSON。两项包中 Loader 和应用的地址、类型、Burn Size 与载荷均同全包。下表区间为映射地址、右端不含，按 4 KiB 估算，实际工具下发待核。

| 镜像 | 出现位置 | 类型 | 长度 / Burn Size | 映射覆盖估算 |
| --- | --- | ---: | --- | --- |
| root_loaderboot_sign | 两包 | 0 | 0x7AC0 / 0x200000 | Addr 字段 0，RAM 加载，头 0x380 |
| root_params_sign | 全包 | 1 | 0x780 / 0x780 | [0x200000,0x201000)，超根参数分区 0x800 |
| ssb_sign | 全包 | 1 | 0x5480 / 0x5480 | [0x202000,0x208000) |
| flashboot_sign | 全包 | 1 | 0xC1C0 / 0xC1C0 | [0x220000,0x22D000) |
| flashboot_backup_sign | 全包 | 1 | 0xC1C0 / 0xC1C0 | [0x210000,0x21D000) |
| ws63_all_nv | 全包 | 1 | 0x1000 / 0x4000 | [0x5FC000,0x600000) |
| ws63-liteos-app-sign | 两包 | 1 | 0x1384C0 / 0x1384C0 | [0x230000,0x369000) |

- 两项包索引 0x74、0x7B44。应用头 0x300，正文 0x1381C0。默认应用分区物理 [0x30000,0x270000)，容量 0x240000，镜像止于偏移 0x1684C0，剩余 0x107B40。扇区止于偏移 0x169000，尾部多计 0xB40。按默认表避开根参数、SSB、主备 Flashboot、客户区、NV 备份、FOTA、崩溃区和运行 NV。两包均无 type 3，SDK 本地生成的 efuse_cfg.bin、产测镜像及工厂 NV 未入包。全包改写启动区和运行 NV，排除使用。
- 六个带头镜像的正文与各自 BIN、长度字段及 SHA-256 匹配。按 `secure_verify_boot.h` 和 `secure_verify_boot.c` 检查，Loader 首次以 cryptography 3.4.8 做 BrainpoolP256r1 / SHA-256 验签报 `InvalidSignature`。六个镜像的扩展公钥区均为零，两个 64 B 签名字段均为相应头段的 SHA-256 加 32 B 零。应用及 Loader 配置 `SignSuite=4`，与官方文本分行相同。仅通过完整性检查，不能认定为有效的 ECDSA 签名或实板接受。076 日志中的校验状态需结合厂商适用说明。

## 验证与留证

- 主机 GCC 11.4.0，`python3 host.py` 以 C11、严格警告、UBSan、真实 app_run 宏和 OSAL/保留区桩验证两个模拟 boot 值 1/8、两轮 seq 1–4、运行时间 1/2/4/5、任务创建及优先级失败和句柄释放。`python3 regression.py` 跑过现有五套单板测试，040 回放 97 条、23 个完整区间。均为主机结果。
- build.log 有 26 行 `warning:`（Kconfig 15、NV 8、libcoap 3），签名工具 `new failed1.` 18 行，分类计数同 069。16 条阶段中间文件跳过，含可选 HiLink 和 SSB 目标，实际全包 SSB 正文匹配本地预置 ssb.bin。20 条源码缺失回退提示，核对实际加载库。romboot 缺失、ROM 合并跳过，应用 _rom.bin 为 0 B。无项目编译告警。独立复核时首次重放补丁脚本遇 SIGSEGV，原因未定，启用 Python 故障输出后重放通过。正式构建未报此错。
- `python3 audit.py`、`python3 verify-package.py`、`python3 post.py <隔离 SDK>` 分别核依赖与入口、包结构与摘要、补丁与库成员。初次验签失败另留 initial-check.txt。`archive.py`、`finalize.py`、`backup.py` 留存快照和复算。069 两份 109 项、现用 96 项、9 项产物前后一致。未执行下载、串口启动、RF 或跨板测试。
- D5 工作树 `.local/experiments/078_bearpi_rebuild/` 和主树 `.local/backups/20261231-seat-sle/078_bearpi_rebuild/` 各 `sha256sum -c checksums.sha256` 通过 1317/1317，清单 204658 B，SHA-256 `5d3949993382bf42b98acfc7e9cfca22a70e9ec6b8aa7d00f44f6977469a736a`。build.log 155781 B，SHA-256 `089c9202950c255a786fd07d604a8112c630ad05961b39aa329c62193bae55a8`。详见 commands.txt、manifest.txt、inventory.txt、files.txt、source、config、original、evidence、links、deps、rebuilt、artifacts（39 项）、host.txt、regression.txt、audit.txt、package-check.txt 与 official-check.txt。官方比对原文全套在 077 私有 official 下。两份备份共用存储介质。
