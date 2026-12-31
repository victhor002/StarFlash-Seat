# 实验 063 · 五线 SSL 与 OLED、USER、FSR 四轮联调

2026-12-31（UTC+8），WSL2、Windows PowerShell 5.1.26100.10248、Python 3.10.12，HH-D01，WS63，标称 4 MB Flash，CH340K COM6。feat/seat-led-feedback，HEAD 3b7b7ff2579e552076aa61d627c88b7bdab42201，D4.2 源码、测试与记录整理中，暂存区空。nearlink_dk_3863，liteos_m，sdkv102 1.10.102，ws63-liteos-app，ohos-build 1.0.0、RISC-V GCC 7.3.0 ver105.010。

本轮目标为 [055](../055_seat_led_build/EXPERIMENT.md) real_led，SF-D4-LED-01 FSR，副本 out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg，1393236 B，SHA-256 688344a26e3bc6b841b258aa24ded37bf76f473510e4a55d029078a8ad5c2b96。

Windows 执行 powershell.exe -NoProfile -NonInteractive -Command，按 command.txt 用 ReadAllText 和 ScriptBlock 加载 capture.txt。COM6 只读，115200、8N1、无流控、DTR/RTS 关。弹窗提示松开 USER 和 FSR、短按一次 RST。沿用 [062 接线](../062_seat_led_polarity/EXPERIMENT.md)。15:06:05–15:08:17，131752 ms，707 块、43 个标记。工作树根运行 python3 .local/experiments/063_seat_led_live/check-live.py 以及 python3 .local/experiments/063_seat_led_live/verify.py .local/experiments/063_seat_led_live。

| 轮次 | 管理任务板端时间 ms | 灯色及结果 |
| --- | --- | --- |
| 1 | 15655 预约，18375 签到，23585 入座，28555 暂离，32175 返回，34205 异常，37035 解除 | 黄、黄、红、黄、红、红闪、绿 |
| 2 | 40326 空闲载荷待定，40746 未预约载荷，50436 解除 | 40347 全灭，40766 红闪，50456 绿 |
| 3 | 52856 预约，82867 到期 | 黄至绿，30011 ms |
| 4 | 96618 预约，99618 签到，101538 入座，105838 暂离，125849 到期 | 黄、黄、红、黄、绿，暂离 20011 ms |

复位后 139 条采集摘要、144 条管理摘要、9 次 USER，未见拒绝、丢弃或采集失效。41 条 LED，状态顺序与管理摘要吻合，按异常转换取时核对相位。OLED 首帧 497 ms，末帧 125929 ms，90 帧状态、原因、载荷、剩余秒数按序列核对均吻合。17 个转换或操作至显示取时差 10–100 ms。两段倒计时逐秒核对通过，用户两次选择 Yes 确认实屏、灯色互斥和静默。Q-013 仍在。

初版复核沿用 052 固定 8 次待定断言失败。实测 9 次，逐个按来源编号关联 WAITING、READY 和第二个样本。31085 ms 曾转低，31365 ms 已连续高 160 ms，31385 ms 仍 TEMP_LEAVE。31755 ms 再次转低，32175 ms 才确认返回。修正分析脚本后核对原始数据，9 个待定和 9 帧 UNKNOWN 对应，未以瞬时波动提前返回。

## 证据

工作树 .local/experiments/063_seat_led_live/ 与主工作树 .local/backups/20261231-seat-led/063_seat_led_live/ 各校验 17 项。完整清单、绝对路径和命令见 manifest.txt、commands.txt。

| 私有目录相对路径 | 字节 | SHA-256 |
| --- | ---: | --- |
| 20261231-150605-389.raw | 64101 | d57dc74d57506b6964abf5c84654d5fe0b24d453273bc45f9cd3cf0107605c2b |
| 20261231-150605-389.visual.txt | 37 | b2e2143ceb3258cc41a21791ecac88c102a214e8520735ca2ba4080e23c07bff |
| 20261231-150605-389.lights.txt | 37 | 597319314680ade9fff0cc7123e9262a4fd85996b9a52954b9f42e87c0ec2b04 |
| live-check.txt | 5767 | e4d710e5344c92f09eb5dbf3eda15e932cdaf9fc1e3c5311956bfe8bb735b698 |
| verification.txt | 2442 | a53eb48d40772f81ac31e88f5b95eba67f4656b433185dbef22d5c0eb100ac3e |
