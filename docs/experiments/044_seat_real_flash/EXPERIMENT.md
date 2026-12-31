# 实验 044 · D3.4 真实业务固件单次下载

2026-12-31（UTC+8），D-035。HH-D01，WS63，标称 Flash 4 MB。分支 `feat/fsr-load-sensing`，HEAD `da27e84f7b4ff3506eb9fe6a66cc50ac739a5c22`，采集前工作树和暂存区干净。WSL2、Python 3.10.12、Windows PowerShell 5.1.26100.10248。沿用 [043 构建](../043_seat_real_build/EXPERIMENT.md) 的 `SF-D3-REAL-01 FSR`，源码 `c2a5bfd`，nearlink_dk_3863、liteos_m、sdkv102 1.10.102、ws63-liteos-app，ohos-build 1.0.0、RISC-V GCC 7.3.0 ver105.010。产品包 `ws63-liteos-app_load_only.fwpkg`，1,386,196 B，SHA-256 `2ffbba1552cccbf1fc7dacfbcb20a4eeacfdc646dcef5bcc583a1cc5838e65b4`。

## 下载证据

- [043 清单](../043_seat_real_build/artifacts.sha256) 中产品目录 `out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/` 的两项包。按 [normal 范围依据](../002_baseline_flash/FLASH_PREPARATION.md#normal-擦除范围的判断依据)，Loader 0x7AC0 只加载，应用 0x14AB80 写入 0x230000，估计映射 `[0x230000, 0x37B000)`，物理 `[0x030000, 0x17B000)`。包中无根参数、SSB、flashboot、NV 或 eFuse 镜像。037 恢复包在 043 私有目录 previous-037/。
- BurnTool 5.0.39 的 optLog 记录 12:37:51–12:38:26，COM6，产品路径、root_loaderboot_sign.bin 和 ws63-liteos-app-sign.bin，烧写结果成功。相对 038 后主日志新增一条 12:37:51.528 的 921600 记录和 12:40:42.927 退出记录。
- 首次读取窗口时下载已结束。私有目录 before 表示退出工具前，after 表示退出后。12:39:41 见单个 CH340K COM6 状态 OK，单个 BurnTool 进程，EXE SHA-256 `a7c11913a9d14ac5ce113a173afa713d5164099eed1843d35e1d2b328510bd76`。配置芯片 ID 13、921600。12:39:47.991 窗口显示目标路径、COM6、normal、一次 StartBurn、两项长度、load loaderboot succeed、Flash Init Succ!、Ready for download、Execution Successful、All images burn successfully、Disconnect 和 update_reset_count 0x1。三条 secure verify disable! 已留证。
- D-035 单次授权已使用。窗口快照未独立确认 Auto burn 勾选值、接线或触发过程。未回读 Flash，实际擦除扇区和 Flash ID 未测。运行版本由 [045](../045_seat_real_serial/EXPERIMENT.md) 核实。

## 只读核验

通过 `powershell.exe -STA -NoProfile -NonInteractive -Command` 调用 `& ([scriptblock]::Create([IO.File]::ReadAllText("<Windows 脚本路径>")))`，加载 before/gui-query.txt，输出和错误写至 before/windows-gui.txt。D3 工作树根执行以下命令。

```bash
python3 -u .local/experiments/044_seat_real_flash/before/preflight.py > .local/experiments/044_seat_real_flash/before/preflight.txt 2>&1
python3 -u .local/experiments/044_seat_real_flash/postflight.py > .local/experiments/044_seat_real_flash/postflight.txt 2>&1
```

核对 043 原件及备份各 92/92、当前输入输出 80/80、HEAD 与应用源码 9/9，SDK 副本、043 归档、037 恢复产物各 9/9。Windows 与 WSL 三份包的哈希一致。两次解析包头、CRC16、两项载荷和分区结果均与 043 一致。

## 私有归档

D3 工作树 `.local/experiments/044_seat_real_flash/`，主工作树备份 `.local/backups/20261231-seat-real/044_seat_real_flash/`。完整绝对路径、大小和哈希见 manifest.txt。两处 `sha256sum -c checksums.sha256` 各通过 17/17。

| 文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| after/config_chip_type_ws63.ini | 32 | 609adc21fb2445fae003e9c46e1f6940a7dd809f0c70f2f6d3b00c02ef0dc238 |
| after/config_setting.ini | 95 | 765bf3f8d56fa40ee7db047d6a8ae268bd414194430a8ebbee6327cda3f293be |
| after/log.txt | 3012 | 84ba2dc23fd92a3621a43599d0cb4c6ecd8656865c95a675164df3f4ccdf7613 |
| after/optLog_20261231123633.txt | 557 | 7e793754720463ce47393018ef3be99a3e3b03af0a0ade68be5a37bec59802dd |
| after/package-check.txt | 1932 | 41fc0e312a3a128acc2630022d4e3047531126dc8513128f040f892868c46323 |
| before/windows-gui.txt | 2028 | 118add904034f7ad0781a9d0608bb271b56834252db35cccfcc227ac3f985055 |
