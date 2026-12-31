# 实验 085 · 小熊派 082 用户下载成功

2026-12-31，UTC+8。`feat/seat-sle-dual-board`，HEAD `0e3f327370ec25c2c1d2cba710caded887a22d71`，079–082 文档及小熊派应用修改中，暂存区空。BearPi-Pico H3863 RevA01 独立 USB，WS63 / evb，sdkv102 1.10.102，LiteOS，`ws63-liteos-app`，RISC-V GCC 7.3.0 ver105.010。Windows PowerShell 5.1.26100.10248、WSL2 Python 3.10.12。HH-D01 / COM6 维持 069 整插接线。

**结果**　18:44:51–18:45:19，验证 082 能否替换循环复位的 078。用户确认完成。工具在 [083](../083_bearpi_flash_error17/EXPERIMENT.md) 和 [084](../084_bearpi_flash_error4/EXPERIMENT.md) 后记录成功。启动另见 [086](../086_bearpi_fix_serial/EXPERIMENT.md)。

对象为 [082 修正版](../082_bearpi_boot_fix/EXPERIMENT.md) `.local/experiments/082_bearpi_boot_fix/BearPi_COM7_082/BearPi-H3863_082_SF-D5-BEARPI-02_load_only.fwpkg`，1310164 B，SHA-256 `fdd9770f4506c25aea4192185ecce08cb56dfb5bda5bb818a426db3dd86e3c47`。BurnTool 5.0.39 同一会话的 optLog 在 080 之后追加三条记录，按出现顺序独立编号。每条均为 COM7、root_loaderboot_sign.bin 和 ws63-liteos-app-sign.bin。用户操作，Codex 只读核对。按两项包和默认分区估算，RAM Loader 0x7AC0，应用 0x230000、长度 0x138280，normal 4 KiB 物理范围 [0x030000,0x169000)。包内无启动区、分区表、NV 或 eFuse 写入项。实际扇区和 NV 状态未读回。

- 主日志 18:44:50.992 记录 921600，配置 ChipTypeId 13。工具 SHA-256 与 [080](../080_bearpi_flash/EXPERIMENT.md) 一致。18:46:02 只读窗口采样可见 COM7、normal、082 路径和两项长度。当前窗口一次 StartBurn、Loader 加载及 Flash 初始化成功、No need to fix SR!、Ready for download、All images burn successfully、Disconnect、Execution Successful。仍有三条 secure verify disable。Auto burn 勾选状态未独立取证。
- 以 optLog 记录数为准。主日志另有 18:44:32.107 的速率行，未见独立结果。失败时界面和每次实际触发方式未知。复算所选文件哈希与 082 一致。

## 私有证据

在本次私有目录执行以下脱敏命令，`$base` 对应该目录的 UNC 路径。

~~~bash
powershell.exe -NoProfile -NonInteractive -Command '$base="<实验私有目录>"; [Console]::OutputEncoding=[Text.Encoding]::UTF8; & ([scriptblock]::Create([IO.File]::ReadAllText($base+"\window.txt")))' > gui.txt 2>&1
python3 verify.py > verification.txt
~~~

本树 `.local/experiments/085_bearpi_fix_flash/` 和主树 `.local/backups/20261231-seat-sle/085_bearpi_fix_flash/` 两份各校验 14 项通过，共用存储介质。绝对路径和命令见 manifest.txt、commands.txt。

| 文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| optLog_20261231182135.txt | 1833 | `54713292a4612251a9a31cd5ef4c8b3e7b646c0cb5678f30d36eddf894f6224e` |
| log.txt | 4174 | `747f27496280ceb60e5d51c31766cc89764886ae438a921ffd3e30810e766f85` |
| gui.txt | 1081 | `e515b587815d557062f718f8603160c9e804114e86b790d4f42a09e0c75f5d25` |
| verification.txt | 1800 | `56a4549e1ff4d6e3c208a26b1d3c42e7fbe4016eb69e6f40405394686aea3d6d` |
| checksums.sha256 | 1116 | `0c0913ac33911131591ab963f6638c7f1ee908f5af721dcc04786b78b4ded187` |
