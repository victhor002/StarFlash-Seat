# 实验 118 · 小熊派 SF-D5-BEARPI-FSR-01 独立构建

2026-12-31，UTC+8，WSL2，分支 `feat/seat-sle-dual-board`，HEAD `90a5ebb79362dc62f91b859bd7a896231620bb0c`。工作区新增独立应用两个文件和专项测试，暂存区空。目标 BearPi-Pico H3863 RevA01，WS63，sdkv102 1.10.102，ws63-liteos-app，Python 3.10.12，RISC-V GCC 7.3.0 ver105.010。CMake 3.22.1，Make 4.3。先通过 [117](../117_bearpi_fsr_host/EXPERIMENT.md)。

## 构建与复查

工作树根执行 `bash .local/d54/copy118.sh`，从 069 副本隔离 sdkv102 到 .local/d54/fsr118/sdkv102，排除 output、OHOS 库目录、Git 和 Python 缓存。执行 `python3 .local/d54/build118.py server 118_bearpi_fsr_build`，复用 [082 的 prepare.py](../../../src/platform/ws63v102/starflash_bearpi/prepare.py) 核对输入并选原生平台，移出整个临时启动探针。应用在 application/samples/custom，复制 [独立应用](../../../src/platform/ws63v102/starflash_bearpi_fsr/) 两文件及 src/common 的 sf_event.h、sf_fsr_load.h 和 sf_fsr_load.c，逐项与 117 快照核对。脚本中的 server 选择原生构建路径。精确复现 118 使用其私有 source 快照。129 增加共存选版后，当前源重建独立版须同时复制 bearpi_fsr.h 并取消 SF_FSR_SLE 环境变量，使用新隔离根。20:44:32–20:44:54 在该 SDK 根执行 `python3 build.py -c ws63-liteos-app -nhso`，退出 0。

同编号私有目录执行 python3 audit.py、python3 verify-package.py、python3 archive.py。三目标均核对命令、头文件、MAP 和链接库。应用 619 条编译命令、1351 个头、144 个库，含 36 个预编译库与源副本和原树同哈希。GNU99、-Os、-Wall、-Werror、rv32imfc/ilp32f、--short-enums、BOARD_ASIC。CONFIG_SAMPLE_ENABLE、GPIO V150、固定 DEBUG UART0 115200，关闭动态绑定、LFS、MEMORY_CUSTOMIZE_RSV、默认点灯和 BT 示例。保留平台 libbth_gle.a，摘要同 [092](../092_sle_server_ops/EXPERIMENT.md)。

- 唯一 app_run 槽 0x2304A4 指向 0x34DA58。两个应用编译单元，含 sample_task、monitor_task、sf_fsr_update、sf_fsr_check、TCXO、GPIO 和 pinctrl。应用入口反汇编中 GPIO10 的 set_dir 参数 0、set_pull 参数 3。无旧 Server、探针、点灯或 system_boot_status_init。细节见[引脚核对](../../D5_SLE_COMPATIBILITY.md#数字载荷与面包板)。
- ELF 重导 BIN、补齐、签名体长度与 SHA-256、包头 CRC16、16 项默认分区与 JSON 核对通过。签名工具的摘要和零填充字段未提供有效 ECDSA 验签证据。Kconfig、NV 辅助文件、libcoap 和签名工具提示与 092 同口径合计 44 行，另有 distutils 弃用提示。项目源无编译告警。069、082、092、109 产物和双归档构建前后重验通过。

## 产物

| fsr118 下文件 | B | SHA-256 |
| --- | ---: | --- |
| sdkv102/output/ws63/acore/ws63-liteos-app/ws63-liteos-app.elf | 17368448 | bbe0495db19af1327d3af7f817c89405457dc88862c1ab4713283e6375d47651 |
| sdkv102/output/ws63/acore/ws63-liteos-app/ws63-liteos-app.map | 7211805 | 406f085ecef5dc0748ace2747e81e9b1f15a05ab22b49c2c2704168a17f05eb6 |
| sdkv102/output/ws63/acore/ws63-liteos-app/ws63-liteos-app.bin | 1280192 | 615c503216058b4bac0dbb85a45cd9844e69326d975d5a73ed2b32e51fef50cb |
| sdkv102/output/ws63/acore/ws63-liteos-app/ws63-liteos-app-sign.bin | 1280960 | a677bd8843c16da9bf05d63d3a241f8b368c6fb79d1e2eb61adf89f3781ca29d |
| sdkv102/output/ws63/fwpkg/ws63-liteos-app/ws63-liteos-app_all.fwpkg | 1439720 | eab618c0dce6fee5212b4f329ab8efc6beada2ca5809a360aedaae86fdc0c4d5 |
| sdkv102/output/ws63/fwpkg/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg | 1312532 | 1a47b3a37e2581ab760e8d70e5bfcf581c2b5dbd19c0d78d6c10887e1694684a |
| sdkv102/output/ws63/acore/ws63-loaderboot/root_loaderboot_sign.bin | 31424 | 23d328f50dfb5573891f2737ba263b3d38f929121c3feed9cd84de043480d163 |
| sdkv102/output/ws63/acore/ws63-flashboot/flashboot.mem | 20109 | 1ae6c88836a3e7df7cd256c19abcfba4e99fb06ddfa87df6c05258ebde8435a7 |
| sdkv102/output/ws63/acore/ws63-liteos-app/application/samples/libsamples.a | 66590 | 91bb7a3556bb0c162bf8d898b717cefe05e0487d03a8c1fa003e725e0d0ffdc4 |

21:02:23 运行 bash check.sh，Windows PowerShell 5.1.26100.10248 确认 BurnTool 5.0.39 指纹、CH340 COM7 和 CH340K COM6。候选 BearPi_COM7_FSR_118/BearPi-H3863_118_SF-D5-BEARPI-FSR-01_load_only.fwpkg 的大小、哈希与 WSL 相同。CRC16 0xC873。Type 0 RAM Loader 地址 0、大小 0x7AC0、Burn Size 0x200000。Type 1 应用地址 0x230000、大小及 Burn Size 0x138BC0，容量 0x240000。normal 预计 4 KiB 对齐物理 [0x030000,0x169000)，映射 [0x230000,0x369000)。避开启动区、分区表、NV 备份及 NV [0x3FC000,0x400000)，无 eFuse 项。实物布局和扇区未回读。下载见 [119](../119_bearpi_fsr_flash/EXPERIMENT.md)。

.local/experiments/118_bearpi_fsr_build 与主树 .local/backups/20261231-seat-sle 同名目录各核对 64 项。清单 6173 B，SHA-256 ae8f957be097ee0b54d61a5b00b846b1305666c5790eaa3e64083cf86b1304ca。build.log 156089 B，SHA-256 78df226a1884cbae75ea63e9d91c663f67cf33121b5fbe8b87e7b31351ec193a。
