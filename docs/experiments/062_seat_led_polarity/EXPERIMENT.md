# 实验 062 · SSL 五线逐灯、亮灭、极性和互斥

2026-12-31（UTC+8），WSL2、Windows PowerShell 5.1.26100.10248、Python 3.10.12，HH-D01，WS63，标称 4 MB Flash，CH340K COM6。feat/seat-led-feedback，HEAD 3b7b7ff2579e552076aa61d627c88b7bdab42201，D4.2 源码、测试与记录整理中，暂存区空。nearlink_dk_3863，liteos_m，sdkv102 1.10.102，ws63-liteos-app，ohos-build 1.0.0、RISC-V GCC 7.3.0 ver105.010。

本轮目标为 [055](../055_seat_led_build/EXPERIMENT.md) real_led，SF-D4-LED-01 FSR，副本 out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg，1393236 B，SHA-256 688344a26e3bc6b841b258aa24ded37bf76f473510e4a55d029078a8ad5c2b96。

Windows 执行 powershell.exe -NoProfile -NonInteractive -Command，按 commands.txt 用 ReadAllText 和 ScriptBlock 加载 capture.txt。COM6 只读，115200、8N1、无流控、DTR/RTS 关。弹窗提示松开 USER 和 FSR、短按一次 RST。沿用 [061](../061_seat_led_isolate/EXPERIMENT.md) 的 EXB_3863_V0、主控和 OLED 整插、FSR P10 对地。按 five.txt 弹窗断电接 SSL 的 3V3、GND、RED→P07、YELLOW→P02、GREEN→P08，右槽空置，BEEP 悬空。用户选择就绪。执行 python3 .local/experiments/062_seat_led_polarity/verify.py .local/experiments/062_seat_led_polarity。

15:04:52–15:05:28，196 块、17 个标记，复位后 30 条管理摘要、15 帧 OLED、14 条 LED。三脚均 mux=0 dir=0。以业务触发逐色观察。

| 板端 ms | 操作及回读 | 弹窗目视 |
| ---: | --- | --- |
| 284 / 473 | 启动 OFF，稳定空载 GREEN | 空闲仅绿 |
| 7194 | 预约 YELLOW，再短按签到 | 预约和签到仅黄 |
| 14684 | 按住圆片入座 RED | 在座仅红 |
| 19035 起 | 松手，ABNORMAL，红路高低交替 | 红灯与全灭交替 |
| 23335 | 短按解除，GREEN | 互斥、无蜂鸣、最终绿 |

五项均 Yes，功能表现与设计高亮低灭一致。异常状态内 RED 记录时间 19055、20055、21045、22035、23035 ms，间隔 1000、990、990、1000 ms。进入异常前已在座亮红，首个 RED 记录是状态改变。半周期记录间隔 480–520 ms。时间为板端取时，未测光学边沿、复位瞬态和极短重叠。未见驱动退出，Q-013 仍在。

## 证据

工作树 .local/experiments/062_seat_led_polarity/ 与主工作树 .local/backups/20261231-seat-led/062_seat_led_polarity/ 各校验 13 项。完整清单、绝对路径和命令见 manifest.txt、commands.txt。

| 私有目录相对路径 | 字节 | SHA-256 |
| --- | ---: | --- |
| 20261231-150452-578.raw | 18088 | bd5f6bca9170092354a02628b437f40107c27e419b707f6539c1cfbcdf4aa101 |
| wiring.txt | 42 | 355f933103ba3652db79b667416473984edee8dab06e0b50700e7419eba90be0 |
| 20261231-150452-578.visual.txt | 359 | 24bf9f967d02bc3b881565480376b29b457805672b514d8968c2117c70b5132f |
| verification.txt | 1512 | 4006c292122a4004cbc9b56192fd214ecdf774e02881f31febf62f4fac9553c4 |
