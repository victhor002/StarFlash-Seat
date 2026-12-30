# 实验 030 · HH-D01 两轮 PWM 短响与停止验证

2026-12-30 18:30:34.436–18:31:18.468（UTC+8）。**独立短响和停止通过。** 两轮 RST 均收到完整 SF-028-01 启动、有限周期请求、停组和延时低电平回读。用户两轮分别选择“听到一声短响，随后一直安静”。

## 条件与方法

- 验证 [028](../028_buzzer_build/EXPERIMENT.md) 在 [029 单次下载](../029_buzzer_flash/EXPERIMENT.md) 后的实板行为。D-023 已使用，成功后获准本次串口和现场观察。HH-D01，WS63，标称 4 MB Flash。用户确认断电改线 3V3、GND、GPIO10 → SSL VER.A BEEP，GPIO07、GPIO09 空置。按[电路](../../HARDWARE_BUDGET.md#gpio10-与-ssl-蜂鸣器)预期 Q4 高有效，GPIO10 模式 1、PWM2、组 1。
- feat/gpio-led，HEAD 9ba7fb87aad1c0b6acaf09a5a6ae2d112202cba2。11 份文档已修改，023–029 记录及 LED、蜂鸣器应用未跟踪，暂存区为空。sdkv102 1.10.102、nearlink_dk_3863、ws63-liteos-app、ohos-build 1.0.0、RISC-V GCC 7.3.0 ver105.010。采集前复核副本 out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg，1,380,884 字节，SHA-256 4e9ca2cab193b29696ac1da544a9fb564c65f1aead2ad98c41113f1447612bc1。
- BurnTool 退出后运行 powershell.exe -STA -NoProfile -NonInteractive -Command 加载本地 capture-command.txt，完整命令见 capture-invocation.txt。Windows PowerShell 5.1.26100.10248，CH340K COM6、115200、8N1、无流控、DTR/RTS 关。Windows Forms 提示每轮短按一次 RST，收到 done 后再等至少 5 秒才显示听感选项。第一轮选择正常短响后进入第二轮。窗口提示时刻与按键时刻可能不同。
- 只读采集 44.033 秒，5,478 个原始字节，54 个接收块、15 个事件。保留接收时间、单调计时、偏移、长度和每轮选择。采集正常结束，COM6 已释放。工作树根执行 python3 .local/experiments/030_buzzer_serial/verify.py。首次校验脚本将相邻行首尾偏移相等误判为重叠，修正为允许紧邻后对原文件复核通过。两轮起点为字节 0、2778，数据块覆盖连续，四条应用输出的顺序、偏移和事件对应一致。

## 串口与现场结果

| 轮次 | 原始行号（ready、api、burst、done） | 板端 burst（ms） | done（ms） | done 后至开放选择（主机 ms） | 用户确认时间及听感 |
| --- | --- | --- | ---: | ---: | --- |
| 1 | 48、61、62、64 | 3168–3306 | 6316 | 5112 | 18:30:57.231，一声短响，随后一直安静 |
| 2 | 114、127、128、130 | 3168–3306 | 6316 | 5116 | 18:31:18.456，一声短响，随后一直安静 |

两轮各一次 boot、调试 UART 初始化和调度器入口，应用回显一致。以下为两轮共同字段摘要，省略前缀、其他系统输出及本机标识。

    ready pin=10 mode=1 ch=2 group=1 low=1 wait_ms=3000
    api_hz=40000000 half_ticks=14815 cycles=324 repeat=0
    burst ms=3168..3306 mux=1 started=1 held=1 stop=0x0 low=1 close=0x0
    done ms=6316 clear=0x0 low=1 ok=1

- 两轮模式切换和启动返回正常，停组、按通道关闭、清组均成功。切回 GPIO 后及 3010 ms 后，模式、内拉、方向和低输出寄存器复核均通过。采集范围内无额外启动、第二次短音请求、PWM 配置错误、IRQ 56/57 报错、LOS_HwiDelete 或程序异常。
- 板端 138 ms 从切换复用前到恢复低电平后，含调度与调用开销。按 [V151 时钟选择](../../WS63V102_SDK_AUDIT.md#53-pwm蜂鸣器和定时器)推算约 2699.97 Hz、50%、324 周期约 120 ms。API 固定返回 40 MHz。无波形或录音测量，听感来自现场表单。未独立测量频率、实际占空比、声长、响度、引脚电平、极性、电流和关断瞬态。未单独区分有限周期自动停止与主动停组的贡献。未测试连续驱动或业务告警联动。
- Q-013 仍在。每轮早期 Flash Init Fail 0x80001341 一次，随后 SSB Flash Init Succ。IRQ 53 和 46 各一次 0x2000904，LittleFS 六条错误，thread[11] func null 一次，优先级参数无效两次。两轮均完成应用流程，告警根因仍未解决。

## 本地证据

原件 .local/experiments/030_buzzer_serial/，备份 .local/backups/20261230-buzzer/030_buzzer_serial/，两处 sha256sum -c checksums.sha256 均通过 10/10。公开仅列结果、相对路径与校验值。原始串口、现场表单及命令保存在本地。

| 文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| 20261230-183034-414.csv | 2664 | 6d5388996ba1979e7cb8f639868e4d46df89c2f3abd2eaf75c039142b0e240a9 |
| 20261230-183034-414.events.csv | 863 | 32effeafc660dca38110ace227da133dda6a181f1ab4dd2fa566d7f254e0463c |
| 20261230-183034-414.json | 327 | 8a31d7dbb22a6b08911b771c25783534b7f701a176e8bc5f32ec4e8ac3ff2643 |
| 20261230-183034-414.observation.json | 377 | 7f0c7ac9a116bc83ca6081848d53de54dc4c4fe62d810b3434d70fc16b3c7bb4 |
| 20261230-183034-414.raw | 5478 | 8b5fb527b013ff1bbb5ae9e1f6b795b6e6501b2a3bc0f79801749a8ec553a7a1 |
| capture-command.txt | 9272 | 9bc04a3c865f860a19dd53ffdc568fdd061ae9acaef6375d504e16bcb5862e3a |
| capture-invocation.txt | 233 | 33d19fa7acd4499bfed8d245114f8887f7613997f6061882da8a9bb0c4d5a82d |
| checksums.sha256 | 889 | 2a542342978b1eb3e625fa517fa936ca5fb13e9a89c9fabdb18098b6374dfa66 |
| initial-state.txt | 2065 | e27277850fb259303b119fb0258d3ac557fedaedc418b1709a420d4fbad8490d |
| verification.txt | 794 | ea2d5532af112b6c2c352dade2614acf29e60416fa085da513dccbbcb6557f39 |
| verify.py | 3342 | f9516410c94acbdbd162cdd79cf1369875afbd91af852cc929eee344844b900e |
