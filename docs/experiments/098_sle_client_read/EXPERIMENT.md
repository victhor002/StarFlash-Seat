# 实验 098 · HH-D01 Client 02 兼容单一在途读响应

2026-12-31，UTC+8，WSL2。`feat/seat-sle-dual-board`，HEAD `badaaec00250a67e9f9e6cb92eded3d357bb3eb4`。新增 D5.3 应用与测试，暂存区空。含 087–097 记录修改。HH-D01，HiHope nearlink_dk_3863 / liteos_m，WS63 sdkv102 1.10.102，ws63-liteos-app，Python 3.10.12、CMake 3.22.1、Make 4.3、RISC-V GCC 7.3.0 ver105.010。SF-D5-HH-CLIENT-02。

[097](../097_sle_client_first/EXPERIMENT.md) 的属性发现、写确认和 Server 请求一致为句柄 2，读响应 7 次报告 0。仅在本连接有且仅有一个正在等待读回的请求时接受该回调的零句柄，仍须全帧、序号和长度匹配。写确认和通知保留句柄判断。增加 sle_get_pair_state 只读观察当次连接状态。

工作树根运行 `bash .local/d53/copy098.sh`、`bash .local/d53/run098.sh`。先按 [087](../087_sle_host/EXPERIMENT.md) 两角色两配置、五套回归和 GN 检查，增加错误连接、非零错句柄、零句柄通知拒绝及隐含读句柄通过。再执行 `python3 .local/d53/build098.py client 098_sle_client_read`。按 [089](../089_sle_client/EXPERIMENT.md) 的选版和环境，在全新 .local/d53/hh098 执行 hb set -p nearlink_dk_3863 与 hb build，19:48:18–19:48:51，549/549，退出 0。

同编号私有目录执行 python3 audit.py、python3 verify-package.py、python3 archive.py。唯一槽 0x2304A4 指向 0x36F804，目标对象依赖复核、33 个 OHOS 库比对、SLE 符号与 MAP、SDK 和产品包一致性、签名体和头摘要通过。编译选项、UART0 115200、平台任务沿用 089，产品与 SDK 同口径提示分别为 239、44 行。未独立验签。069 和 082 双归档与现用产物前后复查通过。

候选 .local/experiments/098_sle_client_read/HH-D01_COM6_Client_098/HH-D01_098_SF-D5-HH-CLIENT-02_load_only.fwpkg。19:49:12 Windows PowerShell 5.1.26100.10248 Get-FileHash 与下表相符，CH340K COM6 正常。BurnTool 5.0.39、WS63、COM6、921600、normal、关闭 Auto burn。CRC16 0x722B。RAM Loader type 0 地址 0、长 0x7AC0、Burn Size 0x200000，应用 type 1 地址 0x230000、长和 Burn Size 0x14AE40。默认应用容量 0x240000，4 KiB 对齐估算物理 [0x030000,0x17B000)，映射 [0x230000,0x37B000)。无启动区、分区表和 NV 独立写项。未回读，回退为 069。用户下载与实测另记。

| hh098 下文件，sdkv102 以 SoC 路径为基准 | B | SHA-256 |
| --- | ---: | --- |
| sdkv102/output/ws63/acore/ws63-liteos-app/ws63-liteos-app.elf | 17810384 | 29c18dc4d469475a30bff0fd3a7e8ec096c22f55c0ce2744250ed1fbf474266c |
| sdkv102/output/ws63/acore/ws63-liteos-app/ws63-liteos-app.map | 8017446 | da1066ebef578eaf7871bb03c46c7527c34438ba31dd6ff13af05103ac58a80a |
| sdkv102/output/ws63/acore/ws63-liteos-app/ws63-liteos-app.bin | 1354560 | 3b3670a5b59b4e49069473a288a83350763c3963df0f5dd16b162584db88f2e9 |
| sdkv102/output/ws63/acore/ws63-liteos-app/ws63-liteos-app-sign.bin | 1355328 | 7fcb21351ac451fb00e484dc5e2c9328715e122be6da3e5983a57c78f803bb2c |
| sdkv102/output/ws63/fwpkg/ws63-liteos-app/ws63-liteos-app_all.fwpkg | 1514088 | fcadd05531d18be1d3dc408603ef2627011baf8e3c4e88af525b55689802954e |
| sdkv102/output/ws63/fwpkg/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg | 1386900 | 47f07169e23b5ac773ffe389f17c6e78e2ee20319cce15bde377ec85d3181e0b |
| sdkv102/output/ws63/acore/ws63-loaderboot/root_loaderboot_sign.bin | 31424 | 23d328f50dfb5573891f2737ba263b3d38f929121c3feed9cd84de043480d163 |
| sdkv102/output/ws63/acore/ws63-flashboot/flashboot.mem | 20109 | 1ae6c88836a3e7df7cd256c19abcfba4e99fb06ddfa87df6c05258ebde8435a7 |
| out/nearlink_dk_3863/nearlink_dk_3863/libs/libstarflash_sle.a | 59926 | 595a02fd13179dc6ab19159acdd6270bc65f4f10e02118a55b5b315c4eda7659 |
| out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_all.fwpkg | 1514088 | fcadd05531d18be1d3dc408603ef2627011baf8e3c4e88af525b55689802954e |
| out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg | 1386900 | 47f07169e23b5ac773ffe389f17c6e78e2ee20319cce15bde377ec85d3181e0b |
