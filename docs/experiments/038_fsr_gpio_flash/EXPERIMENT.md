# 实验 038 · HH-D01 单次手动下载 SF-D3-GPIO-01

2026-12-30（UTC+8），HH-D01（WS63，标称 Flash 4 MB）。D3 工作树 `feat/fsr-load-sensing`，HEAD `a47dc781d709e77fd6d04ed703dbcdc5166d4c02`，与本地远端跟踪分支一致，操作前工作树和暂存区干净。WSL2、ohos-build 1.0.0、RISC-V GCC 7.3.0 ver105.010、nearlink_dk_3863、liteos_m、sdkv102 1.10.102、ws63-liteos-app。按 [D-030](../../DECISIONS_AND_OPEN_QUESTIONS.md) 将 [037](../037_fsr_gpio_build/EXPERIMENT.md) 独立数字采集程序下载到此前运行 [D2](../035_seat_serial/EXPERIMENT.md) 的单板。用户此前确认仅接 USB，操作期间要求传感器断开。

## 包与恢复核查

- SDK 副本产品包 `out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg`，1,379,220 B，头 CRC16 0x66CC，SHA-256 `1278b657784e58b78271c20114083e421cc247b14bf1061ddef235ceb68a8830`。037 原件与备份各 75/75，当前输入输出 63/63，HEAD 与归档源码 2/2，副本、037 归档和 D2 恢复归档产物各 9/9。Windows 端三个包的长度及哈希与 WSL 一致。下载前后重新解析的包结构和载荷核对结果均与 037 一致。
- Type 0 加载 root_loaderboot_sign.bin，地址 0，长度 0x7AC0，Burn Size 字段 0x200000。Type 1 写入 ws63-liteos-app-sign.bin，地址 0x230000，长度 0x149040。按 [normal 估算](../002_baseline_flash/FLASH_PREPARATION.md#normal-擦除范围的判断依据) 为映射 `[0x230000, 0x37A000)`、物理 `[0x030000, 0x17A000)`。两项包无根参数、分区表、SSB、flashboot、NV 或 eFuse 镜像。禁止全片擦除、额外 NV 写入及 eFuse 操作。
- 恢复候选为 037 私有目录 `previous-033/` 下同路径 [D2 两项包](../033_seat_build/artifacts.sha256)，1,384,788 B，SHA-256 `cc84050cfca6d9371b9f946dfacf0e58d6e8160cd2aaae9b2e50462195e6d1a6`。本次估算范围较 D2 短一扇区，可能残留旧版尾部。未回读 Flash、分区和 NV，未独立验签。

## 操作与证据

1. 在 D3 根使用 Windows PowerShell 5.1.26100.10248，命令 `powershell.exe -STA -NoProfile -NonInteractive -Command`，参数为 `& ([scriptblock]::Create([IO.File]::ReadAllText("<Windows 脚本路径>")))`。依次加载本地 `before/gui-query.txt` 和 `monitor/gui-query.txt`，分别重定向至同目录 `windows-gui.txt`。两次查询之间执行 `python3 .local/experiments/038_fsr_gpio_flash/before/preflight.py`，工具退出后执行 `python3 .local/experiments/038_fsr_gpio_flash/postflight.py`，输出分别保存至脚本同目录的同名 txt。两脚本均调用 037 的 `verify-package.py`。
2. 22:29:48 和 22:30:30 均见唯一 CH340K COM6 状态 OK，BurnTool 5.0.39 单进程，EXE 1,854,632 B，SHA-256 `a7c11913a9d14ac5ce113a173afa713d5164099eed1843d35e1d2b328510bd76`。配置芯片 ID 13，921600。22:31:08 窗口已显示正确产品路径、COM6、normal。Auto burn 关、Auto disconnect 开由操作者核对，窗口未独立读出勾选值。配置 isErase=1 枚举含义待核。
3. 用户手动操作 GUI，监测脚本只读。22:31:13 首见 Connecting，22:31:24 已见 StartBurn，22:31:26 已见 Ready for download。17 个变化帧会重复显示历史。22:31:53.120 末帧（第 243 行起）仅见一次 StartBurn，Loader 0x7AC0、load loaderboot succeed、三条 secure verify disable!、Flash Init Succ!、应用 0x149040、Execution Successful、**All images burn successfully**、Disconnect、update_reset_count 0x1。时间为窗口读取时刻。
4. 主日志新增 22:31:15.926 一条 921600 记录和 22:32:18.138 退出记录。optLog 仅记软件启停。成功依据为窗口末帧及[039 启动验证](../039_fsr_gpio_serial/EXPERIMENT.md)。未观察到失败、超时或第二次下载。D-030 单次下载已使用，重试或恢复另行授权。

## 私有归档

原件在 D3 工作树 `.local/experiments/038_fsr_gpio_flash/`，备份在主工作树 `.local/backups/20261230-fsr-gpio/038_fsr_gpio_flash/`。各 18/18 校验通过，含脚本、路径、配置、原始工具日志及窗口采集。

| 文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| after/config_chip_type_ws63.ini | 32 | 609adc21fb2445fae003e9c46e1f6940a7dd809f0c70f2f6d3b00c02ef0dc238 |
| after/config_setting.ini | 95 | 765bf3f8d56fa40ee7db047d6a8ae268bd414194430a8ebbee6327cda3f293be |
| after/log.txt | 2819 | b02c493720b55a3af52e596060bc09650a7515aceaf40f74737b3c7b87867d3b |
| after/optLog_20261230222850.txt | 178 | 1d2010049c2ddb41a0d485d60df35731cdb9c450ff34761dae135b3d80849dd5 |
| after/package-check.txt | 1932 | 20ede069a3b32216ef39a6a134912c917200303cfafb676aeda402e8504af8d5 |
| monitor/windows-gui.txt | 6772 | 9b35951e481bbdf86018fd5f7872034b339997c009ff8f79937ac1e9c10644fd |
