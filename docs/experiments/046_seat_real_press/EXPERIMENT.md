# 实验 046 · 单板 RTOS 手按六态闭环

2026-12-31（UTC+8），D-035。HH-D01，WS63，标称 Flash 4 MB。分支 `feat/fsr-load-sensing`，HEAD `da27e84f7b4ff3506eb9fe6a66cc50ac739a5c22`，采集前工作树和暂存区干净。WSL2、Python 3.10.12、Windows PowerShell 5.1.26100.10248。沿用 [043 构建](../043_seat_real_build/EXPERIMENT.md) 的 `SF-D3-REAL-01 FSR`，源码 `c2a5bfd`，nearlink_dk_3863、liteos_m、sdkv102 1.10.102、ws63-liteos-app，ohos-build 1.0.0、RISC-V GCC 7.3.0 ver105.010。产品包 `ws63-liteos-app_load_only.fwpkg`，1,386,196 B，SHA-256 `2ffbba1552cccbf1fc7dacfbcb20a4eeacfdc646dcef5bcc583a1cc5838e65b4`。

[044 下载](../044_seat_real_flash/EXPERIMENT.md)后复用同一固件。Windows 检查 BurnTool 已退出、CH340K COM6 正常，115200 8N1，无流控，DTR、RTS 关闭。执行 `powershell.exe -STA -NoProfile -NonInteractive -Command`，参数为 `& ([scriptblock]::Create([IO.File]::ReadAllText("<Windows 脚本路径>")))`，脚本为本实验私有目录 capture-command.txt，输出与错误重定向至 capture.log。窗口提示操作，程序只读串口。D3 根执行 `python3 -u .local/experiments/046_seat_real_press/verify.py > .local/experiments/046_seat_real_press/verification.txt 2>&1`。按调试 UART 启动行切分，排除首次复位前输出，核对时间、原始字节偏移、提示事件、任务配置、事件序列及固件哈希。

## 实板操作与结果

12:43:17.217–12:44:56.131。按 [040 接线](../040_fsr_gpio_press/EXPERIMENT.md)提示拔 USB，单片 FSR 两脚分别接 J6-9 GPIO10、J6-4 GND，3V3 和 VIN 留空。USB 供电，点击接好后开始，松手按一次 RST。窗口根据实板事件推进，USER 短按约半秒，以手按圆片模拟载荷。原始记录 37,879 B，422 个接收块、41 条提示事件。四组操作均跑完，串口已释放。

四任务配置与 [045](../045_seat_real_serial/EXPERIMENT.md) 一致。一次启动，103 条电平报告，110 条管理任务摘要，其中 9 次 USER 事件全部接受。下表按板端毫秒、全局事件序号列出业务切换和签到。启动先 OFFLINE。签到两次均保持原截止，第一次暂离在 13487 ms 确认 EMPTY 后再接受返回，第二次在 76089 ms 确认 EMPTY。

| ms | seq | 事件 | 状态 | 原因 | 剩余 ms |
| ---: | ---: | --- | --- | --- | ---: |
| 447 | 2 | SAMPLE | OFFLINE->FREE | DATA_READY | 0 |
| 4717 | 233 | RESERVE | FREE->RESERVED | BOOKED | 30000 |
| 6697 | 341 | CHECK_IN | RESERVED->RESERVED | CHECKED_IN | 28020 |
| 9307 | 464 | SAMPLE | RESERVED->OCCUPIED | SEATED | 0 |
| 12417 | 632 | LEAVE | OCCUPIED->TEMP_LEAVE | LEAVE_REQUESTED | 20000 |
| 15227 | 746 | SAMPLE | TEMP_LEAVE->OCCUPIED | RETURNED | 0 |
| 18347 | 908 | SAMPLE | OCCUPIED->ABNORMAL | UNEXPECTED_EMPTY | 0 |
| 20257 | 1010 | ACKNOWLEDGE | ABNORMAL->FREE | ABNORMAL_CLEARED | 0 |
| 23707 | 1178 | SAMPLE | FREE->ABNORMAL | UNAUTHORIZED_LOAD | 0 |
| 27498 | 1373 | ACKNOWLEDGE | ABNORMAL->FREE | ABNORMAL_CLEARED | 0 |
| 34378 | 1746 | RESERVE | FREE->RESERVED | BOOKED | 30000 |
| 64379 | 3356 | SAMPLE | RESERVED->FREE | RESERVATION_EXPIRED | 0 |
| 68359 | 3569 | RESERVE | FREE->RESERVED | BOOKED | 30000 |
| 71419 | 3734 | CHECK_IN | RESERVED->RESERVED | CHECKED_IN | 26940 |
| 73079 | 3804 | SAMPLE | RESERVED->OCCUPIED | SEATED | 0 |
| 75179 | 3918 | LEAVE | OCCUPIED->TEMP_LEAVE | LEAVE_REQUESTED | 20000 |
| 95180 | 4981 | SAMPLE | TEMP_LEAVE->FREE | LEAVE_EXPIRED | 0 |

- 空载预约期间 64379 − 34378 = 30001 ms，空载暂离期间 95180 − 75179 = 20001 ms，各比设定截止晚 1 ms。两次均在处理 SAMPLE 时结算，当前记录只覆盖各一次。
- 8 次 LOAD_PENDING 均将载荷置 UNKNOWN、连续数归零，重新确认后 n=2。从首次候选采样到业务确认，四次按住分别 420、640、420、420 ms，四次松开均 180 ms。返回时首次低电平为 14587 ms，15207 ms 报告连续低电平 400 ms，15227 ms 返回 OCCUPIED。中间额外 220 ms 未逐样记录。计时起点为板端观测，机械接触时刻和施力未知。
- Q-013 告警仍在。业务摘要拒绝计数为 0，采集摘要 losses、drops 为 0，未见读写失败、数据失效或意外复位。周期摘要有意省略重复事件。真实模式未注入停采，停采、同刻冲突和满队列的主机证据见 [042](../042_seat_real_host/EXPERIMENT.md)。ADC 电压、人体坐姿和长期稳定性未测。

## 私有归档

D3 工作树 `.local/experiments/046_seat_real_press/`，主工作树备份 `.local/backups/20261231-seat-real/046_seat_real_press/`。完整绝对路径、大小和哈希见 manifest.txt。两处 `sha256sum -c checksums.sha256` 各通过 9/9。

| 文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| 20261231-124317-194.csv | 21115 | ca5bb4cdd83195ba1870b20c2c36ac4f540f045c4991f8ac8f0643216b0be5ac |
| 20261231-124317-194.events.csv | 2554 | c30d49fcce711ff0d76a4bbd17df60c2e66e2ce636a25d5e42da6894c091067d |
| 20261231-124317-194.json | 327 | d50150bae78e167711c4441e072378290ebfa75c10329fc102d9929e362882c9 |
| 20261231-124317-194.raw | 37879 | b4a10b47a3d398a7ab1096a9b3daa9ccd449c6736bb99bf10ae5747cadc691f8 |
| capture-command.txt | 10621 | 2257a3f53519eb790f3d190ec28d6d72c0cbcf5dd5b4fd1a4346946ce9dfc483 |
| capture.log | 936 | 68bbf63b904f5a0ae808b3249b9d3068e7f7bccd187c9cbc2b5ed45323ea56c4 |
| verification.txt | 2456 | 1715a97a5480edb0edc73bee21086e61e5b96d3237e7897249b748168dcd1126 |
