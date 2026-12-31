# 实验 080 · 小熊派首次用户下载

2026-12-31，UTC+8。`feat/seat-sle-dual-board`，HEAD `0e3f327370ec25c2c1d2cba710caded887a22d71`，079 文档修改中，暂存区空。BearPi-Pico H3863 RevA01 独立 USB，WS63 / evb，sdkv102 1.10.102，LiteOS，`ws63-liteos-app`，RISC-V GCC 7.3.0 ver105.010。Windows PowerShell 5.1.26100.10248、WSL2 Python 3.10.12。HH-D01 / COM6 维持 069 整插接线。

**结果**　用户确认烧录完成。18:22:12–18:22:40，Windows BurnTool 5.0.39 目录下的 optLog 记录一次 COM7 成功。18:27:18 只读采样可见 normal、一次 StartBurn、两项镜像、All images burn successfully、Disconnect、Execution Successful。主日志同秒 921600，配置 ChipTypeId 13。实际程序与 [079](../079_bearpi_preflight/EXPERIMENT.md) 参考工具同哈希，1854632 B，SHA-256 `a7c11913a9d14ac5ce113a173afa713d5164099eed1843d35e1d2b328510bd76`。窗口未独立读到 Auto burn 勾选值。应用在 [081](../081_bearpi_serial/EXPERIMENT.md) 循环异常复位，排除 078 回退。

- 目的为验证路线 A 两项包能否经 RevA01 下载链路写入。用户按 [079 操作清单](../079_bearpi_preflight/EXPERIMENT.md#用户单次操作) 自行操作。GUI 和 optLog 路径均指向本树 .local/experiments 下 `079_bearpi_preflight/BearPi_COM7_078/BearPi-H3863_078_SF-D5-BEARPI-01_load_only.fwpkg`，1310740 B，SHA-256 `f1062ce351bf5ce84be4eb31bf287cb8d9bd9e274ab76ee4a58f73108bced53c`，写后复算一致。
- Loader 0x7AC0，工具显示加载、跳转、Flash 初始化成功、三条 secure verify disable、No need to fix SR! 与 Ready for download。Loader 与同版 SDK 的 GD25Q32 检查分支吻合。窗口有 update_reset_count 0x1，属于引导阶段。
- 应用 0x1384C0，按包地址 0x230000 和默认 4 KiB 估算物理 [0x030000,0x169000)。包内无启动区、分区表、NV 或 eFuse 写入项。实际扇区、SR、NV、校准数据、ROM 版本和 JEDEC ID 未回读。

## 证据

在本次私有目录执行以下脱敏命令，`$base` 对应该目录的 UNC 路径。

~~~bash
powershell.exe -NoProfile -NonInteractive -Command '$base="<实验私有目录>"; [Console]::OutputEncoding=[Text.Encoding]::UTF8; & ([scriptblock]::Create([IO.File]::ReadAllText($base+"\window.txt")))' > gui.txt 2>&1
python3 verify.py > verification.txt
~~~

本树 `.local/experiments/080_bearpi_flash/` 和主树 `.local/backups/20261231-seat-sle/080_bearpi_flash/` 两份各校验 14 项通过，共用存储介质。绝对路径和命令见 manifest.txt、commands.txt。

| 文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| gui.txt | 1081 | `3273a6eb76084f731da608e10aef8bdcf45e688c068470de9786a438244db3e7` |
| optLog_20261231182135.txt | 524 | `8ab19508c5a3276ebe5f2e8b920a5e00e7395bc04c7f6a1fe91fd04d81390f14` |
| log.txt | 3708 | `091442375fdec25e6da3a1143f940923fec2f7934124f20da6fecb6efac99ef9` |
| verification.txt | 1637 | `b0954a0be4e333af3853ed81b5a05788378bec112018e9ee0d72fe7632a54562` |
| checksums.sha256 | 1116 | `44868bdb1b37d44561bda238a57e17f4e997c52595c1a20e095cca817302956e` |
