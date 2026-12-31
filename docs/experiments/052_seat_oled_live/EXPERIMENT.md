# 实验 052 · D4.1 OLED 与真实按键、数字载荷四轮联调

2026-12-31（UTC+8），HH-D01、WS63、标称 Flash 4 MB，USB-SERIAL CH340K（COM6），WSL2、Windows PowerShell 5.1.26100.10248。feat/seat-oled-display，HEAD 0ff66aa40a1b7ce33ff26369dc3ca66288fbc051。固件 [049](../049_seat_oled_build/EXPERIMENT.md) 由 57c0473 构建，nearlink_dk_3863、liteos_m、sdkv102 1.10.102、ws63-liteos-app，ohos-build 1.0.0、RISC-V GCC 7.3.0 ver105.010。real_oled 版 SF-D4-OLED-01 FSR，产品 out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg，1391572 B，SHA-256 53591033ac77438f88ccbe7560f5a503fbd76634bef8d801baee64684e512ca9。

## 目的和条件

复测 [051](../051_seat_oled_serial/EXPERIMENT.md) 出现的 OLED 应答错误，按 [046](../046_seat_real_press/EXPERIMENT.md) 的业务路径对照实际屏幕、显示写入日志和管理摘要。沿用 [050](../050_seat_oled_flash/EXPERIMENT.md) 已下载的固件。本次仅复位、只读采集和手按测试。采集前复核产品包与 12 件源码，src 与 57c0473 一致。工作树中 AGENTS.md、构建计划、决策表、实验索引和路线图有未暂存修改，050、051 记录未跟踪，暂存区空。

