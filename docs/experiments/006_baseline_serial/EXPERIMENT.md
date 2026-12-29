# 实验 006 · SF-005-01 串口启动失败

2026-12-29 21:44:22–21:45:37（UTC+8）。[实验 002](../002_baseline_flash/EXPERIMENT.md)下载成功后，分别录制两个复位观察窗口。两轮均反复发生 `Load access fault` 并重启，启动标识与心跳均为 0 条。**运行验收未通过。**

## 环境和方法

- 主控 HiHope HH-D01，WS63 系列，标称 4 MB Flash。Windows PowerShell 5.1.26100.10248，CH340K（COM6），115200、8N1、无流控，DTR 和 RTS 均关闭。只读接收。可读日志中多次出现 `flashboot version : 1.10.102`。
- `main`，HEAD `446c5274fb84ff39a49e8d97b468c24af9e5a416`。采集前 9 个项目文档有未暂存修改，实验 002 的记录未跟踪，暂存区为空。应用源码与 005 一致。
- [实验 005](../005_clean_baseline/EXPERIMENT.md) 的 `ws63-liteos-app`，OpenHarmony 5.1.0.108，sdkv102 `1.10.102`，LiteOS 208.5.0，RISC-V GCC 7.3.0（ver105.010）。工作副本相对路径 `out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_all.fwpkg`，1,505,192 字节，SHA-256 `6a31f46d632b917e5032bbc456162653e60f674df61fc8b52aae8d6579fd7b94`。ELF 和 MAP 重新通过[清单](../005_clean_baseline/artifacts.sha256)校验。本次未构建或写入 Flash。
- 使用 `powershell.exe -STA -NoProfile -NonInteractive -Command`，完整命令体见本地 `capture-command.txt`。两轮各由窗口按钮启动，打开 COM6 后提示短按一次 RST。按键时刻未独立记录，串口已处于循环重启中，无法把全部启动归于手动复位。每轮结束关闭端口。采集进程退出码 0。
- `System.IO.Ports.SerialPort.Read` 按字节保存 `.raw`。`.csv` 逐块记录主机接收时间、单调计时毫秒、原始文件偏移和长度。`.json` 记录设置和起止时间。采集后在仓库根执行 `python3 .local/experiments/006_baseline_serial/verify.py`，两轮时间单调，块偏移连续，累计长度与原件一致。主机接收时间只用于估算间隔。

## 两轮结果

判据为每轮捕获 `[StarFlash-Seat] SF-005-01 baseline started`，随后捕获从 1 起至少 3 条连续心跳，间隔约 5 秒，期间无异常重启。

| 轮次 | 接收区间（UTC+8） | 时长 | 块数 | 启动行 / 心跳 | Load access fault | 完整同类异常段 | 相邻故障接收间隔中位数 |
| --- | --- | ---: | ---: | ---: | ---: | ---: | ---: |
| 1 | 21:44:22.472–21:44:57.486 | 35.014 s | 1228 | 0 / 0 | 25 | 23 | 1440.5 ms |
| 2 | 21:45:02.052–21:45:37.066 | 35.014 s | 1270 | 0 / 0 | 24 | 23 | 1439 ms |

两个原件也没有 `task creation failed` 或 `using default task priority`。以 `APP|dbg uart init ok.` 划分启动段，统计同时包含 `StarFlash` 任务、完整故障特征、前四个返回地址、关键栈值及重启行的段。录制边界和中途截断的片段会造成各计数不同。不可从这些记录测出心跳间隔。

## 定位依据

以原始 LF 分行，从 1 起计。第 1 轮第 18、41–54、85–91、104、108、121 行，第 2 轮第 65、88–101、132–138、151、155、168 行可见同一故障。

