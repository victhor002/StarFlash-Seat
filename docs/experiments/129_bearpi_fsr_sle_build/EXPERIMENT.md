# 实验 129 · 小熊派 GP10 与原固定帧 Server 共存构建

2026-12-31，UTC+8，WSL2，feat/seat-sle-dual-board，HEAD 90a5ebb79362dc62f91b859bd7a896231620bb0c，Server 入口、主机测试与文档修改，D5.4 应用、专项测试和记录未跟踪，暂存区空。BearPi-Pico H3863 RevA01，sdkv102 1.10.102，ws63-liteos-app，RISC-V GCC 7.3.0 ver105.010，Python 3.10.12。 通过 [128](../128_bearpi_fsr_sle_host/EXPERIMENT.md) 后执行 bash .local/d54/copy129.sh 及 python3 .local/d54/build129.py server 129_bearpi_fsr_sle_build。按 [118](../118_bearpi_fsr_build/EXPERIMENT.md) 同源新隔离至 .local/d54/fsr129/sdkv102，移走 082 探针。application/samples/custom 选 starflash_bearpi_fsr 下的 CMakeLists.txt、bearpi_fsr.c/h，src/common 的 sf_event.h、sf_fsr_load.c/h，starflash_sle 的 server.c、link.c/h、frame.c/h。逐一比对 128 快照，link 使用 109 版。CMake 3.22.1。22:04:02.781–22:04:25.776 在 SDK 根运行 SF_FSR_SLE=1 python3 build.py -c ws63-liteos-app -nhso，退出 0。构建前后 recheck128.py 均通过。

## 核验与产物

私有同号目录执行 python3 audit.py、python3 verify-package.py、python3 archive.py，核对三目标、ROM 符号与库路径，重导 BIN 核对补齐、签名体和包头 CRC16，16 项默认分区与 JSON 相符。622 条应用编译命令、1361 个头、144 个库，36 个预编译库与原树和源副本同 SHA-256。GNU99、-Os、-Wall、-Werror、rv32imfc/ilp32f、--short-enums、BOARD_ASIC。CONFIG_SAMPLE_ENABLE、GPIO V150、固定 UART0 115200。动态绑定、LFS、默认样例及天线切换宏未选。保留 libbth_gle.a。

- 五个应用单元，仅 server.c、bearpi_fsr.c 定义 SF_FSR_SLE。入口槽 0x2304A4 唯一指向 bearpi_server_entry 0x34EC2A。含 bearpi_fsr_start、sample_task、monitor_task、sf_fsr_update/check、GPIO、TCXO、sf_start、worker、role_event、enable_sle、广播、SSAP 注册及通知。标识 SF-D5-BEARPI-FSR-SLE-01，原广播名 SF-SEAT-D5-01。排除故障注入字符串、旧应用标识、点灯及 system_boot_status_init。
- 保留 SDK 的 Kconfig、distutils、NV 辅助文件、libcoap、签名工具及可选镜像缺失提示。未见项目源码警告。摘要及零填充字段无法证实 ECDSA 验签。build.log 156350 B，SHA-256 a642a6c37eca562e884b2fab4add9061c0162e5bc299de45abc46734efb6196d。

| 隔离根相对路径 | B | SHA-256 |
| --- | ---: | --- |
| sdkv102/output/ws63/acore/ws63-liteos-app/ws63-liteos-app.elf | 17409528 | 34d22a9c664acf82516bcdf34c7486e5fcdfa78e1e3a23de3016fc1c21a8144b |
| sdkv102/output/ws63/acore/ws63-liteos-app/ws63-liteos-app.map | 7226165 | beb1a2384cc121f82383d8f093553fcfde188492d7ee84edb8bf71b1e65b86f4 |
| sdkv102/output/ws63/acore/ws63-liteos-app/ws63-liteos-app.bin | 1285504 | 1571123cf861bc74ddd64486db0f302dee0bc361ab21e582c286db2ce9772225 |
| sdkv102/output/ws63/acore/ws63-liteos-app/ws63-liteos-app-sign.bin | 1286272 | 9fbfb2e8fa3307ae5563ff220c7ca2bfa05810850a0462d1575d1d93c873f49c |
| sdkv102/output/ws63/fwpkg/ws63-liteos-app/ws63-liteos-app_all.fwpkg | 1445032 | 937214516cb88ff81adcb249e8d3ae832778ff975f68b054494901914172237c |
| sdkv102/output/ws63/fwpkg/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg | 1317844 | 1f73f97b50f7af50d0b5c940b868c521cb80995b7bfaea03e80ead910e38b4c7 |
| sdkv102/output/ws63/acore/ws63-loaderboot/root_loaderboot_sign.bin | 31424 | 23d328f50dfb5573891f2737ba263b3d38f929121c3feed9cd84de043480d163 |
| sdkv102/output/ws63/acore/ws63-flashboot/flashboot.mem | 20109 | 1ae6c88836a3e7df7cd256c19abcfba4e99fb06ddfa87df6c05258ebde8435a7 |
| sdkv102/output/ws63/acore/ws63-liteos-app/application/samples/libsamples.a | 217698 | 0c4536b35df6eb1a41c944c51c94698fc0f71197b5bc358ad03ec14eb7da9f3f |

## 下载候选

22:09:13 bash check.sh，Windows PowerShell 5.1.26100.10248 核对 BurnTool 5.0.39、CH340 COM7、CH340K COM6 和 BearPi_COM7_FSR_SLE_129/BearPi-H3863_129_SF-D5-BEARPI-FSR-SLE-01_load_only.fwpkg，与 WSL 两项包同大小和 SHA-256。CRC16 0xB761。仅小熊派 RevA01，标称 4 MB，断电隔离 FSR 后使用 WS63、COM7、921600、normal、关闭 Auto burn。RAM Loader type 0 地址 0、长 0x7AC0、Burn Size 0x200000。应用 type 1 地址 0x230000、长度及 Burn Size 0x13A080，分区容量 0x240000。预计物理 [0x030000,0x16B000)，映射 [0x230000,0x36B000)，避开启动区、分区表、NV 备份和 NV，无 eFuse 项。布局与擦除扇区未回读。回退 082，固定帧 092，独立 118。

.local/experiments/129_bearpi_fsr_sle_build、主树 .local/backups/20261231-seat-sle 同名目录各核对 70 项。清单 6668 B，SHA-256 52c04199c2a19665461630e747ca17f2e046bb33aeb536e2af856d377e0047cb。
