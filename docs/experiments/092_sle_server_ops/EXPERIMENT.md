# 实验 092 · 小熊派 Server 修正属性操作位

2026-12-31，UTC+8，WSL2。`feat/seat-sle-dual-board`，HEAD `badaaec00250a67e9f9e6cb92eded3d357bb3eb4`。新增 D5.3 应用与测试，暂存区空。含 087–091 记录修改。BearPi-Pico H3863 RevA01 / WS63，sdkv102 1.10.102，ws63-liteos-app，Python 3.10.12，CMake 3.22.1、Make 4.3、RISC-V GCC 7.3.0 ver105.010。目标 SF-D5-BEARPI-SERVER-02。

根据 [091](../091_sle_server_boot/EXPERIMENT.md)，移除属性的 0x100 位，使用 0x0D，保留独立 CCCD 读写权限。主机桩新增操作位精确匹配及上限断言。工作树根执行 `bash .local/d53/copy092.sh` 从 069 SDK 重新隔离副本，`bash .local/d53/run092.sh` 先跑 test092.sh 复核 [087](../087_sle_host/EXPERIMENT.md) 两角色各两配置、五套单板回归和 GN，再执行 `python3 .local/d53/build092.py server 092_sle_server_ops`。主机均通过。新根为 .local/d53/server092/sdkv102，沿用 [088](../088_sle_server/EXPERIMENT.md) 同步方式和环境，19:34:45–19:35:10 执行 `python3 build.py -c ws63-liteos-app -nhso`，退出 0。

在同编号私有目录执行 python3 audit.py、python3 verify-package.py、python3 archive.py，分别保留 audit.txt、package-check.txt、archive.txt。620 条应用编译命令、1358 头、144 库，入口槽 0x2304A4 唯一指向 0x34E22C。UART0 115200，关闭动态绑定、LFS 和样例，项目三单元，未链接 078 故障调用。命令参数、SLE 符号、ROM 链接、BIN 和包头核对同 088。SDK 警告及签名工具提示共 44 行，未独立验签。069 和 082 两份归档及现用产物前后重验通过。

候选 .local/experiments/092_sle_server_ops/BearPi_COM7_Server_092/BearPi-H3863_092_SF-D5-BEARPI-SERVER-02_load_only.fwpkg。19:35:40 Windows PowerShell 5.1.26100.10248 Get-FileHash 与下表相符，CH340 COM7 正常。与 088 等长、摘要不同。仅用户通过 BurnTool 5.0.39、WS63、COM7、921600、normal、关闭 Auto burn 写入。CRC16 0x1C68。RAM Loader type 0 地址 0、长 0x7AC0、Burn Size 0x200000，应用 type 1 地址 0x230000、长和 Burn Size 0x139600。默认容量 0x240000，预计 4 KiB 对齐物理 [0x030000,0x16A000)，映射 [0x230000,0x36A000)。无启动区、分区表或 NV 独立写项。实物布局与扇区未回读，回退为 082。下载与启动另验。

| server092 下文件 | B | SHA-256 |
| --- | ---: | --- |
| sdkv102/output/ws63/acore/ws63-liteos-app/ws63-liteos-app.elf | 17413316 | 43693013b0dea1f69a07f107159d39fabe993542e2351a6b10c64d890fa0962a |
| sdkv102/output/ws63/acore/ws63-liteos-app/ws63-liteos-app.map | 7222497 | 217dc562a7e72a8a7e45a6c45675b214f0004480ed7dcc5c407776d8ea03f8dc |
| sdkv102/output/ws63/acore/ws63-liteos-app/ws63-liteos-app.bin | 1282816 | 40806719cf1c616e83a650a91c1cd8ba85adb668d6eaa6706aaafdd7128a7634 |
| sdkv102/output/ws63/acore/ws63-liteos-app/ws63-liteos-app-sign.bin | 1283584 | 7d06842889336c307b010e304dde22561feeda40cc52e2949aaefe2b5be93167 |
| sdkv102/output/ws63/fwpkg/ws63-liteos-app/ws63-liteos-app_all.fwpkg | 1442344 | c36e7270760abae87f7b2dddd70abc254256ea5eafd179b47092f4c2ba37d905 |
| sdkv102/output/ws63/fwpkg/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg | 1315156 | 64fb11ab419e08d68b040f8fa93a825461683294e5a555b6f7d5a3867e3587b9 |
| sdkv102/output/ws63/acore/ws63-loaderboot/root_loaderboot_sign.bin | 31424 | 23d328f50dfb5573891f2737ba263b3d38f929121c3feed9cd84de043480d163 |
| sdkv102/output/ws63/acore/ws63-flashboot/flashboot.mem | 20109 | 1ae6c88836a3e7df7cd256c19abcfba4e99fb06ddfa87df6c05258ebde8435a7 |
| sdkv102/output/ws63/acore/ws63-liteos-app/application/samples/libsamples.a | 150400 | edd0ac7326a74752e5fb6812156d76365bb4c4fcacd2ac9942b09d6941f01ae5 |
