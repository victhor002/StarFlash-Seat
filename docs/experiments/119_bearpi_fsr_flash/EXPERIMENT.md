# 实验 119 · 小熊派用户下载 118

2026-12-31，UTC+8，WSL2，feat/seat-sle-dual-board，HEAD 90a5ebb79362dc62f91b859bd7a896231620bb0c，独立应用、测试与实验记录未跟踪，暂存区空。BearPi-Pico H3863 RevA01，CH340 COM7，排针空置。HH-D01 COM6 保持 109，两板仅独立 USB。固件 [118 SF-D5-BEARPI-FSR-01](../118_bearpi_fsr_build/EXPERIMENT.md)，sdkv102 1.10.102，ws63-liteos-app，RISC-V GCC 7.3.0 ver105.010。BearPi_COM7_FSR_118/BearPi-H3863_118_SF-D5-BEARPI-FSR-01_load_only.fwpkg，1312532 B，SHA-256 1a47b3a37e2581ab760e8d70e5bfcf581c2b5dbd19c0d78d6c10887e1694684a。

验证 118 替换 092 的应用写入。用户操作 BurnTool 5.0.39，WS63 / ChipTypeId 13、COM7、921600、normal，要求关闭 Auto burn。工具记录 21:05:46–21:06:20 成功，窗口中本包、StartBurn、Ready for download、All images burn successfully、Execution Successful 和 Disconnect 各一次，主日志速率相符。Type 0 root_loaderboot_sign.bin 为 RAM Loader，长度 0x7AC0，Type 1 ws63-liteos-app-sign.bin 地址 0x230000，长度 0x138BC0。按 118 预估擦除物理 [0x030000,0x169000)。未独立读取 Auto burn 勾选值、Flash 分区和实际扇区。保留 082 同板回退及 092 双板基线。启动另验。

工作树根执行同编号私有 command.txt，Windows PowerShell 5.1.26100.10248 -NoProfile -NonInteractive 只读采样工具窗口。同编号目录 bash verify.sh 和 python3 verify.py COM7 加候选绝对路径和上述摘要，核对工具指纹、optLog、配置和界面。Python 3.10.12。私有 .local/experiments/119_bearpi_fsr_flash 与主树 .local/backups/20261231-seat-sle 同名目录各校验 14 项，清单 1115 B，SHA-256 6b9d66dbe851dd5c48a9d2aadffb3961815ff2cd3aa00dbf92b42fb383d2a0ae。

| 私有文件 | B | SHA-256 |
| --- | ---: | --- |
| 操作日志 | 3175 | 8195c6cf62b14ef7bff4634ee0ab5d9ee9ea2161f670ecd46d4596329db66f29 |
| 主日志 | 5069 | a525ab3364f58459f63b62e0044f24782d1c1e6c78deec3191fc5c789c6f2a8d |
| gui.txt | 1091 | b573b1b6de2368d772e11048f0bbe34c6debaaaa8f1aa4e11a109fac490374e3 |
