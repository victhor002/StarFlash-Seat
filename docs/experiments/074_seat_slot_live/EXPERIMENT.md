# 实验 074 · 三板整插四轮业务联调

2026-12-31（UTC+8），WSL2，Python 3.10.12，HH-D01 / WS63，标称 4 MB Flash。feat/seat-led-feedback，HEAD 67bfc301f1e51658ede5c852f2e0c45cc99e3cdb，整插版与接线文档修改中，暂存区空。nearlink_dk_3863，liteos_m，sdkv102 1.10.102，ws63-liteos-app，ohos-build 1.0.0，RISC-V GCC 7.3.0 ver105.010。

副本 out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg，1393556 B，SHA-256 58c4847b099dee7ca050b17022241c0e7c3ec67c967ca1aafe7f24be719ada2c，real_slot，SF-D4-SLOT-01 FSR。

Windows PowerShell 5.1.26100.10248 使用 powershell.exe -NoProfile -NonInteractive -Command，按 command.txt 加载 capture.txt。CH340K COM6 只读，115200、8N1、无流控，DTR/RTS 关。按弹窗短按一次 RST，执行 python3 .local/experiments/074_seat_slot_live/verify.py .local/experiments/074_seat_slot_live。15:48:26–15:50:20，618 块、43 个标记。

沿用 [073](../073_seat_slot_lights/EXPERIMENT.md) 接法。用户按提示进行预约签到、暂离返回和意外离座、未预约占座、预约到期、暂离到期。执行 python3 .local/experiments/074_seat_slot_live/check-live.py 核对事件、采集、倒计时和每帧快照。

- 115 条采集、122 条管理摘要，USER 9 次、转换或操作 17 条。预约 30001 ms、暂离 20001 ms。无采集丢失、队列丢弃或业务拒绝。Q-013 早期告警持续。
- 87 帧 OLED 的状态、原因、载荷和倒计时均匹配。8 次待定对应 9 帧，第 62、63 帧同属 seq=4187，倒计时从 27S 到 26S。首次校验误设每次待定只能显示一帧。保留原始检查和失败记录，改用待定到恢复的序号区间校验，8/8 均覆盖。按下和释放分别满足 400 和 160 ms 门限及两样本确认。
- 36 条 LED 记录核对通过，用户确认五种在线画面及两类倒计时、灯色互斥、无蜂鸣。最后 FREE / EMPTY，绿灯。未测长时稳定性。

## 证据

工作树 .local/experiments/074_seat_slot_live/ 与主工作树 .local/backups/20261231-seat-led/074_seat_slot_live/ 各校验 16 项。绝对路径、命令和清单见私有目录 commands.txt、manifest.txt 及 checksums.sha256。

| 本地文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| 20261231-154826-046.raw | 57367 | 74fa93b4b4182d760128556ba91abb03a3b0522bf690899023e0459082685d61 |
| 20261231-154826-046.visual.txt | 37 | 934018aa6c7d626eff6fb1aaff6203d7ccf1d7b3cf05121832a36040cacf4687 |
| verification.txt | 2219 | c91228e163ff78e3b22f2aa1f00a09d462baae33773ad4c9545fd93519dc08bd |
| analysis.txt | 5388 | 452ec6ef323edc9a38b76a37dbe07d05e479637aa09f89d3eb658ebc972814b6 |
