# 实验 008 · HH-D01 烧录 SF-007-01

2026-12-29 22:07:38–22:08:12（UTC+8）。在发生[初始化异常](../006_baseline_serial/EXPERIMENT.md)的同一块板上下载[实验 007](../007_baseline_scheduler_fix/EXPERIMENT.md)修正版。**BurnTool 报告失败，错误码 14。** 同一工具会话的下一次下载单列为[实验 009](../009_scheduler_fix_flash/EXPERIMENT.md)。

## 工作区与输入

- 22:03:57 记录 `main`，HEAD `446c5274fb84ff39a49e8d97b468c24af9e5a416`。10 个文档和 `baseline.c` 有未暂存修改，002、006、007 三份实验记录和 007 校验清单未跟踪，暂存区为空。项目根执行 `git rev-parse HEAD`、`git status --short --branch -uall`、`git diff --cached --stat`。
- HiHope HH-D01，WS63 系列，标称 4 MB Flash。实物 Flash ID 和 PCB 修订待核实。沿用 007 的 `nearlink_dk_3863`、`ws63-liteos-app`，OpenHarmony 5.1.0.108、sdkv102 `1.10.102`、LiteOS 208.5.0、ohos-build 1.0.0、RISC-V GCC 7.3.0（ver105.010）。本次未重新构建，007 签名工具提示的含义仍待核实。
- 工作副本 `near_link_sdk_starflash/` 下的 `out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_all.fwpkg`，1,505,256 字节，SHA-256 为 `ae498657f24a15e3cf26dbe486150ed175ae5f4496ef6fecc87643fbfb66d4e3`。在副本根用 `sha256sum -c` 核对[007 清单](../007_baseline_scheduler_fix/artifacts.sha256)，通过 7/7。项目根执行 `python3 .local/experiments/007_baseline_scheduler_fix/verify-package.py`，输出与 007 一致，包头 CRC16 为 `0xA79C`。

## 现场检查与授权

1. 用户提供的装包截图显示 `normal`、7 项全选，File Index、File Size、Burn Addr、Burn Size 和 Type 逐项符合[镜像表](../007_baseline_scheduler_fix/EXPERIMENT.md#产物与镜像清单)。末行应用地址 `0x230000`，两个大小均为 `0x148BC0`。截图时 Auto burn 与 Auto disconnect 均关闭，按钮为 Connect，日志框为空，选中 **COM4**。
2. 22:03 用 Windows PowerShell `Get-CimInstance Win32_PnPEntity` 确认 COM4、COM5 均为蓝牙，`USB-SERIAL CH340K (COM6)` 在场且状态 OK，符合此前插拔核验。已提示切换至 **COM6** 后操作。`Get-Item`、`Get-FileHash` 复核 Windows 可见包长及 SHA-256。`Get-Process` 定位 22:00:19 启动的 BurnTool，可执行文件哈希与[5.0.39 工具](../002_baseline_flash/FLASH_PREPARATION.md)一致。`config_chip_type_ws63.ini` 的 ID 为 13（WS63），`config_setting.ini` 为 921600。当前会话操作日志起初只有软件启动信息。
3. 用户明确授权本板一次 007 完整包 normal 烧录。沿用情况 A，跳过个人数据导出，接受根参数所在首扇区、分区表、SSB、主备 flashboot、签名应用和 16 KiB 运行 NV 的覆盖风险。NV 镜像仅 4 KiB。沿用[演示恢复方案](../007_baseline_scheduler_fix/EXPERIMENT.md#复测前的覆盖范围与恢复)，个性化 NV 无法通过演示包恢复。禁止全片擦除和 eFuse 操作，重试或恢复写入需单独授权。

## 实际操作与结果

- Windows BurnTool 5.0.39 单板 GUI，指导操作为切换 COM6，确认 WS63、normal、7 项，勾选 Auto burn 和 Auto disconnect，点一次 Connect，短按板载 RST。工具日志可核对实际端口、速率、文件和写入结果。装包截图早于连接，操作日志未逐项保存复选框状态及按键时刻。
- 用 GB18030 解码 `after-burn/optLog_20261229220019.txt`。第 5–6 行的起止时间、文件路径与本次会话和 007 产品路径吻合，第 8–14 行按序匹配包内 7 项，第 15–16 行为 `COM口：COM6`、`烧写结果：失败，14`。主日志第 13 行记录 22:07:37.794 的 921600。下载后 `sha256sum` 复查文件哈希与 007 一致。
- [009 留存的窗口文字](../009_scheduler_fix_flash/EXPERIMENT.md#本地证据)第 9–57 行可见 Loader 启动、`Flash Init Succ!`、多项完成回显，在 `total size:0x1000` 后出现 `Wait SELoader ACK overtime`。首段未显示整包成功，镜像名和上一项大小交错。无法仅据此判定最后成功写入的扇区或超时根因。此次失败存在部分写入风险。未做回读，也未在两条操作记录之间独立验证启动。

## 本地证据

原件按项目根的 `.local/experiments/008_scheduler_fix_flash/` 归档。公开摘要省略账号、绝对路径及截图原图。`before-burn/` 和 `after-burn/` 分别执行 `sha256sum -c checksums.sha256`，9 份与 5 份原件通过，含 PowerShell 命令、配置、日志和路径记录。

| 文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| `before-burn/burntool-loaded-com4.png` | 104485 | `84a159b22de360c4d90c6fc63d4ec5c9d8193f37dc48821ca098b4a057971dcc` |
| `before-burn/initial-state.txt` | 1405 | `d58cb5f72c2cdb9fa04c7bdfb3a6a049ea3720e33a12349c2b697b0877999094` |
| `before-burn/windows-check.txt` | 610 | `6e1091df0b7b1a184128898bd83f527f29d762a615f056b13c9abae6805dd378` |
| `before-burn/package-check.txt` | 1962 | `2298d49e52a2172ebdbad443071aecae08c7d3ab7ded9db8c7cbb34701cf3c87` |
| `before-burn/optLog_20261229220019.txt` | 89 | `bf07689ccddc5e224c440d3c8b80671e97f54ecff32696800a7410db8dce5e28` |
| `after-burn/optLog_20261229220019.txt` | 571 | `d4c0245c69fa465a079deea2f863ba3154fddba8c5aa125df9decea0af7a1f9f` |
| `after-burn/log.txt` | 1275 | `535e195603a58b9673b895e359a1ec0ab33b2f550b65a97c02ff57b58d6ed37a` |
