# 实验 047 · 按住复位、短触、恢复预约与暂离有载到期

2026-12-31（UTC+8），D-035。HH-D01，WS63，标称 Flash 4 MB。分支 `feat/fsr-load-sensing`，HEAD `da27e84f7b4ff3506eb9fe6a66cc50ac739a5c22`，首段开始前工作树和暂存区干净，核验时新增 044–046 未跟踪实验记录，暂存区空。WSL2、Python 3.10.12、Windows PowerShell 5.1.26100.10248。沿用 [043 构建](../043_seat_real_build/EXPERIMENT.md) 的 `SF-D3-REAL-01 FSR`，源码 `c2a5bfd`，nearlink_dk_3863、liteos_m、sdkv102 1.10.102、ws63-liteos-app，ohos-build 1.0.0、RISC-V GCC 7.3.0 ver105.010。产品包 `ws63-liteos-app_load_only.fwpkg`，1,386,196 B，SHA-256 `2ffbba1552cccbf1fc7dacfbcb20a4eeacfdc646dcef5bcc583a1cc5838e65b4`。

[044 下载](../044_seat_real_flash/EXPERIMENT.md)后复用同一固件。Windows 检查 BurnTool 已退出、CH340K COM6 正常，115200 8N1，无流控，DTR、RTS 关闭。执行 `powershell.exe -STA -NoProfile -NonInteractive -Command`，参数为 `& ([scriptblock]::Create([IO.File]::ReadAllText("<Windows 脚本路径>")))`，各段私有脚本及合并输出见下表。窗口提示操作，程序只读串口。D3 根执行 `python3 -u .local/experiments/047_seat_real_edges/verify.py > .local/experiments/047_seat_real_edges/verification.txt 2>&1`。前三段以调试 UART 启动行切分，末段直接使用在运行的业务日志，核对时间、原始字节偏移、提示事件、任务配置、事件序列及固件哈希。

沿用 [046](../046_seat_real_press/EXPERIMENT.md) 的 GPIO10 普通上拉、单片 FSR 与 GND 接线。手按裸片，USER 短按，按提示操作。全程使用 043 的 real 固件。保留三段中止采集及一段完整补采，各段独立建立串口连接，间隔无记录。

| 主机起始时间 | 脚本 / 日志 | 采集块 / 提示数 | 结果 |
| --- | --- | --- | --- |
| 12:46:08 | capture-command.txt / capture.log | 68 / 3 | 首次按住复位未复现，447 ms 空载进入 FREE，7 条电平摘要均为高，等待失败 |
| 12:47:51 | capture-recheck.txt / recheck.log | 159 / 25 | 先检出 PRESENT，再提示保持按住并复位。带载复位、短触过滤、异常后恢复预约及签到已记录。随后入座等待超时 |
| 12:49:18 | capture-loaded.txt / loaded.log | 228 / 13 | 松手复位后完成预约、签到和入座。暂离期间先空再有载，触发返回，有载到期等待超时。末尾 64 字节不完整行保留在原件，分析完整行时排除 |
| 12:50:48 | capture-continue.txt / continue.log | 168 / 19 | 沿用当前状态，解除异常后重新预约、签到和入座。验证有载暂离到期转异常，松开确认回 FREE。12:51:28.797 结束 |

## 板端事件与时序

1. 第二段首个 READY 为 666 ms，raw=0，连续低 400 ms。686 ms 从 OFFLINE 直接转 ABNORMAL，原因 UNAUTHORIZED_LOAD。松开后 2257 ms 确认空载，6437 ms 短按解除。本段为按住圆片时短按 RST，带载断电冷启动未测。
2. 第二段点按在 8027 ms 首次报低，8427 ms 报连续高 160 ms，8447 ms 空载确认。期间 FREE → FREE，未触发异常。按 9817 ms 预约、12127 ms 未签到加载转异常、15317 ms 空载确认恢复 RESERVED、17017 ms 签到的剩余时间反算，原截止均为 39817 ms。18137 ms 报低后 18377 ms 已连续高 160 ms，未满足入座门限。
3. 第三段 23017 ms 申请暂离，24457 ms 确认空载，29348 ms 确认有载并返回 OCCUPIED。48038 ms 未申请暂离直接松开转 ABNORMAL。末段从 87430 ms 的 ABNORMAL 空载摘要开始，92860 ms 确认解除。两段之间串口关闭，未连续监控。
4. 末段 97700 ms 预约、99841 ms 签到、101820 ms 入座、103981 ms 申请暂离。111101 ms 出现高电平，LOAD_PENDING 将载荷置 UNKNOWN。111661 ms 已连续低 400 ms，111681 ms 恢复 PRESENT，期间保持 TEMP_LEAVE。123992 ms（seq 6481）有载到期转 ABNORMAL，原因 LEAVE_EXPIRED。用时 20011 ms，晚 11 ms。125571 ms 已确认空载，127022 ms（seq 6636）按键解除至 FREE。

