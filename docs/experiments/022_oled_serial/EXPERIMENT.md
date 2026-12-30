# 实验 022 · HH-D01 独立 OLED 实板验证

2026-12-30 16:46:39.007–16:47:10.957（UTC+8，串口窗口）。**SF-020-01 两轮复位均连续报帧，先前拍摄的实物视频显示 A 左、B 右、A 左和完整外框。** 四线独立显示功能通过。视频与串口分时采集，[020 现场计划](../020_oled_build/EXPERIMENT.md#现场验收计划)中的逐帧同步对照缺少同框证据。

## 配置与方法

- 采集前在 feat/oled-display 执行 `git rev-parse HEAD`、`git status -sbuall`、`git diff --stat` 和 `git diff --cached --stat`。HEAD `fbce86b4990b255e728d05222e8f1affaf2f64a6`，12 份文档修改，020、021 记录及 OLED 应用共 5 份未跟踪，暂存为空。
- 润和 HiHope HH-D01，WS63，标称 4 MB Flash。HiSpark_WiFi_IoT_OLED_VER.A，按[四线表](../../HARDWARE_BUDGET.md#oled-独立显示)接 3V3、GND、GPIO15 SDA、GPIO16 SCL，USB 供电。无底板。沿用 [020](../020_oled_build/EXPERIMENT.md) 的 nearlink_dk_3863、liteos_m、sdkv102 1.10.102、ohos-build 1.0.0、RISC-V GCC 7.3.0 ver105.010、ws63-liteos-app。[021](../021_oled_flash/EXPERIMENT.md) 下载包 `out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg`，1,381,012 字节，SHA-256 `da5cbb73c05fb58eaf76289996cee86b31a5ac42f1a75d5e1b42ac7da033b4e5`。
- 按 capture-invocation.txt 用 Windows PowerShell 5.1.26100.10248 `powershell.exe -STA -NoProfile -NonInteractive -Command` 加载 capture-command.txt。确认 BurnTool 已退出、CH340K COM6 正常。只读 115200、8N1、无流控、DTR 和 RTS 关闭。每轮提示短按一次 RST，从调试 UART 初始化开始识别应用，第 6 帧后继续采集约 1.35 秒。脚本退出 0，端口已释放。
- 工作树根执行 `python3 .local/experiments/022_oled_serial/verify.py`，复跑输出与 verification.txt 一致。31.950 秒内 55 个接收块连续覆盖 5,715 字节，时间有序，17 个标记。按原始 `boot.` 分段，用含每行末尾换行符的接收块时间计算间隔。事件文件中的界面标记稍迟。接收时间含传输和主机调度延迟。

## 两轮串口

原始第 1、71 行启动，偏移 0、2914。每轮均有一次调试 UART 初始化、调度器启动和 `SF-020-01 OLED started i2c=1 sda=15 scl=16 addr=0x3c hz=100000`。两轮前 6 帧均为 A-left、B-right 重复三次。首轮结束标记与第二次实际复位之间另收第一轮第 7、8 帧，分别是 A-left、B-right，未计入第二轮。总计 14 帧。未见应用初始化失败、引脚复用变化、写错误、停止、异常或意外重启。

| 轮次 | 收到 boot.（ms） | 帧 1–6 到达时间（自采集起，ms） | 相邻间隔（ms） | 均值（ms） |
| --- | ---: | --- | --- | ---: |
| 1 | 1340 | 2630、4767、6918、9054、11199、13338 | 2137、2151、2136、2145、2139 | 2141.6 |
| 2 | 18583 | 19866、22013、24159、26300、28454、30588 | 2147、2146、2141、2154、2134 | 2144.4 |

每次先写完再打印，随后休眠 2000 ms。额外时间含重画和调度，未测总线实际时钟、ACK 波形、空闲电平、上拉阻值或控制器 ID。配置七位 0x3C 可以驱动本块屏。UART0 输出在两轮中持续，UART1 的 HSO 功能未验证。

## 实物画面

用户在采集前提供 4.76 秒、720×1280 的 HEVC 视频。用 PyPI imageio-ffmpeg 0.6.0 随附 FFmpeg 7.0.2 本地解码，`-an -vf fps=4,scale=230:-2,tile=4x4` 观察全景，另用 showinfo 和 select 检查两次过渡附近的原始帧。完整命令及时间在 decode.txt 和 transition.txt。

| 视频时间（秒，约） | 观察 |
| --- | --- |
| 0、1.667 | 正向 A，左侧方块 |
| 1.709、1.751 | 字形或方块局部仍保留前一图案 |
| 1.792–3.835 的抽样 | 正向 B，右侧方块 |
| 3.876、3.918 | 方块和字母先后变化，局部新旧内容共存 |
| 3.960、4.168 | 恢复正向 A，左侧方块 |

稳定画面四边可见，未见持续缺边或错页。过渡混合与逐页更新相符，拍摄扫描也可能影响观察。现有视频无法确定每个串口帧的实际呈现时间或保证无闪烁。

## 启动告警与原件

Q-013 仍在。每轮早期 `Flash Init Fail! ret = 0x80001341` 后出现 SSB Flash Init Succ! 和 Flash Init Succ!，flashboot 版本 1.10.102。IRQ 53、46 各一次 0x2000904，thread[11] func null 一次，osal_kthread_set_priority 参数无效两次。LittleFS 初始化 0xffffffff、格式化 -28、挂载 -84、文件打开 -2147483647 三次。另见 secure verify disable、flash_encrypt disable 和系统从 NV 读取的日志。持久化和运行期 NV 写入情况仍待核实。

原件在 `.local/experiments/022_oled_serial/`，主目录另存 `.local/backups/20261230-oled/022_oled_serial/`。两处 `sha256sum -c checksums.sha256` 各通过 16/16。公开记录仅列摘要与校验值。

| 本地原件 | 字节 | SHA-256 |
| --- | ---: | --- |
| 20261230-164638-984.csv | 2714 | `d1d8a6b67b13ab50cccbddfde2ad2e551abee8de6b302d525ac0db5f886ca7be` |
| 20261230-164638-984.events.csv | 1070 | `5c566829923671ead4310ff23f16b57773de294305d2b4409f2f768c03af251a` |
| 20261230-164638-984.json | 327 | `564ccca5d9519524b6cf91820762b28d5e3348618ed9719779f6e6698d08c8b2` |
| 20261230-164638-984.raw | 5715 | `29b6d7f86e088d9516c324e99f60b3909c0a1715cda55724a1c6493ab1321259` |
| capture-command.txt | 7355 | `aebdd6c06a54ec1d05cf0d0db8534be9eaf0dde02c47fa98eed139d555270a54` |
| capture-invocation.txt | 231 | `1fa7cc05a97e10494121b14b1ac2b7fedad3663c92ccd7d3d61c0ae322e98580` |
| capture-output.txt | 397 | `ef6ab9347e2b09e18a9e0acdbf84b843f9f3ced0727856d4cf01f3bdae74de38` |
| checksums.sha256 | 1346 | `0dcc12fc923b9c4cc58d537a0e55ad3f7a43db0204e2797870579789071210cc` |
| decode.txt | 2900 | `3829aa4b5f7ab318815995827b7b4f58ce4ce1735342b002c0a70200593f5bdd` |
| initial-state.txt | 1638 | `86fbed40d5de953f95d4fec758d8b7dee4d3449e2b8d20ad1ddc0646287a2d35` |
| oled.mp4 | 247949 | `06db3217933bba98d8f2d9a26124200c956b1552c9460fbb0f048d87a909a3eb` |
| transition.txt | 46481 | `9234e5001a52f14d36337ef8f8f58350dbef18e0ad4f7447ba5c32d586d27f40` |
| verification.txt | 382 | `679d8b0816b48057d566dc74c4c9c649e1148e4079502f5b077b103adc0efd52` |
| verify.py | 3120 | `39350ba9530d3abf69f65435d6bd8a1e6a80c978b97ac641b40ff6e61466f15c` |
