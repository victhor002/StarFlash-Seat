# 实验 010 · SF-007-01 两次复位与串口心跳

2026-12-29 22:10:38–22:11:50（UTC+8）。[实验 009](../009_scheduler_fix_flash/EXPERIMENT.md)下载成功后，分别录制两个复位窗口。两轮各出现一次 `SF-007-01 baseline started` 和从 1 到 6 的连续心跳，未见[实验 006](../006_baseline_serial/EXPERIMENT.md)的读异常及循环重启。**Phase 3.2 的启动标识与心跳验证通过。** 启动日志中的 Flash、IRQ、文件系统和任务告警见下文。

## 硬件、固件和工作区

- HiHope HH-D01，WS63 系列，规格书标称 4 MB Flash。USB-SERIAL CH340K（COM6），Windows PowerShell 5.1.26100.10248，115200、8N1、无流控，DTR 和 RTS 均关闭。两轮均可见 `flashboot version : 1.10.102`。
- [实验 007](../007_baseline_scheduler_fix/EXPERIMENT.md)的 `ws63-liteos-app`，OpenHarmony 5.1.0.108，`nearlink_dk_3863`、sdkv102 `1.10.102`、LiteOS 208.5.0，RISC-V GCC 7.3.0（ver105.010）。工作副本 `near_link_sdk_starflash/` 下的 `out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_all.fwpkg`，1,505,256 字节，SHA-256 为 `ae498657f24a15e3cf26dbe486150ed175ae5f4496ef6fecc87643fbfb66d4e3`。本次仅接收串口数据。
- 22:10:06 记录 `main`，HEAD `446c5274fb84ff39a49e8d97b468c24af9e5a416`。10 个文档和 `baseline.c` 有未暂存修改，002、006、007、008 的记录及 007 清单未跟踪，暂存区为空。009 的工具结果先在本地归档。

## 方法与判据

1. BurnTool 已关闭。运行 `powershell.exe -STA -NoProfile -NonInteractive -Command`，本地 `capture-command.txt` 保存命令体。先确认 COM6 对应 CH340K。两轮分别点击采集窗口的开始按钮，各打开串口 35 秒，提示在前 10 秒短按一次 RST，每轮结束释放端口。采集进程退出码 0。
2. 使用 `System.IO.Ports.SerialPort.Read` 保存原始字节。CSV 对每一接收块记录主机时间、单调计时毫秒、文件偏移和长度。JSON 保存串口配置与起止时间。项目根执行 `python3 .local/experiments/010_scheduler_fix_serial/verify.py`，核对块连续性、时间单调性、总字节数和启动顺序。两轮窗口独立且时间不重叠。
3. 每轮要求一次新启动，标识为 `[StarFlash-Seat] SF-007-01 baseline started`，随后 `[StarFlash-Seat] SF-007-01 heartbeat N` 从 1 开始至少连续 3 条，间隔约 5 秒，无处理器异常或意外重启。用 `boot.`、`APP|dbg uart init ok.`、`cpu 0 entering scheduler` 和启动行依次定位新启动。复位前已在运行的心跳从统计中剔除。行号按 LF 从 1 计，时间取包含该行首字节的接收块，按键实际时刻未单独测量。

## 两轮结果

| 指标 | 第 1 轮 | 第 2 轮 |
| --- | --- | --- |
| 采集区间（UTC+8，毫秒截尾） | 22:10:38.570–22:11:13.583 | 22:11:15.682–22:11:50.690 |
| 单调计时 / 接收块 | 35.011 s / 34 | 35.007 s / 32 |
| 复位前剔除的第 1 行 | `heartbeat 20` | `heartbeat 7` |
| `boot.` 行号 / 相对时间 | 3 / 2228 ms | 2 / 2166 ms |
| 启动标识行号 / 相对时间 | 50 / 3158 ms | 49 / 3101 ms |
| 启动后心跳行号 | 64、65、67、68、70、71 | 63、64、66、67、69、70 |
| 心跳计数 | 1、2、3、4、5、6 | 1、2、3、4、5、6 |
| 启动行到心跳 1 | 5010 ms | 5022 ms |
| 相邻心跳间隔（ms） | 5015、5001、5018、5014、4998 | 4993、5014、5004、5012、5023 |
| 新启动后 `[SYS INFO]` 行数 | 3 | 3 |
| `Load access fault` / 意外重启 | 0 / 0 | 0 / 0 |

两轮共 10 个相邻心跳间隔，范围 4993–5023 ms，均值 5009.2 ms。该数据反映 Windows 接收时序。两轮都未见旧标识、应用的 `task creation failed` 或 `using default task priority`。证据覆盖这两个观察窗口，长期运行及断电冷启动待另测。

## 启动时仍有的错误与限制

两轮下列输出一致，第二轮对应行号比第一轮少 1。

- 第 1 轮第 4 行 `Flash Init Fail! ret = 0x80001341`，第 11、16 行随后出现 `SSB Flash Init Succ!` 和 `Flash Init Succ!`。sdkv102 `include/errcode.h` 第 236 行对应 `ERRCODE_SFC_FLASH_NOT_SUPPORT`，早期启动代码来源与实物 Flash ID 待查。
- 第 30、47 行 IRQ 53、46 的 `LOS_HwiCreate` 均返回 `0x2000904`。`drivers/chips/ws63/include/chip_core_irq.h` 定义 `LOCAL_INTERRUPT0=26`，对应 `UART_0_IRQN`、`BT_BB_BLE_IRQN`。LiteOS `los_hwi.h` 对应该中断已创建，需另查注册来源。
- 第 34–41 行有文件系统初始化失败、`lfs_format` 返回 -28、`lfs_mount` 返回 -84、`thread[11] func null`，并有 3 条持久化文件打开失败。sdkv102 `open_source/littlefs/v2.5.0/lfs.h` 对应 `LFS_ERR_NOSPC` 和 `LFS_ERR_CORRUPT`。目前无法确认持久化可用或实物 Flash 损坏。
- 第 51、52 行均有 `[osal_kthread_set_priority:59]:parameter invalid!`。`kernel/osal/src/liteos/osal_task.c` 第 58–60 行对应空任务句柄。007 的应用入口已检查空句柄，反汇编可见多个模块调用此 API，当前日志无法确定这两条的调用方。两轮均继续打印心跳。

## 本地原件

以下相对项目的 `.local/experiments/010_scheduler_fix_serial/20261229-221037-306/`。保留原始字节，公开记录只摘录启动、心跳、时序和诊断字段，省略设备地址与个人路径。上一级目录有 `capture-command.txt`、`capture-output.txt`、`initial-state.txt`、`verify.py`、`verification.txt`。执行 `sha256sum -c checksums.sha256`，11 项均通过。

| 文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| `reset-1.raw` | 2941 | `275786a8efc5cfce4ca5648ac91eed3389dad7b04c3770f45a4b4b78e564af15` |
| `reset-1.csv` | 1672 | `8d0222cf5d447176c1fbcc405812ffe0a4cd62b25e52c9e95164d1e5c0e3b981` |
| `reset-1.json` | 342 | `ec2a234ccf5a2afd061189496491ec00dac715df7f58c4226a2e067766c2ed1d` |
| `reset-2.raw` | 2862 | `3f89272936f5a2b22017b3786f21fb006f907e312d8174b2b2d893c23bd8cf4f` |
| `reset-2.csv` | 1576 | `39251a61a3aa24f267056615f842200a528dfd9aee16db4b23dd682a79cfe073` |
| `reset-2.json` | 342 | `14aa7c61992a1cf75f8a5057b89bf321690e97bcbe21be552ab784ea6ad16134` |
