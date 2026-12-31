# 实验 045 · 真实业务固件空引脚启动

2026-12-31（UTC+8），D-035。HH-D01，WS63，标称 Flash 4 MB。分支 `feat/fsr-load-sensing`，HEAD `da27e84f7b4ff3506eb9fe6a66cc50ac739a5c22`，采集前工作树和暂存区干净。WSL2、Python 3.10.12、Windows PowerShell 5.1.26100.10248。沿用 [043 构建](../043_seat_real_build/EXPERIMENT.md) 的 `SF-D3-REAL-01 FSR`，源码 `c2a5bfd`，nearlink_dk_3863、liteos_m、sdkv102 1.10.102、ws63-liteos-app，ohos-build 1.0.0、RISC-V GCC 7.3.0 ver105.010。产品包 `ws63-liteos-app_load_only.fwpkg`，1,386,196 B，SHA-256 `2ffbba1552cccbf1fc7dacfbcb20a4eeacfdc646dcef5bcc583a1cc5838e65b4`。

[044 下载](../044_seat_real_flash/EXPERIMENT.md)后复用同一固件。Windows 检查 BurnTool 已退出、CH340K COM6 正常，115200 8N1，无流控，DTR、RTS 关闭。执行 `powershell.exe -STA -NoProfile -NonInteractive -Command`，参数为 `& ([scriptblock]::Create([IO.File]::ReadAllText("<Windows 脚本路径>")))`，脚本为本实验私有目录 capture-command.txt，输出与错误重定向至 capture.log。窗口提示操作，程序只读串口。D3 根执行 `python3 -u .local/experiments/045_seat_real_serial/verify.py > .local/experiments/045_seat_real_serial/verification.txt 2>&1`。按调试 UART 启动行切分，排除首次复位前输出，核对时间、原始字节偏移、提示事件、任务配置、事件序列及固件哈希。

## 两次 RST

12:40:51.374–12:41:21.814。提示仅接 USB，FSR 拆下。两轮分别在窗口提示后短按一次 RST，各观察约 12 s。14,474 B 原始数据，148 个接收块，7 条事件标记。两次启动均见四任务成功，栈各 4096 B，SeatManager、SeatUser、SeatFSR、SeatClock 优先级为 24、23、25、26。队列 16×72 B，轮询休眠请求 10 ms，时钟周期 250 ms。GPIO10 普通上拉、低有效，按放门限 400/160 ms，最大间隔 80 ms，持续不稳和过期各 1000 ms，连续确认 2 次。

| 轮次 | 收到调试 UART 启动行 | OFFLINE 时刻 | 首次 READY | 首次 FREE | 末次 FREE 报告 |
| --- | --- | ---: | ---: | ---: | ---: |
| 1 | 12:40:52.841 | 189 ms | 426 ms | 447 ms | 11447 ms |
| 2 | 12:41:09.799 | 188 ms | 426 ms | 447 ms | 11447 ms |

时间列除主机接收时间外均为板端毫秒。每轮 12 条采集摘要、12 条业务摘要。采集首末 measured 为 426 和 11427 ms，id 为 1 和 551，持续稳定时每条新鲜样本均投递，估算平均采样间隔 20.002 ms。采集摘要均为高电平，未见失效、丢队列、拒绝或意外复位。高电平也可能源于开路。按放效果见 [046](../046_seat_real_press/EXPERIMENT.md)。

Q-013 既有告警仍在，每轮均见早期 Flash Init Fail、随后初始化成功、IRQ 53、46 注册失败、LittleFS 挂载失败与两次优先级参数无效提示。四个业务任务均随后产生日志或初始化成功记录。未测长时间稳定性和实际栈峰值。

## 私有归档

D3 工作树 `.local/experiments/045_seat_real_serial/`，主工作树备份 `.local/backups/20261231-seat-real/045_seat_real_serial/`。完整绝对路径、大小和哈希见 manifest.txt。两处 `sha256sum -c checksums.sha256` 各通过 9/9。

| 文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| 20261231-124051-341.csv | 7313 | 4a6a395d1ff6b7c020f3b3083f1b6e082f65845f67ae6d1980cd3cc8738dfa3c |
| 20261231-124051-341.events.csv | 414 | ca3de9f71d9468ed53bee38bdc6f4253a9b902c013603caa1ef360275f6bbec7 |
| 20261231-124051-341.json | 327 | 553914a1a7e5d517b4a368ad8a902e40dd6be159336f58cc32efc947f9216b72 |
| 20261231-124051-341.raw | 14474 | eb4732404abb0499e6f1e15d3fe3dc31e878d3e586538e64e9990748545d92cb |
| capture-command.txt | 7463 | eb96b418ad2d5442f466fb6b5bed3c4bff011e97ead40e4632e13fa008653136 |
| capture.log | 147 | 1e5cf586ec8d4aa73ec4067b678929188a2bfc2c14509ce699b3b15468185637 |
| verification.txt | 1604 | e4e883bf406033cf8e1623aab3ac4dff819f20192eba87c1e39b4046827066f9 |
