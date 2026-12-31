# 实验 104 · HH-D01 Client 03 重连修正

2026-12-31，UTC+8，WSL2。`feat/seat-sle-dual-board`，HEAD `badaaec00250a67e9f9e6cb92eded3d357bb3eb4`。新增 D5.3 应用与测试，暂存区空。含 087–103 记录修改。HH-D01，HiHope nearlink_dk_3863 / liteos_m，WS63 sdkv102 1.10.102，ws63-liteos-app，Python 3.10.12、CMake 3.22.1、Make 4.3、RISC-V GCC 7.3.0 ver105.010。SF-D5-HH-CLIENT-03。

[102](../102_sle_server_rst/EXPERIMENT.md) 连续配对拒绝，[103](../103_sle_client_rst/EXPERIMENT.md) 单独复位 Client 可恢复。收到明确配对拒绝，等本端断连回调并作废发现和在途数据，在任务中注销 Client，调用 disable_sle，收到完成回调后 enable_sle，重注册 Client 并重扫。每段故障至多一次，完整匹配后重置预算。保留序号和主动断开标志，无清配对调用。

工作树根运行 `bash .local/d53/copy104.sh`、`bash .local/d53/run104.sh`。先按 [087](../087_sle_host/EXPERIMENT.md) 两角色两配置、五套回归和 GN 检查，增加拒绝后断连顺序、重复拒绝及保留序号检查。再执行 `python3 .local/d53/build104.py client 104_sle_client_recover`。按 [089](../089_sle_client/EXPERIMENT.md) 的选版和环境，在全新 .local/d53/hh104 执行 hb set -p nearlink_dk_3863 与 hb build，19:59:29–20:00:15，549/549，退出 0。

同编号私有目录执行 python3 audit.py、python3 verify-package.py、python3 archive.py。唯一槽 0x2304A4 指向 0x36F8B4，目标对象依赖复核、177 个链接库含 32 个 OHOS 库，33 个产品库复制件比对、SLE 符号与 MAP、SDK 和产品包一致性、签名体和头摘要通过。编译选项、UART0 115200、平台任务沿用 089，产品与 SDK 同口径提示分别为 239、44 行。头部签名字段为摘要和零填充，未验证有效签名。069 和 082 双归档与现用产物前后复查通过。

候选 .local/experiments/104_sle_client_recover/HH-D01_COM6_Client_104/HH-D01_104_SF-D5-HH-CLIENT-03_load_only.fwpkg。20:00:40 Windows PowerShell 5.1.26100.10248 Get-FileHash 与下表相符，CH340K COM6 正常。BurnTool 5.0.39、WS63、COM6、921600、normal、关闭 Auto burn。CRC16 0xFF0D。RAM Loader type 0 地址 0、长 0x7AC0、Burn Size 0x200000，应用 type 1 地址 0x230000、长和 Burn Size 0x14B000。默认应用容量 0x240000，4 KiB 对齐估算物理 [0x030000,0x17B000)，映射 [0x230000,0x37B000)。无启动区、分区表和 NV 独立写项。未回读，回退为 069。用户下载与实测另记。

| hh104 下文件，sdkv102 以 SoC 路径为基准 | B | SHA-256 |
| --- | ---: | --- |
| sdkv102/output/ws63/acore/ws63-liteos-app/ws63-liteos-app.elf | 17810500 | 5846c76e82151073f904860de1739fc353e88e2d45b6bd621e8652b90fa2c981 |
| sdkv102/output/ws63/acore/ws63-liteos-app/ws63-liteos-app.map | 8017968 | e63858d0cc9df43a09a1b3f27f10cfe68ca10cdb7f2e3ae162eb106f3187a057 |
| sdkv102/output/ws63/acore/ws63-liteos-app/ws63-liteos-app.bin | 1355008 | 13b068dae2b77d74af89ea06c8a9584d91189735471e4384c1ada8dc09aa8914 |
| sdkv102/output/ws63/acore/ws63-liteos-app/ws63-liteos-app-sign.bin | 1355776 | 65a826b707463c5b6c670050c78ef417af13f8e9e9f2013f2f248d1c5d532ad9 |
| sdkv102/output/ws63/fwpkg/ws63-liteos-app/ws63-liteos-app_all.fwpkg | 1514536 | 59fdfe1a969fe3cc7abc910750c21cbfa74ebfc62fc9fa41c01f7e3710916acd |
| sdkv102/output/ws63/fwpkg/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg | 1387348 | cb1431b806433bfd2feec2cf490f35cec98e41ab7e56c518a585b7e17af24ead |
| sdkv102/output/ws63/acore/ws63-loaderboot/root_loaderboot_sign.bin | 31424 | 23d328f50dfb5573891f2737ba263b3d38f929121c3feed9cd84de043480d163 |
| sdkv102/output/ws63/acore/ws63-flashboot/flashboot.mem | 20109 | 1ae6c88836a3e7df7cd256c19abcfba4e99fb06ddfa87df6c05258ebde8435a7 |
| out/nearlink_dk_3863/nearlink_dk_3863/libs/libstarflash_sle.a | 62202 | b78d42614fa350bd616cbcaeda2817b8991fab3f5ae76708716272ae7727cd37 |
| out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_all.fwpkg | 1514536 | 59fdfe1a969fe3cc7abc910750c21cbfa74ebfc62fc9fa41c01f7e3710916acd |
| out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg | 1387348 | cb1431b806433bfd2feec2cf490f35cec98e41ab7e56c518a585b7e17af24ead |
