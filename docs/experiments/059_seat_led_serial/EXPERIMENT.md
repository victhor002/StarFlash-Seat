# 实验 059 · SF-D4-LED-01 启动与三路复用回读

2026-12-31（UTC+8），WSL2、Windows PowerShell 5.1.26100.10248、Python 3.10.12，HH-D01，WS63，标称 4 MB Flash，CH340K COM6。feat/seat-led-feedback，HEAD 3b7b7ff2579e552076aa61d627c88b7bdab42201，D4.2 源码、测试与记录整理中，暂存区空。nearlink_dk_3863，liteos_m，sdkv102 1.10.102，ws63-liteos-app，ohos-build 1.0.0、RISC-V GCC 7.3.0 ver105.010。

本轮目标为 [055](../055_seat_led_build/EXPERIMENT.md) real_led，SF-D4-LED-01 FSR，副本 out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg，1393236 B，SHA-256 688344a26e3bc6b841b258aa24ded37bf76f473510e4a55d029078a8ad5c2b96。

Windows 执行 powershell.exe -NoProfile -NonInteractive -Command，按 command.txt 用 ReadAllText 和 ScriptBlock 加载 capture.txt。COM6 只读，115200、8N1、无流控、DTR/RTS 关。弹窗提示松开 USER 和 FSR、短按一次 RST。[058](../058_seat_led_flash/EXPERIMENT.md) 后端口释放直接核对版本与 GPIO。14:51:04.100–14:51:12.694，8594 ms。工作树根执行 python3 .local/experiments/059_seat_led_serial/verify.py .local/experiments/059_seat_led_serial，53 个接收块、7 个标记，偏移连续。

- 单次启动，六任务报告成功。206 ms 管理进入 OFFLINE，GPIO07、02、08 逐一回读 mux=0 dir=0，284 ms OFFLINE / UNKNOWN 对应 OFF。464 ms 稳定空载进入 FREE，473 ms seq=2 输出锁存核对 GREEN。497 ms OLED 第 1 帧 seq=3 FREE / EMPTY。5 条管理摘要，未观察到复用改变、驱动退出、写失败、采样丢失或队列丢弃。
- Q-013 的早期 Flash 0x80001341、IRQ 53/46、LittleFS 及优先级告警持续。目视窗口选择 Cancel，接线及亮灭未确认。锁存值和写屏返回值仅支持驱动层结论。

## 证据

工作树 .local/experiments/059_seat_led_serial/ 与主工作树 .local/backups/20261231-seat-led/059_seat_led_serial/ 各校验 12 项。完整清单、绝对路径和命令见 manifest.txt、commands.txt。

| 私有目录相对路径 | 字节 | SHA-256 |
| --- | ---: | --- |
| 20261231-145104-078.raw | 5578 | d78e5a103fddc2ecce78f795570d18e281404f71ee68cc1eea2af3941a34bc74 |
| 20261231-145104-078.events.csv | 397 | e84364e1f5c588552cf3d50b84b0d7288130a4942740e11d4b31fb84999fa906 |
| 20261231-145104-078.visual.txt | 96 | d136c5956917faaeb922f5235584b5077fa29eb5456833487c04f8acd254534d |
| verification.txt | 724 | 8477256042048f55bf0d26d4bc767aabb1701d05b843cdf66ff23eb4fa9dbe9a |
