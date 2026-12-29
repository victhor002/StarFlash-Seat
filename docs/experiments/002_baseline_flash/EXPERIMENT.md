# 实验 002 · HH-D01 基线固件烧录

2026-12-29 21:34:30–21:35:12（UTC+8），历时 42 秒。Windows BurnTool 报告[实验 005](../005_clean_baseline/EXPERIMENT.md)的 `SF-005-01` 全包在 HH-D01 上**烧录成功**。随后[实验 006](../006_baseline_serial/EXPERIMENT.md)的两轮串口启动均未通过。

## 工作区与固件

- 21:31:01 留存操作前状态。`main`，HEAD `446c5274fb84ff39a49e8d97b468c24af9e5a416`，暂存区为空。README、决策表、路线图、[烧录准备稿](FLASH_PREPARATION.md)有本阶段未暂存修改。烧录前又更新了硬件清单并新建本记录。
- 沿用 005 构建产物。OpenHarmony 5.1.0.108，sdkv102 `1.10.102`，`nearlink_dk_3863`、`ws63-liteos-app`，ohos-build 1.0.0、GN 2023 (d823fd85)、Ninja 1.12.0、RISC-V GCC 7.3.0（ver105.010）。本次未重新构建。005 签名工具警告 `new failed1.` 的含义仍待核实。
- 以独立工作副本 `near_link_sdk_starflash/` 为基准，文件为 `out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_all.fwpkg`，1,505,192 字节，SHA-256 为 `6a31f46d632b917e5032bbc456162653e60f674df61fc8b52aae8d6579fd7b94`。[产物清单](../005_clean_baseline/artifacts.sha256)
- 从项目根执行 `git status --short --branch -uall`、`git rev-parse HEAD`，用 `sha256sum` 复查固件、工具及截图。运行 `python3 .local/experiments/002_baseline_flash/preflight/verify-package.py`，输出与准备时保存的 `package-check.txt` 一致。包头 CRC16 为 `0x6A24`，7 个镜像参数与最终截图一致。

## 板卡、设置与授权

- 用户插拔确认 HiHope HH-D01（WS63 系列）对应 USB-SERIAL CH340K（COM6）。规格书标称 4 MB Flash。实物 Flash ID 和 PCB 修订未验证。
- 用户确认 BurnTool 5.0.39、WS63。Settings 截图为 921600、8N1、无流控、Package size 1024、Force read time 10 ms。最终主窗口显示 COM6、normal、Auto burn 和 Auto disconnect 均已勾选，7 项全选。工具文件及配置来源见[准备稿](FLASH_PREPARATION.md)。
- 用户确认情况 A，无需备份个人配置或数据，接受演示恢复方案。仅授权此板一次 005 全包 normal 烧录，含 Loader、根参数所在首扇区与分区表、SSB、主备 flashboot、应用和 16 KiB 运行 NV。禁止全片擦除和 eFuse 操作。重烧及恢复写入另行授权。NV 文件为 4 KiB，原有个性化 NV 无法通过演示包恢复。

## 方法与结果

本次采用 Windows GUI。现场操作流程为关闭占用 COM6 的程序，单击 Connect，短按板载 RST，等待自动下载和断开。进入下载模式的复位不计入应用的两次启动验证。

1. 运行工具位于 Windows 本地 `BurnTool_5.0.39/BurnTool/`。该处 `BurnTool.exe` 的 SHA-256 与[准备稿](FLASH_PREPARATION.md)中的工具一致。仓库 `references/` 内同名工具目录只有历史日志。
2. 现场 `optLog_20261229204303.txt` 以 GB18030 解码。第 5 行记录烧写起止时间，第 8–14 行按顺序列出 Loader、根参数、SSB、主 flashboot、备份 flashboot、运行 NV 和签名应用，逐项比对与包头名称一致。第 15–16 行记录 COM6 和“烧写结果：成功”。主日志 `log.txt` 第 11 行记录 21:34:30.415 的 921600，其他日期记录不参与判定。
3. 用户结果截图可见 `Flash Init Succ!`、`All images burn successfully`、`Disconnect`、`total size:0x148B80` 和 `Execution Successful`。可见的 6 个 `total size` 数值依次对应[清单](FLASH_PREPARATION.md#fwpkg-实际检查)中 6 项 Type 1 的 File Size。文件名和完成信息交错显示，工具日志仅给出整包结论。断开后进度栏显示 0%。
4. 操作日志第 6 行的烧写文件字段为空。以下载前后同一产品路径的 SHA-256、两张完整界面图中可见的工作副本目录、文件名、7 行参数及本次日志关联到 005。未做板上 Flash 回读比对，工具未给出每项独立校验值。截图可见 `secure verify disable!` 和 `update_reset_count 0x1`，据此无法判定独立验签、板上安全配置或应用启动情况。

## 本地证据

相对项目的 `.local/experiments/002_baseline_flash/`。保留原始文件，公开摘要省略账号、绝对路径与截图原图。初始截图、Windows 查询及包检查结果见[准备稿](FLASH_PREPARATION.md#证据路径)。

| 本地文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| `before-burn/burntool-ready.png` | 104457 | `14c72613965483eb9bc67d6da9fe7e15a186e2d7ae9a77b90a823cbf270ef48e` |
| `before-burn/initial-state.txt` | 1703 | `b08750144d5bd070f10e8231d83758e48417fc913dccb252a200345b67208685` |
| `after-burn/optLog_20261229204303.txt` | 424 | `62e3152d52200820403596fc73cf7726559709f2e44f2e6695e92315160bec71` |
| `after-burn/log.txt` | 1082 | `77c758891f884274917a5f3bc69be14dd4240766944f728881234c2738e2638d` |
| `after-burn/burntool-success.png` | 122057 | `2c7871c509b2f7a52557f5d02c882d9bc317d8d231b4064bb235ba5961410df3` |
| `after-burn/config_chip_type_ws63.ini` | 32 | `609adc21fb2445fae003e9c46e1f6940a7dd809f0c70f2f6d3b00c02ef0dc238` |
| `after-burn/config_setting.ini` | 95 | `765bf3f8d56fa40ee7db047d6a8ae268bd414194430a8ebbee6327cda3f293be` |

在 `after-burn/` 运行 `sha256sum -c checksums.sha256`，以上 5 份下载后原件均通过校验。`source-paths.txt` 仅在本地记录来源。