1. 任务表中 `StarFlash` 为 `Ready`、优先级 24、入口 `0x36ED62`，与 005 的 `baseline_task` 一致。异常上下文为 `task:osMain`、`phase:Init`、`mcause:0x5`、`mtval:0x0`、`mepc:0xA0C176`。两轮各 23 段符合该特征。
2. 在 005 的 ELF 目录执行 `riscv32-linux-musl-addr2line -f -e ws63-liteos-app.elf 0xa0c176 0xa0d3ac 0xa0d444 0x253a66 0x26018a 0x36ed46 0x2625da 0x254704 0x36ed62`，结合 `riscv32-linux-musl-objdump -d --disassemble=函数名 ws63-liteos-app.elf` 复核。前四个回溯返回地址分别落在 `OsSchedResched`、`OsSchedPreempt`、`LOS_TaskPriSet`、`osal_kthread_set_priority`。栈中另有 `0x36ED46` 和 `0x2625DA`，对应 005 入口调优先级后的返回点和 `app_tasks_init` 调用注册入口后的返回点。
3. 005 MAP 第 82558–82559 行将 `g_mainTask` 定位到 `0xA176CC`，与故障时 `a0` 相符。`OsTaskSwitchCheck` 在 `0xA0C170` 读取 `16(a0)` 到 `a5`，对应 `LosTaskCB.topOfStack`，随后在 `0xA0C176` 执行 `lw a4,0(a5)`。现场 `a5=0`，此次读地址为 0。该处来自 LiteOS 的 `libbase.a`，无独立源码行号。
4. sdkv102 的 `application/ws63/ws63_liteos_application/main.c` 第 619–623 行先调 `app_tasks_init` 再调 `osKernelStart`。005 在这个窗口创建任务并调用 `osal_kthread_set_priority`，经 `kernel/osal/src/liteos/osal_task.c` 第 62 行进入 `LOS_TaskPriSet`。反汇编可见该路径调用 `LOS_Schedule` 并进入抢占调度。异常出现在设置优先级期间，早于任务句柄释放和首条启动打印。

修复方向为按 `application/samples/peripheral/blinky/blinky_demo.c` 第 38–51 行，用成对的 `osal_kthread_lock` 和 `osal_kthread_unlock` 保护任务创建和优先级设置，所有路径均解锁。`OsPreemptable` 检查调度锁，`LOS_TaskUnlock` 在触发调度前还检查 `g_taskScheduled`。[实验 007](../007_baseline_scheduler_fix/EXPERIMENT.md)按此方案构建了 `SF-007-01`，[实验 010](../010_scheduler_fix_serial/EXPERIMENT.md)两轮均未复现该读异常。

## 同期警告

两轮均有 `Flash Init Fail! ret = 0x80001341`，随后可见 `SSB Flash Init Succ!` 和后续启动输出。sdkv102 的 `include/errcode.h` 将此数值定义为 `ERRCODE_SFC_FLASH_NOT_SUPPORT`，早期启动代码来源、实际 Flash ID 和容量仍待核实。另有 IRQ 53 的 `0x2000904`（`LOS_ERRNO_HWI_ALREADY_CREATED`）、`thread[11] func null`、LittleFS 格式化 `-28`、挂载 `-84` 和持久化文件打开失败。未证实它们触发本次调度异常。复测时逐项比对，保留板上数据和原始证据。

## 本地原件

下表相对 `.local/experiments/006_baseline_serial/20261229-214417-451/`。保留原始字节，公开文档仅摘录诊断字段，省略设备标识、个人路径和完整内存转储。上一级目录的 `initial-state.txt`、`capture-command.txt`、`capture-output.txt`、`verify.py`、`verification.txt` 和 `fault-005.txt` 记录工作区、采集命令与输出、计数和地址核验。该目录使用 `sha256sum -c checksums.sha256` 校验。

| 文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| `reset-1.raw` | 198066 | `d3eddf9ad8e4cd87f9a6b8989a7ed0eb523710fa00d06ad934df19dc8395b4b9` |
| `reset-1.csv` | 62665 | `33e917e8825dbb373893b42ff69a092f3de8b52e8a5ea28c669a3ebeeb3cbf3c` |
| `reset-1.json` | 344 | `c870d651bd72892468dc57369119a387f4a01b8aae5cdc52edcbbce9617e42bf` |
| `reset-2.raw` | 198051 | `9889fa706d880035789ad993ec92a8571f16533a1e0c6ed82bc670efdc648370` |
| `reset-2.csv` | 64770 | `fc2e0cca0293adcbfa6faad701aeaef04b29d68aada6f031a55b7240d6c3cc10` |
| `reset-2.json` | 344 | `b913f4065773056790faf8e8fc97c3d6b327488f3cba270321f2d96c57c41cae` |
