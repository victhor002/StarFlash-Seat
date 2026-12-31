# 实验 051 · D4.1 启动标识与 OLED 初始化失败记录

2026-12-31（UTC+8），HH-D01、WS63、标称 Flash 4 MB，USB-SERIAL CH340K（COM6），WSL2、Windows PowerShell 5.1.26100.10248。feat/seat-oled-display，HEAD 0ff66aa40a1b7ce33ff26369dc3ca66288fbc051。固件 [049](../049_seat_oled_build/EXPERIMENT.md) 由 57c0473 构建，nearlink_dk_3863、liteos_m、sdkv102 1.10.102、ws63-liteos-app，ohos-build 1.0.0、RISC-V GCC 7.3.0 ver105.010。real_oled 版 SF-D4-OLED-01 FSR，产品 out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg，1391572 B，SHA-256 53591033ac77438f88ccbe7560f5a503fbd76634bef8d801baee64684e512ca9。

## 目的和方法

[050](../050_seat_oled_flash/EXPERIMENT.md) 下载后读取实际运行标识、任务状态和显示结果。采集时工作树有 AGENTS.md、构建计划、决策与路线图的授权更新，实验记录整理中，应用源码与 HEAD 一致，暂存区空。COM6，115200、8N1、无流控、DTR 和 RTS 关闭。GPIO10 采用数字 FSR 配置，USER 为 GPIO13，未独立核实现时接线。

Windows 端执行 powershell.exe -NoProfile -NonInteractive -Command，通过 ReadAllText 和 ScriptBlock 加载 050 私有目录 check-once.txt 和 version.txt。首次静听 4 秒为 0 B。第二次 13:39:57.403 打开串口，提示按 RST，13:40:29.727 接收首块，13:40:35.242 结束并释放端口。只读一次启动，接收约 5.5 s，原始串口共 4593 B。脚本及原始数据另存本实验目录。在 D4 根执行以下复核。

~~~bash
python3 -u .local/experiments/051_seat_oled_serial/verify.py
~~~

## 结果

- version.raw 第 1 行 boot.，第 17 行 Flashboot 1.10.102。Q-013 仍见早期 Flash Init Fail 0x80001341、随后初始化成功、IRQ 53 和 46 注册失败、LittleFS 错误和两次优先级参数无效提示。
- 第 40–45 行出现 SF-D4-OLED-01 FSR。SeatManager、SeatUser、SeatFSR、SeatClock 和 SeatDisplay 均创建成功，各申请栈 4096 B，优先级 24、23、25、26、27。队列 16 × 72 B。第 54 行 198 ms 启动 OFFLINE，第 69 行 456 ms 稳定空载进入 FREE。
- 第 70–71 行出现 OLED write failed ctrl=0x0 rc=0x80001314 和 OLED unavailable, serial only。sdkv102/include/errcode.h 第 204 行定义为 ERRCODE_I2C_ACK_ERR，V150 的 hal_i2c_v150_comm.c 第 153 行返回该错误。命令写入阶段未获应答，成功帧数为 0。日志无法定位具体字节或接线原因。
- 截至 4456 ms 的 5 条采集摘要均为高电平、EMPTY、losses=0、drops=0，5 条在线管理摘要均为 rejected=0。显示退出后，业务继续输出。仅验证本次启动和短时降级，实屏显示、USER 与载荷联动、长时稳定性待验。按[四线表](../../HARDWARE_BUDGET.md#oled-独立显示)断电复核 3V3、GND、TXD1→SDA、RXD1→SCL 后重新上电，观察同版固件的 OLED frame 日志与实屏。

## 本地证据

D4 工作树 .local/experiments/051_seat_oled_serial/ 与主工作树 .local/backups/20261231-seat-oled/051_seat_oled_serial/ 各通过 sha256sum -c checksums.sha256 校验 9/9。绝对路径及完整清单见 manifest.txt，执行命令见 commands.txt。

| 相对路径 | 字节 | SHA-256 |
| --- | ---: | --- |
| board.raw | 0 | e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855 |
| version.raw | 4593 | 99fcd6a5fd2034288945447009bb80607f3bd060be628a8f1fd38ca012ad6db3 |
| version-check.txt | 183 | 1ec2db5b07b2fd4925b7889b57f0671fc0fd9d9e12fd2d2d3eed3da1a2d0b377 |
| verify.txt | 300 | 4f6d760426b1f7fb09db119119e94f575e566f1e3ad6a107096bdb367d9e6fcb |
| checksums.sha256 | 709 | 6db104c264aa52fd0a0fb4123b24870c8bc083f4fee6165ed3bbf1f3b4146118 |