四段共三次 RST，启动均见 Q-013 既有告警。完整摘要中未见写队列失败、丢样、拒绝或采样失效。板端报告按变化和周期输出，无法还原全部短暂跳变，也未测物理按压力或接触时刻。真实固件停采故障注入、同刻冲突、长时间运行、ADC 和人体坐姿仍待验证。

## 私有归档

D3 工作树 `.local/experiments/047_seat_real_edges/`，主工作树备份 `.local/backups/20261231-seat-real/047_seat_real_edges/`。完整绝对路径、大小和哈希见 manifest.txt。两处 `sha256sum -c checksums.sha256` 各通过 27/27。

| 文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| 20261231-124608-815.csv | 3328 | 47c215883e25a04da17dc9023edc60e6f2b108e3668ae64e8f1e35d56b7473d8 |
| 20261231-124608-815.events.csv | 188 | 9f760f19ff1fc78363187af4e702c4a5f259e13e32cb72c9a1326f8d4abd961a |
| 20261231-124608-815.json | 328 | cbb141d4ccf3fe03b4253dee5ec4a35d3a587a833954aba6cda4ae489b081ca2 |
| 20261231-124608-815.raw | 6868 | 26b8ca1e5589b980a01d6019528c0fc9ccd5fccf50b20eec4a1f3b15ac321189 |
| 20261231-124751-690.csv | 7871 | 587467fa9bb1ff085b3f379cfae9f110eb6228c44893a8662d56379758b83941 |
| 20261231-124751-690.events.csv | 1530 | 5e9f8324deda74191df03530619bb3850912a735c4dc610007d356cad20de617 |
| 20261231-124751-690.json | 328 | 806a14b324ac0488e471b933a14d6c4664739a4564b91d2d94b12fb824baf08a |
| 20261231-124751-690.raw | 15530 | c31dd86f59959e47fcdd1810431d75dc06708fff986917dbc92fc282ed8b1792 |
| 20261231-124918-142.csv | 11338 | c79c8abe5845ea8ffefb3c01204295cd010a0cc5036d045cbe34e6aaeb8386fa |
| 20261231-124918-142.events.csv | 786 | f32a591d5b3b5b3256b36aa086876a10fec1cd8dcee4365add6df59eef3db1a7 |
| 20261231-124918-142.json | 328 | f51b1ec2c21ddc58dd7bc4bacc7274469640d2a5b86fc3da541ad21ac91ba4a2 |
| 20261231-124918-142.raw | 20912 | 2f7adf8308d11d45f23b1cb9fdf3954d92b2641d2691912edfbcd10b8738ab72 |
| 20261231-125048-585.csv | 8332 | a6b535b889611f4051ec569effc4792db91909b334934784433fd06dfbfaffe3 |
| 20261231-125048-585.events.csv | 1200 | 8c3844be68e3d07b31b2f39473a85e6ae2d98706e3610ce67fd87a0853526686 |
| 20261231-125048-585.json | 327 | ba64dbec9ee7046b2f028800332e2aee737ac4ec9a05ba057eb1b0852f332163 |
| 20261231-125048-585.raw | 15422 | 20ccb34043a4e3d519f05f3300e4119bbf2f140841fdac71b12ece040ea3c7c9 |
| capture-command.txt | 10251 | 7eb8ac2d7eca96e2e397455171c82180efafa20062d440c1b71413261107ead8 |
| capture-continue.txt | 10546 | b55a4ec316dee27937a3b4c15e681b8a534940938d7a97a50248955787372ce5 |
| capture-loaded.txt | 9579 | a3f1373a605e454074994199a825430ee55ee77ec7677e29dca733df9b8b0975 |
| capture-recheck.txt | 10857 | 3ca16cbaac9e2127019dd9efe6fb6660207d9a8f0e23f526c618e55ba62f1487 |
| capture.log | 519 | 8947791d41bf4371c452768b7c5a46deccb11e5a25accf12f5aab6bcc7d5b5af |
| continue.log | 462 | 6480e68e2252bda06265929d4ba3913d8ca045795445fc5551e5f124ce957379 |
| loaded.log | 784 | 0cc447c55f9b74ee776eb9059f279ebee08f7fa9407dee47426237da955ea5fb |
| recheck.log | 1016 | 5c65415d848c09dbc116e6722f169b7cdd9fcf10a18ae067b02fb653cc44a06d |
| verification.txt | 4600 | 9bf2fbeeb798065291cab70278d69a9537798589b76aab8f1e7086edea8444f5 |
