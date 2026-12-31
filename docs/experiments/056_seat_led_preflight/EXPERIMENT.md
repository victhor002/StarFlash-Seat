# 实验 056 · D4.2 下载前核对

2026-12-31（UTC+8），WSL2、Windows PowerShell 5.1.26100.10248、Python 3.10.12，HH-D01，WS63，标称 4 MB Flash，CH340K COM6。feat/seat-led-feedback，HEAD 3b7b7ff2579e552076aa61d627c88b7bdab42201，D4.2 源码、测试与记录整理中，暂存区空。nearlink_dk_3863，liteos_m，sdkv102 1.10.102，ws63-liteos-app，ohos-build 1.0.0、RISC-V GCC 7.3.0 ver105.010。

本轮目标为 [055](../055_seat_led_build/EXPERIMENT.md) real_led，SF-D4-LED-01 FSR，副本 out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg，1393236 B，SHA-256 688344a26e3bc6b841b258aa24ded37bf76f473510e4a55d029078a8ad5c2b96。

核对候选、回退和工具版本。工作树根执行 python3 -u .local/experiments/preflight-055/preflight.py。初次核对时仅有应用与测试变更。核对后将脚本、输出与工具原始文件归档本编号，保留下载前的 optLog 作为比较基线。055 原件及备份各 121 项、当前产品和存档各 9 项、previous-049 的 9 项、当前输入输出 96 项、054 源码快照 13 项通过。再次解析包内容与 055 相同。049 回退两项包 1391572 B，SHA-256 53591033ac77438f88ccbe7560f5a503fbd76634bef8d801baee64684e512ca9。

BurnTool 5.0.39 EXE 1854632 B，SHA-256 a7c11913a9d14ac5ce113a173afa713d5164099eed1843d35e1d2b328510bd76，默认 WS63（13）、921600。Windows 用 Get-FileHash、Get-Item 和 Get-CimInstance 核对产品包与 COM6 OK，windows-result.txt 是终端摘要。按 [D-039](../../DECISIONS_AND_OPEN_QUESTIONS.md) 提示 normal 单次、关闭 Auto burn，仅加载 Loader 并写应用。Flash ID 与实际分区未读回，本项只读。

## 证据

工作树 .local/experiments/056_seat_led_preflight/ 与主工作树 .local/backups/20261231-seat-led/056_seat_led_preflight/ 各校验 13 项。完整清单、绝对路径和命令见 manifest.txt、commands.txt。

| 私有目录相对路径 | 字节 | SHA-256 |
| --- | ---: | --- |
| preflight.txt | 3801 | 28cfc9908fe58dc3d1d86e7078319a7915a57b26865f5df3380b0a0e48a46e78 |
| package-check.txt | 1932 | f5c1eee7c8a4a7724a9fa188039f51c87ac39384d7ca5a1529fbbf30dca0d1ad |
| log.txt | 3205 | a2db54677cc9360a60a543d6c08a5d73402c4dc3e4dae2644cd553332cc89f9f |
