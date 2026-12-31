# 实验 109 · HH-D01 Client 04 重连修正

2026-12-31，UTC+8，WSL2。`feat/seat-sle-dual-board`，HEAD `badaaec00250a67e9f9e6cb92eded3d357bb3eb4`。新增 D5.3 应用与测试，暂存区空。含 087–108 记录修改。HH-D01，HiHope nearlink_dk_3863 / liteos_m，WS63 sdkv102 1.10.102，ws63-liteos-app，Python 3.10.12、CMake 3.22.1、Make 4.3、RISC-V GCC 7.3.0 ver105.010。SF-D5-HH-CLIENT-04。

[108](../108_sle_client_callbacks/EXPERIMENT.md) 生成内存报告失败，保留现场后在新副本重建，diff -qr 复核两次选入的应用源码相同。沿用 104 限次停启。针对 [107](../107_sle_server_rst_retest/EXPERIMENT.md) 缺失的 SSAP 回调，重新启用成功后调用 libbth_gle.a 已导出但未在公开头声明的 ssapc_register_interbal_cbks。按当前版本无参调用，忽略返回寄存器。bash abi.sh 复核应用与 SDK 初始化均调用同一函数 0x342F84。换库须重新验证，效果以实测为准。

工作树根运行 `bash .local/d53/copy109.sh`、`bash .local/d53/run109.sh`。先按 [087](../087_sle_host/EXPERIMENT.md) 两角色两配置、五套回归和 GN 检查，增加重复拒绝只补注册一次、再次配对并进入服务发现。再执行 `python3 .local/d53/build109.py client 109_sle_client_rebuild`。按 [089](../089_sle_client/EXPERIMENT.md) 的选版和环境，在全新 .local/d53/hh109 执行 hb set -p nearlink_dk_3863 与 hb build，20:11:11–20:11:46，549/549，退出 0。

同编号私有目录执行 python3 audit.py、python3 verify-package.py、python3 archive.py。唯一槽 0x2304A4 指向 0x36F8B4，目标对象依赖复核、177 个链接库含 32 个 OHOS 库，33 个产品库复制件比对、SLE 符号与 MAP、SDK 和产品包一致性、签名体和头摘要通过。编译选项、UART0 115200、平台任务沿用 089，产品与 SDK 同口径提示分别为 239、44 行。头部签名字段为摘要和零填充，未验证有效签名。069 和 082 双归档与现用产物前后复查通过。

候选 .local/experiments/109_sle_client_rebuild/HH-D01_COM6_Client_109/HH-D01_109_SF-D5-HH-CLIENT-04_load_only.fwpkg。20:12:05 Windows PowerShell 5.1.26100.10248 Get-FileHash 与下表相符，CH340K COM6 正常。BurnTool 5.0.39、WS63、COM6、921600、normal、关闭 Auto burn。CRC16 0x6DE4。RAM Loader type 0 地址 0、长 0x7AC0、Burn Size 0x200000，应用 type 1 地址 0x230000、长和 Burn Size 0x14B040。默认应用容量 0x240000，4 KiB 对齐估算物理 [0x030000,0x17C000)，映射 [0x230000,0x37C000)。无启动区、分区表和 NV 独立写项。未回读，回退为 069。用户下载与实测另记。

| hh109 下文件，sdkv102 以 SoC 路径为基准 | B | SHA-256 |
| --- | ---: | --- |
| sdkv102/output/ws63/acore/ws63-liteos-app/ws63-liteos-app.elf | 17810500 | f5c21c2f009eea738355085480870517f87e7236cc8b1677f88f69b1f8075397 |
| sdkv102/output/ws63/acore/ws63-liteos-app/ws63-liteos-app.map | 8018017 | 3f173f5a6faad626622727f7ad4ae3463d343c42b4f92b2f6fb101a9ded95464 |
| sdkv102/output/ws63/acore/ws63-liteos-app/ws63-liteos-app.bin | 1355072 | a15a51831cdadd00e3210b37ae561f83196fe02c979831fa19d4da9b59fb213b |
| sdkv102/output/ws63/acore/ws63-liteos-app/ws63-liteos-app-sign.bin | 1355840 | bc9db0232e1f9850289366c499cffcb8c57602f35448393b4c08c631b5cbf51f |
| sdkv102/output/ws63/fwpkg/ws63-liteos-app/ws63-liteos-app_all.fwpkg | 1514600 | 3d8ecf8d5d20ad664a46dadeb4a6d8406456d84837c780a65221648be236ea24 |
| sdkv102/output/ws63/fwpkg/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg | 1387412 | 7ca07bc7e1f1741c324747b34bee9b52aefd14445a4e9519d34a118a209ca388 |
| sdkv102/output/ws63/acore/ws63-loaderboot/root_loaderboot_sign.bin | 31424 | 23d328f50dfb5573891f2737ba263b3d38f929121c3feed9cd84de043480d163 |
| sdkv102/output/ws63/acore/ws63-flashboot/flashboot.mem | 20109 | 1ae6c88836a3e7df7cd256c19abcfba4e99fb06ddfa87df6c05258ebde8435a7 |
| out/nearlink_dk_3863/nearlink_dk_3863/libs/libstarflash_sle.a | 62530 | 21764e349b3c9cb390cc285ed931d1609ad8fb2572b906e5d939d896c23001d7 |
| out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_all.fwpkg | 1514600 | 3d8ecf8d5d20ad664a46dadeb4a6d8406456d84837c780a65221648be236ea24 |
| out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg | 1387412 | 7ca07bc7e1f1741c324747b34bee9b52aefd14445a4e9519d34a118a209ca388 |
