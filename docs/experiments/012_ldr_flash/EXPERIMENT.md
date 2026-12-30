# 实验 012 · HH-D01 下载 SF-011-01

2026-12-30（UTC+8）。目标为同一块 HiHope HH-D01（WS63，厂商标称 4 MB Flash）单次下载[实验 011](../011_ldr_build/EXPERIMENT.md)的独立 LDR 应用。**BurnTool 窗口报告烧录成功，D-019 单次授权已使用。** 14:14:44.451 主日志记录下载速率，14:16:25 已读到完成回显。工具未记录准确完成时刻。应用启动和光照试验见[实验 013](../013_ldr_serial/EXPERIMENT.md)。

## 工作区与输入

- `git rev-parse HEAD`、`git status --short --branch -uall`、`git diff --cached --stat` 显示 `feat/ldr-adc-scan`，HEAD `af8e8cb4c390408516239123da20f696540f2ab6`，建本记录前八份文档有未暂存修改，暂存区为空。实板上次验证版本为 [SF-007-01](../010_scheduler_fix_serial/EXPERIMENT.md)。
- 沿用 011 的 `nearlink_dk_3863`、`ws63-liteos-app`、sdkv102 `1.10.102`、OpenHarmony 5.1.0.108、LiteOS 208.5.0、ohos-build 1.0.0、RISC-V GCC 7.3.0（ver105.010）。本次未重新构建。
- 在项目根运行 `python3 .local/experiments/011_ldr_build/verify-package.py`。工作副本 `near_link_sdk_starflash/` 下 `out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg` 为 1,381,268 字节，SHA-256 `f34a440b7d6af4e4f08209ad4a9eb90d2cef3940b0a3dcc3a84510ddaea8a0f5`。Loader 与应用的载荷和烧录参数匹配 011 全包对应项。

## 现场检查

1. [三线照片与同源供电设计](../../HARDWARE_BUDGET.md)相符。棕线 GND、红线 3V3、橙线 PHO_RES 至 GPIO10。无独立通断和电压实测。要求下载时主控端拔掉三线，仅 USB 接电脑。
2. Windows `powershell.exe -NoProfile -NonInteractive -Command` 运行本地归档的只读查询。`Get-CimInstance` 确认 CH340K（COM6）状态 OK。`Get-Process` 和 `Get-FileHash` 核对运行中的 BurnTool 5.0.39 与 [002 工具](../002_baseline_flash/FLASH_PREPARATION.md)一致，配置文件记录 WS63（ID 13）及 921600。Windows 复算副本及归档 011 包哈希一致，007 恢复包与 011 记录匹配。14:12:07 用 UI Automation 读取窗口，选包完整路径、COM6 和 normal 匹配，未能读出自动选项状态。
3. 用户截图显示进度 0%、按钮 Connect、回显空白、两行均勾选、eFuse 输入为空。截图中 Auto burn 和 Auto disconnect **均勾选**。按海思 `WS63V100 BurnTool工具 使用指南_01.pdf` 表 2-1，须先取消 Auto burn，保留 Auto disconnect。关闭自动烧录后由 Connect 发打断报文，板载 RST 复位，打断成功后手动 Send file 一次。结果截图显示 Auto burn 已关闭，Auto disconnect 勾选。按键次数和时刻无独立记录。

| 截图镜像 | File Index | File Size | Burn Addr | Burn Size | Type |
| --- | ---: | ---: | ---: | ---: | ---: |
| root_loaderboot_sign.bin | 0x74 | 0x7AC0 | 0x0 | 0x200000 | 0 |
| ws63-liteos-app-sign.bin | 0x7B44 | 0x149840 | 0x230000 | 0x149840 | 1 |

[D-019](../../DECISIONS_AND_OPEN_QUESTIONS.md) 仅限一次 normal。Type 0 加载 Loader，Type 1 按 4 KiB 扇区预计覆盖应用映射 `[0x230000, 0x37A000)`，物理 `[0x030000, 0x17A000)`。包中无启动区、NV 和 eFuse 写入镜像。禁止全片擦除、额外 NV 写入、独立 eFuse 操作和任何 eFuse 写入。失败立即停止，重试或按 [007 恢复方案](../011_ldr_build/EXPERIMENT.md) 恢复需另行授权。Flash ID 与早期告警待核实，实际擦写范围未回读。

## 实际结果与限制

1. 使用相同的窗口查询于 14:16:25 读取 BurnTool。`after-burn/gui-output.txt` 第 3–8 行为副本两项包路径、COM6、normal 和 `Connecting...`。第 9–10 行先出现两条 `Load Fail!`，均在第 15 行唯一的 `StartBurn` 之前，具体原因未知。第 12、14 行为两项镜像名。
2. 第 16–23 行回显 `0x7AC0`、`load loaderboot succeed`、跳转 LoaderBoot、三条安全校验关闭提示及 `Flash Init Succ!`。第 27–38 行有 `Ready for download`、`total size:0x149840`、`Execution Successful`、`All images burn successfully`、`Disconnect` 和 `Reset device...`。用户结果截图与窗口回显一致。应用大小与 011 匹配，未独立验签。
3. 主日志相对下载前只新增一条 921600 记录（第 16 行），14:19:14.853 工具关闭。GB18030 解码的 `optLog_20261230140910.txt` 在关闭后仅含软件启停，无逐项结果。现有窗口回显可见一段烧录流程，无法从 optLog 独立核定尝试数。未发现第二段写入证据。复查 `verify-package.py` 输出与下载前逐字节一致。

## 本地证据

原件位于 `.local/experiments/012_ldr_flash/` 的 `before-burn/`、`after-burn/` 和 `closed/`，含 Windows 命令、窗口查询、配置、原始日志和 `checksums.sha256`。公开摘要省略本机路径、个人信息和截图原图。三个目录分别运行 `sha256sum -c checksums.sha256` 核对原件。下表路径以 `before-burn/` 为基准。

| 原件 | 字节 | SHA-256 |
| --- | ---: | --- |
| loaded.png | 80351 | `58f19ca0b5f5777b1f5b59476bbc904d5a6e34de5b8989ab671a0b50717e9f10` |
| optLog_20261230140910.txt | 89 | `bf07689ccddc5e224c440d3c8b80671e97f54ecff32696800a7410db8dce5e28` |
| log.txt | 1468 | `77e5cba2c174efc1c86b4bfb95a3d0a7f50d51a8198d618262222aa84719838c` |
| package-check.txt | 2852 | `938031f78eabfe707ca118db72c2050ff0b16b387c9c9d33cc0ecc97e5923f1f` |
| ../after-burn/result.png | 93148 | `378661670d29225a9858f7170a6cc1f9b3117a9a26300afebe73044e55fb136c` |
| ../after-burn/gui-output.txt | 976 | `4e83955f77b76d7e2cd7520db53d48184aced2eae466e9b2a1251905e4897741` |
| ../after-burn/log.txt | 1585 | `87c79d13c94a7e0e0a2c0f103b992bc9324c4bca90fd50d696f753c65223fc9a` |
| ../closed/log.txt | 1661 | `2c2f518a0331f9a631001f96f25ac56cedefff0e45eb5c62e4bcc09be3165789` |
| ../closed/optLog_20261230140910.txt | 178 | `1d2010049c2ddb41a0d485d60df35731cdb9c450ff34761dae135b3d80849dd5` |
