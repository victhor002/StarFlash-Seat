# 实验 009 · HH-D01 第二条 SF-007-01 下载记录

2026-12-29 22:08:25–22:08:57（UTC+8），历时 32 秒。Windows BurnTool 5.0.39 在同一会话中记录了第二次下载，**工具报告成功**。[实验 008](../008_scheduler_fix_flash/EXPERIMENT.md)的错误码 14 单独保留。应用运行见[实验 010](../010_scheduler_fix_serial/EXPERIMENT.md)。

## 操作范围与工作区

- 用户明确授权了同一块 HH-D01 一次 `SF-007-01` 完整包 normal 烧录。现场工具日志实际有两条烧写记录。对话中只给出了一次 Connect、一次 RST 的操作指引，未发出第二次写入指令。两条记录相隔 13 秒，日志无法判定第二次由工具还是人工触发，亦无第二次单独授权记录。未将该条结果计为新的授权。禁止全片擦除和 eFuse 操作，后续写入须另行确认。
- `main`，HEAD `446c5274fb84ff39a49e8d97b468c24af9e5a416`。22:10:06 在项目根执行 `git rev-parse HEAD`、`git status --short --branch -uall`、`git diff --cached --stat`。10 个文档和 `baseline.c` 有未暂存修改，002、006、007、008 的记录及 007 清单未跟踪，暂存区为空。此快照为下载后复核，下载前快照见 008。
- HiHope HH-D01，WS63 系列，标称 4 MB Flash。沿用[实验 007](../007_baseline_scheduler_fix/EXPERIMENT.md)的 OpenHarmony 5.1.0.108、`nearlink_dk_3863`、sdkv102 `1.10.102`、LiteOS 208.5.0、`ws63-liteos-app`、ohos-build 1.0.0 和 RISC-V GCC 7.3.0（ver105.010）。本次未重新构建。
- 副本 `near_link_sdk_starflash/` 下的 `out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_all.fwpkg`，1,505,256 字节，SHA-256 为 `ae498657f24a15e3cf26dbe486150ed175ae5f4496ef6fecc87643fbfb66d4e3`。与 008 核对的[007 清单](../007_baseline_scheduler_fix/artifacts.sha256)一致。

## 下载证据及限制

1. Windows 单板 GUI。以 GB18030 解码 `optLog_20261229220019.txt`。前 571 字节与 008 失败后归档逐字节相同，第 19–20 行记录本次起止时间和同一产品路径。第 22–28 行与 008 的 7 项名称及顺序一致，第 29–30 行为 `COM口：COM6` 和 `烧写结果：成功`。主日志 `log.txt` 第 14 行记录 22:08:25.366 的 921600。`config_chip_type_ws63.ini` 中的 ID 13、`config_setting.ini` 中的波特率与 008 一致。
2. 22:09:40 用 `powershell.exe -NoProfile -NonInteractive -Command` 通过 UI Automation 只读提取运行中 BurnTool 的窗口文字。`gui-output.txt` 第 3–6 行为 COM6、normal。第 57 行为第一段等待 ACK 超时。第 59 行再次出现 Loader，第 70 行为 `Flash Init Succ!`，第 111–116 行含 `All images burn successfully`、`Disconnect`、`total size:0x148BC0`、`Execution Successful`。末项大小与 007 签名应用一致。22:10:30 工具关闭，最终两份日志仅追加关闭信息。
3. 下载前后的文件大小、`sha256sum`、操作日志路径、7 项名称和末项大小支持本次包识别。工具回显的 `secure verify disable!` 无法证明签名验证通过。未执行板上 Flash 回读，逐扇区擦写范围、个性化 NV 和恢复能力均未实测。启动结论依据独立串口采集。

## 本地证据

以下相对项目的 `.local/experiments/009_scheduler_fix_flash/`。保留工具原始日志、读取命令与窗口文字，公开摘要省略个人路径及完整工具输出。当前目录与 `closed/` 分别以 `sha256sum -c checksums.sha256` 校验。`closed/` 为退出工具后的完整文件。

| 文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| `initial-review.txt` | 1336 | `9027e2f8f58e22d5f941b90618ea1b0cb94cfb52eae29d3efabe38fdcde1fa4c` |
| `optLog_20261229220019.txt` | 1049 | `25a29ad5a8724931a255002f6af5ceab5556bb8b7ac189d1d54dd1c88997394f` |
| `log.txt` | 1392 | `f1a07f6fdc4508e09e5abe46d4c86a33f6c067271142e88c667639c958933ec6` |
| `gui-query.txt` | 1766 | `e23d79938bac6b0b40c856fe7260df785cc8834712da61e1110750b4f7de9571` |
| `gui-output.txt` | 2246 | `7ba373702d64cfddfb6fb39d64d94b545bdb3741aaf0a2a5345ea0f7726e6e85` |
| `closed/optLog_20261229220019.txt` | 1138 | `94fc91a37c8d4e855b8fb4199cdde1fe01e8affb8670199bc8bf3d45e52f1c42` |
| `closed/log.txt` | 1468 | `77e5cba2c174efc1c86b4bfb95a3d0a7f50d51a8198d618262222aa84719838c` |
