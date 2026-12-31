# 实验 077 · BearPi 原生独立构建失败

2026-12-31，UTC+8，WSL2。`feat/seat-sle-dual-board`，HEAD `63784be5c285f63f1d76e246842524860bf843a3`，构建时仅有未跟踪的 `src/platform/ws63v102/starflash_bearpi/` 三件，暂存区空。目标 BearPi-Pico H3863 RevA01，WS63 / evb，sdkv102 1.10.102，LiteOS，Python 3.10.12、CMake 3.22.1、GNU Make 4.3、RISC-V GCC 7.3.0 ver105.010。HH-D01 保留 069 整插与 P02/GND。仅在主机执行，未接触设备、串口或下载模式。

## 方法与结果

验证路线 A 能否从 069 开发副本拆出原生 `ws63-liteos-app`。构建前复核两份 069 各 109 项、现用 96 项及 9 项产物。以 069 副本内的 sdkv102 为源，工作树根执行以下命令。复查 077 必须取本次私有 `source/prepare.py` 快照（SHA-256 `7d8522abc35b4a521fc5d3aba8606eaadcbb9b79fba20487a8b45fe0f5898414`），现行脚本含 [078 修正](../078_bearpi_rebuild/EXPERIMENT.md)。

~~~bash
src=~/near_link_sdk_starflash/device/soc/hisilicon/ws63v100/sdkv102
sdk=.local/bearpi/sdkv102
mkdir -p "$sdk"
rsync -a --safe-links --ignore-existing --exclude=/output/ --exclude=/interim_binary/ws63/libs/ohos/ \
  --exclude=/ws63-liteos-app/ --exclude=__pycache__/ --exclude=.git/ --stats "$src/" "$sdk/"
rsync -a --ignore-existing "$src/ws63-liteos-app/" "$sdk/ws63-liteos-app/"
python3 src/platform/ws63v102/starflash_bearpi/prepare.py "$sdk"
python3 .local/experiments/077_bearpi_build/build.py
~~~

- `ws63-liteos-app/` 仅含原树同哈希的预编译 libmbedtls.a。移除目标与 ohos.cmake 中该应用的产品库，改选 SDK cjson，固定 UART0，使用 samples/custom。私有目录执行 `python3 host.py`、`python3 precheck.py`，主机桩及以 069 参数调整 UART 后的交叉语法检查通过。语法检查只编译新应用，未覆盖 SDK main。
- 17:40:06–17:40:13。记录器以隔离 SDK 为工作目录，构建进程 PATH 同 [078](../078_bearpi_rebuild/EXPERIMENT.md)，实际 `python3 build.py -c ws63-liteos-app -nhso` 退出 1。Flashboot、Loader 成功。build.log 第 1118 行 `application/ws63/ws63_liteos_application/main.c:84:10` 缺 `littlefs_adapt.h`。原生库清单已移除文件系统适配层，沿用的 `CONFIG_MIDDLEWARE_SUPPORT_LFS=y` 仍触发 include 和启动挂载。小熊派官方配置关闭该项。保留失败副本，转 078 新建副本关闭 LFS。
- 24 行 `warning:`（Kconfig 15、NV 6、libcoap 3），签名工具 `new failed1.` 11 次，中间文件跳过 12 项。无应用 ELF、MAP、BIN 或 FWPkg。下列仅为引导组件，禁止用于下载。

| SDK `output/ws63/` 下的路径 | 字节 | SHA-256 |
| --- | ---: | --- |
| `acore/ws63-flashboot/flashboot.bin` | 48832 | `2e85ca85a775c1208059c1345381cb72a48e6e6cd4d6a6ba35ae405228b2d6eb` |
| `acore/ws63-flashboot/flashboot.elf` | 732684 | `58e0c7aa6c74e5ff3311f56efa01fd2e62acef8022b938144efc432c0f2d1ef3` |
| `acore/ws63-flashboot/flashboot.map` | 499303 | `c5136606ec908c69e2bb8d1cd35b702cdd362492911817e945dcf2ac9c7340a2` |
| `acore/ws63-flashboot/flashboot_backup_sign.bin` | 49600 | `9e1bc6ef5f72e952e1644a24aedc015406874e95bd3197f11c406c0b0551075d` |
| `acore/ws63-flashboot/flashboot_sign.bin` | 49600 | `775150b8110063cfe1ce0f81f98357dbb327241f794a9c92b14688f94b4380ba` |
| `acore/ws63-loaderboot/loaderboot.bin` | 30528 | `f95dd20576b503c953827c3f526a05b4b250c74337feec65f94dd36bcac933d3` |
| `acore/ws63-loaderboot/loaderboot.elf` | 607744 | `71b92d20fd55434b64b49578ef3e2ef3266a858ce86a46e56d250c77dc46248b` |
| `acore/ws63-loaderboot/loaderboot.map` | 430794 | `a86d977981a8f426ccaa10e3e89100b1cacad9cfaf16e9ba84d9b032b4c2922a` |
| `acore/ws63-loaderboot/root_loaderboot_sign.bin` | 31424 | `23d328f50dfb5573891f2737ba263b3d38f929121c3feed9cd84de043480d163` |

## 证据

D5 树 `.local/experiments/077_bearpi_build/` 与主树 `.local/backups/20261231-seat-sle/077_bearpi_build/` 各 `sha256sum -c checksums.sha256` 通过 345/345。原件含 commands.txt、manifest.txt、source、config、original、official、precheck.txt、host.txt、links、files.txt 和 artifacts，26 项中间产物核验通过。完整清单 50040 B，SHA-256 `338359fdc34c326032cf57eb5d2bd85ce0504b26502db277d3bea956601c9827`。build.log 106101 B，SHA-256 `c3f3a64f6de263701dc3bb928f2ef190907d0c426a0ccdb4259a7552892f3e4a`。
