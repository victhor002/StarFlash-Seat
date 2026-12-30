# 实验 027 · GPIO07 两轮复位输出与 SSL 红灯 D1 观察

2026-12-30（UTC+8）。**单路独立闪烁通过。** 两轮复位均连续输出序号 1–8，命令与输出寄存器一致。用户在随后实时对照时确认 D1 低灭高亮，至少三次完整亮灭。两轮复位时的实物表现未确认。

## 条件与步骤

- [实验 026](../026_led_flash/EXPERIMENT.md) 单次下载成功后，沿用同一块 HH-D01（WS63，标称 4 MB）及[SSL VER.A 三线直连](../../HARDWARE_BUDGET.md#gpio07-与红绿灯板)，3V3、GND、GPIO07 → RED。BurnTool 5.0.39 已退出。本次仅接收 COM6 数据，结束后已释放端口。
- [025 构建](../025_led_build/EXPERIMENT.md) 的 `SF-025-01`，sdkv102 1.10.102，ws63-liteos-app，ohos-build 1.0.0、RISC-V GCC 7.3.0 ver105.010。SDK 副本 `out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg`，1,378,644 字节，SHA-256 `534fc2fc083ef9511b109cf8f8aae0e39a8e4a8488892b48ff2216dfda2bb64f`。
- `feat/gpio-led`，HEAD `9ba7fb87aad1c0b6acaf09a5a6ae2d112202cba2`。17:57:45 保存 `git rev-parse HEAD`、`git status --short --branch -uall`、`git diff --stat`、`git diff --cached --stat`。11 份文档有修改，023–026 七份记录和两份 LED 应用文件未跟踪，暂存为空。
- Windows PowerShell 5.1.26100.10248。用 `powershell.exe -STA -NoProfile -NonInteractive -Command` 加载本地 capture-command.txt，完整命令见同目录 capture-invocation.txt。CH340K COM6、115200、8N1、无流控，DTR/RTS 关。Windows Forms 每轮提示短按一次 RST，串口收到应用序号后显示 cmd、reg。记录原始字节、接收块的本地时间、单调计时、偏移与长度，以及窗口事件。提示时间不能替代按键动作时间。
- 17:58:14.546–17:58:36.408 两轮复位。两轮均选“未看清或未观察”。18:00:37.352–18:00:54.095 用 observation/ 下的同名命令和脚本继续只读观察，放大显示序号和 cmd，无需复位。18:01:02 保存用户选择。两次均正常结束。工作树根运行 `python3 .local/experiments/027_led_serial/verify.py`，再加参数 `observation` 复核补采。两份原始记录的接收块连续覆盖全部字节，事件偏移、序号、命令和寄存器检查均通过。

## 串口与实物证据

初始采集 21.862 秒，61 个接收块、23 个事件。首个 `boot.` 前的 62 字节为原运行序号 125，单独保留。两次启动分别位于字节偏移 62、3017（第 2、73 行）。每轮各一次 `APP|dbg uart init ok.`、进入调度器和 `SF-025-01 LED started pin=7 active=1 interval_ms=1000`。

| 轮次 | 原始连续序号 | 前 8 条的板端 ms | 前 7 段间隔（ms） | 平均间隔 |
| --- | --- | --- | --- | ---: |
| 1 | 1–10 | 157、1176、2186、3196、4206、5216、6226、7236 | 1019、1010、1010、1010、1010、1010、1010 | 1011.29 ms |
| 2 | 1–9 | 157、1176、2186、3196、4206、5216、6226、7236 | 1019、1010、1010、1010、1010、1010、1010 | 1011.29 ms |

- 两轮窗口均显示到 9。第二轮提示后、实际重新启动前还收到第一轮的 10。按启动分界共 19 条，奇数 `cmd=reg=0`、偶数 `cmd=reg=1`。以 TCXO 毫秒值相减，包含打印与调度开销。配置休眠 1000 ms。
- 补采 16.743 秒，22 个接收块、18 个事件。连续 130–145 共 16 条，板端 130461–145612 ms，15 段间隔中 14 段为 1010 ms、1 段为 1011 ms，均值 1010.07 ms。全部命令与回读相符。两次采集间隔未监测。
- **用户现场观察**。补采时对照大字实时命令，用户选择“cmd=0 灭、1 亮，至少三次完整亮灭”。依据为观察表单和同时段串口数据。未取得逐帧视频，无法逐条核对光学延迟。`reg` 为 V150 输出寄存器。没有万用表，未测电压、电流、通断、引脚瞬态或光学周期。

## 告警与边界

两轮均未见 GPIO07 复用忙、配置改变、写入失败、任务创建失败、处理器异常或额外启动。Q-013 持续，每轮有一次 Flash Init Fail 0x80001341，随后 SSB Flash Init Succ，IRQ 53 和 46 各一次 0x2000904，LittleFS 六条错误、thread[11] func null 一条和优先级参数无效两条。持久化与这些告警的根因仍待核实。仅验证单路输出，课程三态指示待集成验收。

## 本地归档

原件 `.local/experiments/027_led_serial/`，备份 `.local/backups/20261230-led/027_led_serial/`。两份 `sha256sum -c checksums.sha256` 各通过 18/18。串口原件、用户观察及本机路径留在本地。

| 本地文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| 20261230-175814-525.csv | 3005 | `4b60637809471684d9aa12485eda471375b896843b49003994b9d30fce6766e6` |
| 20261230-175814-525.events.csv | 1318 | `82e5a6abd34787b53e99c2e4fcdaff2877beef18edc810031fd3cd088100af2f` |
| 20261230-175814-525.json | 327 | `77fa96dae9daf995e700bed49d72dbd5963c62cff8f87a18aa02941e3176a0fd` |
| 20261230-175814-525.observation.json | 158 | `3f3c5d18c1d68393c8c67f33dea072f7078b039d8424303420a66c0318748750` |
| 20261230-175814-525.raw | 5913 | `0b3cb63b47bac1679444add95e59224dcd469d3874474ab096cf95e44b362a08` |
| capture-command.txt | 8791 | `8d307854ed9409392ba2878de052e3d60bfd378773de3ee55d189f188fc4d663` |
| capture-invocation.txt | 230 | `f29695c5947eadbeae2f9ba7df850a802d9cf0968b72c3ec2787f7ac095949a1` |
| checksums.sha256 | 1714 | `c6405480cb6b3deed6dedfdf0f8291942b9b1c92d039312a3749a44ec3612985` |
| initial-state.txt | 1537 | `d5bff2569f41c9ecf4aad24b0ce7d4cdf5f29982e3cc4ec633b895ca6d7aa25e` |
| observation/20261230-180037-332.csv | 1079 | `5ff2c75014a8978efa6288d027b45c40cde1a98027fd469b5f8e749df32d2e40` |
| observation/20261230-180037-332.events.csv | 1001 | `5775857347218a56f08cfba5c27439e9d4c4918f4feac6e06b73e4a6b6f70cc7` |
| observation/20261230-180037-332.json | 327 | `ea1ad6971540e926c32f2c4b3e501c9a84b13bd5fb1bb4608c5d020fcacb80b4` |
| observation/20261230-180037-332.observation.json | 121 | `ba0ffec75914acf917610915097c629b199397b53b94de7abda97527ec19d4e5` |
| observation/20261230-180037-332.raw | 1148 | `d781ab20e17cef9427f5a076d6b9405cd1184eb096d9a27e6385562337ce7f62` |
| observation/capture-command.txt | 8031 | `94342783f5822bea44e709bd6319e6e41579b61c11117379313f10ab10743d5b` |
| observation/capture-invocation.txt | 242 | `c230c55f772715ac4f5ed5858850c6238dc09c82b3c2db08c977dcf93ef802bf` |
| observation/verification.txt | 455 | `d1bba98acfbf42853f4861cd0a960ca8b7b4ddb95d479b8a96c0bd07ef3b4a02` |
| verification.txt | 635 | `72226f5aad34ed672140a03973f666c4559ae16949c4c82f7a1f49dbee7b86f3` |
| verify.py | 3687 | `80f71d641c7df66152c1b22be3e717bffbc409f5026e230981dd3712f005c770` |
