# 实验 088 · BearPi-Pico H3863 RevA01 Server 独立构建

2026-12-31，UTC+8，WSL2。`feat/seat-sle-dual-board`，HEAD `badaaec00250a67e9f9e6cb92eded3d357bb3eb4`。新增 D5.3 应用与测试，暂存区空。本次验证 `SF-D5-BEARPI-SERVER-01` 的选版、入口、链接、镜像和同板回退。小熊派标称 4 MB，实物 JEDEC、实际分区及 NV 未回读。构建时未写板，串口与通信另验。

## 构建

[087 主机模拟](../087_sle_host/EXPERIMENT.md)通过。根目录执行 `python3 .local/d53/build.py server 088_sle_server`，19:21:43–19:22:08，退出 0。工作区 .local/d53 内先执行 `bash copy.sh`，从 069 开发副本按[基线计划](../../BASELINE_BUILD_PLAN.md)隔离 out、SDK output 和 OHOS 中间库，另复制独立原生 SDK。复现须用新目录。Python 3.10.12、CMake 3.22.1、Make 4.3、RISC-V GCC 7.3.0 ver105.010。WS63 / evb、LiteOS、sdkv102 1.10.102、ws63-liteos-app。

以 `.local/d53/server/sdkv102` 为 SDK 根。复用 082 的 `starflash_bearpi/prepare.py` 校验指纹、移除 OHOS 选库、关闭 LFS 和动态串口。把临时启动探针移出 SDK，向 `application/samples/custom` 仅同步 server.c、link.c、frame.c、两个项目头和 CMakeLists.txt。未引入探针链接片段或 `system_boot_status_init`。 [应用源码](../../../src/platform/ws63v102/starflash_sle/)。在原生 SDK根执行如下命令。

~~~bash
compiler="$PWD/tools/bin/compiler/riscv/cc_riscv32_musl_105/cc_riscv32_musl/bin"
export PATH="$compiler:$HOME/.local/bin:/usr/local/bin:/usr/bin:/bin"
export PYTHONDONTWRITEBYTECODE=1
python3 build.py -c ws63-liteos-app -nhso
~~~

## 静态核验

- 同编号 .local/experiments 下执行 `python3 audit.py > audit.txt`、`python3 verify-package.py > package-check.txt`、`python3 archive.py > archive.txt`。审计脚本初次把板标识变量复用于库类别，修正后两端重跑通过。保留原始 build.log、配置、源码、链接清单、MAP、反汇编所需 ELF 与产物副本。
- Flashboot、Loader 和应用成功。应用 620 条编译命令，617 份依赖，1358 个头文件，144 库，无 OHOS 产品库。应用 `-std=gnu99 --short-enums`。 `-Os -Wall -Wextra -Werror -march=rv32imfc -mabi=ilp32f`。DEBUG UART0 115200，动态绑定关。未开启官方 BT 样例和点灯。AT、BT、Wi-Fi、雷达基础任务保留。
- MAP 加 ELF 和签名体交叉确认唯一 app_run 槽 0x2304A4 指向 0x34E22C 的 `bearpi_server_entry`。SLE、SSAP 角色符号见[兼容性记录](../../D5_SLE_COMPATIBILITY.md#d53-双端构建核验)。无旧座位入口。objcopy 重建 unpatch 一致，签名体跨 0x300 头等于应用 BIN，头摘要字段为 SHA-256 加零填充，未独立验签。
- SDK 同 082 检索到 26 行 warning: 和 18 行 new failed1.，包括 Kconfig、libcoap、NV 辅助文件缺失及签名工具输出。保留 distutils 弃用提示。项目源未见编译告警。前后复跑 086 的 recheck.py，069 双份各 109 项、现用 96 项和 9 项产物，082 双份各 1324 项、SDK 与双归档各 39 项通过。

## 固件与下载边界

私有候选 `.local/experiments/088_sle_server/BearPi_COM7_Server_088/BearPi-H3863_088_SF-D5-BEARPI-SERVER-01_load_only.fwpkg`。WSL 和 Windows PowerShell 5.1.26100.10248 的 Get-FileHash 结果一致。WSL 沙箱首次互操作报 socket failed 1，切换已授权的 Windows 只读调用复核成功。工具与 085 同哈希。19:24:56 CH340 COM7 枚举 OK，拆装后重查。

BurnTool 5.0.39、WS63、COM7、921600、normal、Auto burn 关闭。仅用户操作。两项包 CRC16 0x1C68 和载荷通过。root_loaderboot_sign.bin 在包内 0x74，type 0，地址 0，长度 0x7AC0，Burn Size 0x200000，加载 RAM。ws63-liteos-app-sign.bin 在 0x7B44，type 1，地址 0x230000，长度与 Burn Size 均为 0x139600。16 个默认分区条目与 JSON 一致，应用物理 [0x030000,0x270000)。预计 4 KiB 对齐物理 [0x030000,0x16A000)，映射 [0x230000,0x36A000)。无独立启动区、分区表、NV 或 eFuse 写入项，实际扇区未测。失败即停，同板回退用 [082](../082_bearpi_boot_fix/EXPERIMENT.md)，未演练恢复写入。

清单以server 目录为基准，sdkv102 表示上述 SDK 根。全包只作核对。

| 文件 | B | SHA-256 |
| --- | ---: | --- |
| sdkv102/output/ws63/acore/ws63-liteos-app/ws63-liteos-app.elf | 17389916 | 725eb5cc3c0c1f221a0fbfda2b123b04f55bf67375c8a20f5aeeaf303942af5b |
| sdkv102/output/ws63/acore/ws63-liteos-app/ws63-liteos-app.map | 7220685 | d074eb2d3dc05bcc53e6b5838f1b9a384ca3f05ddfa655788d018a7df7874f73 |
| sdkv102/output/ws63/acore/ws63-liteos-app/ws63-liteos-app.bin | 1282816 | 53dea9c684552cd6aab5a11c9dec0ccc21ae255cdd561586dde1cff5363a7f2b |
| sdkv102/output/ws63/acore/ws63-liteos-app/ws63-liteos-app-sign.bin | 1283584 | 4f58e19b626a459b0997ee5259f8e0ee56f9dd4be2b9073af72b44cbc28ae3ae |
| sdkv102/output/ws63/fwpkg/ws63-liteos-app/ws63-liteos-app_all.fwpkg | 1442344 | 922a986aa418f68119c9ba5b1975cc6116f55d38b013c41f534885a40ecc6728 |
| sdkv102/output/ws63/fwpkg/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg | 1315156 | 40b757a50115372b66537d30871a8b4c6cb92a79c089103e4bac06d0059ee46f |
| sdkv102/output/ws63/acore/ws63-loaderboot/root_loaderboot_sign.bin | 31424 | 23d328f50dfb5573891f2737ba263b3d38f929121c3feed9cd84de043480d163 |
| sdkv102/output/ws63/acore/ws63-flashboot/flashboot.mem | 20109 | 1ae6c88836a3e7df7cd256c19abcfba4e99fb06ddfa87df6c05258ebde8435a7 |
| sdkv102/output/ws63/acore/ws63-liteos-app/application/samples/libsamples.a | 150320 | cdfcd4aa15cd0343dad28164c7291289bf1d7d128a090ffa4881900f55b416a6 |
