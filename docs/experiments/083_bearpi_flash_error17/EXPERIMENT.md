# 实验 083 · 小熊派 082 下载记录，错误码 17

2026-12-31，UTC+8。`feat/seat-sle-dual-board`，HEAD `0e3f327370ec25c2c1d2cba710caded887a22d71`，079–082 文档及小熊派应用修改中，暂存区空。BearPi-Pico H3863 RevA01 独立 USB，WS63 / evb，sdkv102 1.10.102，LiteOS，`ws63-liteos-app`，RISC-V GCC 7.3.0 ver105.010。Windows PowerShell 5.1.26100.10248、WSL2 Python 3.10.12。HH-D01 / COM6 维持 069 整插接线。

**下载失败，错误码 17。** 目的为验证 082 能否替换循环复位的 078。optLog 写作 18:22:12–18:43:24，起点与 [080](../080_bearpi_flash/EXPERIMENT.md) 相同，无法据此计算本条操作时长。主日志在 18:43:24.790 记录 QSerialPort::setDataTerminalReady 的 device not open 警告，未见独立速率行。同会话最终成功见 [085](../085_bearpi_fix_flash/EXPERIMENT.md)。未独立记录本条失败界面。错误码含义、实际触发方式和是否部分写入未确定。

对象为 [082 修正版](../082_bearpi_boot_fix/EXPERIMENT.md) `.local/experiments/082_bearpi_boot_fix/BearPi_COM7_082/BearPi-H3863_082_SF-D5-BEARPI-02_load_only.fwpkg`，1310164 B，SHA-256 `fdd9770f4506c25aea4192185ecce08cb56dfb5bda5bb818a426db3dd86e3c47`。BurnTool 5.0.39 同一会话的 optLog 在 080 之后追加三条记录，按出现顺序独立编号。每条均为 COM7、root_loaderboot_sign.bin 和 ws63-liteos-app-sign.bin。用户操作，Codex 只读核对。按两项包和默认分区估算，RAM Loader 0x7AC0，应用 0x230000、长度 0x138280，normal 4 KiB 物理范围 [0x030000,0x169000)。包内无启动区、分区表、NV 或 eFuse 写入项。实际扇区和 NV 状态未读回。

## 私有证据

采用 [085 的窗口读取及校验命令](../085_bearpi_fix_flash/EXPERIMENT.md#私有证据) 一次采样，在 085 私有目录运行 `python3 verify.py > verification.txt`，按第 1 条 082 记录核对本项。将同一会话证据复制到本编号。最终界面的 normal 与配置快照仅作参考，本次失败时的擦除模式及 Auto burn 值未独立核实。

本树 `.local/experiments/083_bearpi_flash_error17/` 和主树 `.local/backups/20261231-seat-sle/083_bearpi_flash_error17/` 两份各校验 13 项通过，共用存储介质。绝对路径和命令见 manifest.txt、commands.txt。

| 文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| optLog_20261231182135.txt | 1833 | `54713292a4612251a9a31cd5ef4c8b3e7b646c0cb5678f30d36eddf894f6224e` |
| log.txt | 4174 | `747f27496280ceb60e5d51c31766cc89764886ae438a921ffd3e30810e766f85` |
| gui.txt | 1081 | `e515b587815d557062f718f8603160c9e804114e86b790d4f42a09e0c75f5d25` |
| verification.txt | 1800 | `56a4549e1ff4d6e3c208a26b1d3c42e7fbe4016eb69e6f40405394686aea3d6d` |
| checksums.sha256 | 1039 | `e97001824afba11e666cea8920d099fa44df073b55756fa8e8969028af4fede1` |