- 窗口提示按[四线表](../../HARDWARE_BUDGET.md#oled-独立显示)断电接 3V3、GND、TXD1（GPIO15）→ SDA、RXD1（GPIO16）→ SCL，用户点击接线就绪。I2C1 主机 100 kHz，地址 0x3C。USER 用 GPIO13，FSR 裸片接 GPIO10 和 GND，普通上拉、低有效，手按模拟载荷。未独立电测接线或采集 ADC。
- PowerShell 检查 BurnTool 退出及 CH340K 状态，COM6 只读，115200、8N1、无流控，DTR/RTS 关。13:50:27.652 至 13:52:16.346，计时器记录 108695 ms。提示短按一次 RST，等待首个 FREE 写屏记录后开始。末轮释放后继续接收约 2.2 s，关闭串口，再收集实屏观察结果。
- 在 D4 根执行以下命令，Windows 脚本绝对路径以占位符表示。复核使用 Python 3.10.12。首版分析脚本取到了预约到期之后的新预约，导致该轮倒计时列表为空。改为取到期前最近一次预约，增加两轮逐秒断言后，以同一份原始记录复核通过。两版脚本和输出均保留。

~~~bash
powershell.exe -STA -NoProfile -NonInteractive -Command '& ([scriptblock]::Create([IO.File]::ReadAllText("<052 私有目录的 Windows 路径>\capture-command.txt")))' > .local/experiments/052_seat_oled_live/capture.log 2>&1
python3 -u .local/experiments/052_seat_oled_live/verify.py > .local/experiments/052_seat_oled_live/verification.txt 2>&1
~~~

## 实板记录

原始数据 586 块、42 个采集事件，字节连续，事件偏移与块边界吻合。第 1–4 行属于复位前的旧会话，其中两条摘要带 rejected=4，单独保留。第 5 行 boot.，第 21 行 flashboot 1.10.102，第 27 行进入本次唯一的 APP 启动。SeatManager、SeatUser、SeatFSR、SeatClock、SeatDisplay 均报告创建成功，栈各 4096 B，优先级依次为 24、23、25、26、27，队列 16 × 72 B。

第 58 行 198 ms 进入 OFFLINE，第 73 行 456 ms 稳定空载转 FREE，第 74 行首个成功帧为 470 ms、seq=2、FREE / EMPTY、DATA_READY。以下时间取管理任务的板端毫秒值。

| 轮次与操作 | 业务结果 | 对应 OLED 帧号 |
| --- | --- | --- |
| 1 · USER 预约、签到，按住 FSR，申请暂离，松开后再按住，直接松开并确认异常 | 5406 ms 预约，7486 ms 签到，9226 ms 在座。13567 ms 暂离，18577 ms 返回。22417 ms 出现 UNEXPECTED_EMPTY，26447 ms 确认回 FREE | 2、5、8、9、16、18、19 |
| 2 · 空闲时直接按住，松手后按 USER | 30817 ms 出现 UNAUTHORIZED_LOAD，松手后保持异常，36007 ms 确认回 FREE | 21、23、24 |
| 3 · 只预约，等待释放 | 39088 至 69099 ms，共 30011 ms，RESERVATION_EXPIRED | 25–54 逐秒显示 30S 至 01S，55 回 FREE |
| 4 · 再预约、签到、入座、暂离，松手等待释放 | 83589 至 103600 ms，共 20011 ms，LEAVE_EXPIRED | 56、59、63，64–85 从 20S 至 01S，86 回 FREE / EMPTY |

两次签到保留原预约截止时间。两轮自然到期均比设定时长多 11 ms。末轮 19S 内载荷依次为 PRESENT、UNKNOWN、EMPTY，产生三帧，合并连续相同秒数后两种倒计时均无缺秒。末帧时间 103670 ms，seq=5450。

## 核验与边界

- 13:52:24 用户在观察窗口选择 Yes，确认实屏出现 FREE、RESERVED、OCCUPIED、TEMP_LEAVE、ABNORMAL，两种倒计时正常，最终回到 FREE。OFFLINE 仅在启动串口记录中出现。实屏观察为整轮确认，未录制逐帧视频。
- 复位后成功写入帧号 1–86 连续，五态分别 6、43、4、29、4 帧。按 seq 关联最近的管理摘要，按截止时间和帧时间向上取整计算剩余秒数。状态、原因、载荷、剩余秒数共 86 帧均吻合。17 个状态变化或按键操作均有对应帧，管理时间至首个对应帧的取时差为 10–100 ms。[显示任务](../../../src/platform/ws63v102/starflash_seat/seat_app.c#L355) 在复制快照后、写屏前取时，画面有变化且刷新成功才报帧。该差值不含后续写屏和屏幕响应耗时。
- 9 次 USER 操作编号连续。复位后 120 条管理摘要均为 ok=1、rejected=0，114 条 FSR 摘要均为 losses=0、drops=0。8 次 LOAD_PENDING 对应 8 帧 UNKNOWN。按下和松开分别经过 400 ms、160 ms 后得到候选，两次稳定采样确认，从首次变化至确认分别为 420 ms、180 ms。未见 DATA_LOST、OLED 写失败、任务停止或再次启动。
- 本次未复现 051 的 0x80001314，具体成因仍未定位。Q-013 再现早期 Flash Init Fail 0x80001341 随后初始化成功、IRQ 53/46 注册失败、LittleFS 挂载 -84 和两次线程优先级参数无效。仍待验证 OFFLINE 实屏、长时稳定性和运行栈余量。

## 本地证据

D4 工作树 .local/experiments/052_seat_oled_live/ 与主工作树 .local/backups/20261231-seat-oled/052_seat_oled_live/ 各通过 sha256sum -c checksums.sha256 校验 14/14。绝对路径与完整清单见 manifest.txt，实际采集和复核命令见 commands.txt。

| 相对路径 | 字节 | SHA-256 |
| --- | ---: | --- |
| 20261231-135027-629.csv | 29378 | 8e2433a8ae8088c1ba347ebdf50114cc5abd0e65433d15fd1a722067496fe644 |
| 20261231-135027-629.events.csv | 2613 | 0e6b843881ad32913b8699948f1bf928ffb054118bb1862d1587befad3367d0c |
| 20261231-135027-629.json | 328 | 039b358f1a50ac9309558d835b110d69ae606702f9aa8e9abea6ae3cfcb85be5 |
| 20261231-135027-629.raw | 51610 | 20ff59af068faa1b9d0b343dcca5303f9abad2064facabb2ac075dbf1e573c0a |
| 20261231-135027-629.visual.txt | 37 | 766eb4d6d98f88d3f8a126bdba827b20ae22884b084d49e166e8e66954cc5543 |
| capture.log | 973 | c6713c34ce8b1a1bc81e2b6145ef404df68a52b66fcd23ca86fe6ce62d257421 |
| checksums.sha256 | 1201 | f74d17a306a34f8cf748fcf449eb53f7b09341d2c3c03169a9e6eaedf2f473b2 |
| verification.txt | 4688 | 9a4b44adfcc253ea7863342d2f315db17d3ad044124777ebf28f28436018a02e |
