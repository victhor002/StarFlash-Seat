# 实验 086 · 小熊派 082 双轮 RST 与连续输出

2026-12-31，UTC+8。`feat/seat-sle-dual-board`，HEAD `0e3f327370ec25c2c1d2cba710caded887a22d71`，079–082 文档及小熊派应用修改中，暂存区空。BearPi-Pico H3863 RevA01 独立 USB，WS63 / evb，sdkv102 1.10.102，LiteOS，`ws63-liteos-app`，RISC-V GCC 7.3.0 ver105.010。Windows PowerShell 5.1.26100.10248、WSL2 Python 3.10.12。HH-D01 / COM6 维持 069 整插接线。

**D5.2 独立启动和周期输出通过。** [085 用户下载](../085_bearpi_fix_flash/EXPERIMENT.md)后采集 [082](../082_bearpi_boot_fix/EXPERIMENT.md) `.local/experiments/082_bearpi_boot_fix/BearPi_COM7_082/BearPi-H3863_082_SF-D5-BEARPI-02_load_only.fwpkg`，1310164 B，SHA-256 `fdd9770f4506c25aea4192185ecce08cb56dfb5bda5bb818a426db3dd86e3c47`。每轮只有一条 `SF-D5-BEARPI-02 start sdk=1.10.102 boot=1`。两次 RST 后 boot 都是 1，未观察到 SRAM 计数跨复位递增。按两次独立启动标识统计复位轮次。未新增持久写入。082 作为小熊派同板应用回退包。

## 方法与结果

18:45:53.908–18:48:42.891，Windows 枚举 CH340 COM7 和 CH340K COM6 正常。仅打开 COM7，只读 115200、8N1、无流控，关闭 DTR/RTS。用户按提示分别短按 RST 并确认。点击后每轮继续采集 65 s。总计 169006 ms、252 块、10940 B，字节偏移连续。时间取包含每行首字节的读取块的 Stopwatch 毫秒值，包含 USB 和主机调度延迟。确认时间与按键电气时刻有差异。结束已释放 COM7。

| 轮次 | boot. / 应用标识 / 人工确认，ms | 观察窗内 seq 和 uptime_s | 标识至末帧 | 帧间隔最小 / 均值 / 最大，ms |
| --- | --- | --- | ---: | --- |
| RST 1 | 14881 / 15667 / 16108 | 1–64 | 64.633 s | 996 / 1009.968 / 1025 |
| RST 2 | 101444 / 102236 / 103996 | 1–66 | 66.662 s | 989 / 1010.185 / 1027 |

- 首次复位前已在运行，收到 seq 33–47。第一轮确认后的 65 s 窗口于 81108 ms 结束，等第二次 RST 时继续收到 65–84。两次复位后合计 84 + 66 = 150 条心跳，逐条 seq 与 uptime_s 相等，均从 1 起连续递增。全程只有两条 boot.，未见额外复位、[081 读异常](../081_bearpi_serial/EXPERIMENT.md)、建任务失败或项目优先级回退提示。每轮窗口内 6 条 SYS INFO 均为 used 104844、free 238568、drop/all 0/0。测试覆盖两轮短时启动，未测长期漂移、掉电保持和 SLE。
- 每轮从 boot. 开始的 744 B 均与 [076 出厂启动](../076_bearpi_factory_serial/EXPERIMENT.md) 逐字节相同。早期 0x80001341 后 SSB 和 Flashboot 均初始化成功，No need to fix SR!，版本 1.10.102。两次 rf cali OK 的 time cost 字段为 21、22，ret 均为 0。仅为平台自报，实物 JEDEC ID、ROM 步进、分区、NV、射频性能及个体校准保留均未独立测量。
- 每轮 IRQ 53 / 46 各一次 LOS_HwiCreate 0x2000904，chip_core_irq.h 对应 UART0 / BT_BB_BLE。按 082 符号 g_app_tasks=0x25428C 和签名镜像逐项解析，thread[11] func null 对应 radar_demo 空入口，main.c:282–286 跳过。每轮另有两次 osal_kthread_set_priority 参数无效，kernel/osal/src/liteos/osal_task.c:56–61 对应空任务指针，调用者未定位。保留 [Q-013](../../DECISIONS_AND_OPEN_QUESTIONS.md) 跟踪。

## 证据和回退

在本次私有目录执行以下脱敏命令，`$base` 对应该目录的 UNC 路径。

~~~bash
powershell.exe -NoProfile -NonInteractive -Command '$base="<实验私有目录>"; [Console]::OutputEncoding=[Text.Encoding]::UTF8; & ([scriptblock]::Create([IO.File]::ReadAllText($base+"\capture.txt")))' > console.txt 2>&1
python3 -u recheck.py > recheck.txt
python3 tasks.py > tasks.txt
python3 analyze.py > analysis.txt
python3 full.py > full.txt
~~~

复算 082 两份各 1324 项及 SDK、两份归档各 39 项产物，项目源码与构建快照一致。HH-D01 [069](../069_seat_slot_rebuild/EXPERIMENT.md) 两份各 109 项、现用 96 项、产物 9 项通过。仅做文件核验，未演练恢复写入。

本树 `.local/experiments/086_bearpi_fix_serial/` 和主树 `.local/backups/20261231-seat-sle/086_bearpi_fix_serial/` 两份各校验 17 项通过，共用存储介质。绝对路径和命令见 manifest.txt、commands.txt。

| 文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| serial.raw | 10940 | `f74420acd25e42983bf841a901afbf511a51e5a3b5bce89050390397659b517b` |
| timing.csv | 12434 | `24b2061a5dc2468345f1b8d6e96db1c3bbcea48533cebe5e6a18c495a5c99f4d` |
| console.txt | 598 | `f90797e8ebd715ffdce2199090b9a3a36fcbc4c9338490827be19aba0aa9d00e` |
| analysis.txt | 1317 | `022bb99760a6032f671eae62bac0242e2c47c094a1afcb64d1bc7893f2ecdd99` |
| full.txt | 110 | `48252e047a56592dd3538f2e8f067b5c1a3c081b584a61b99d910e7c1786632a` |
| tasks.txt | 378 | `5b42e6c1f16c4f4aa906c16570d50986437109787c67c11f9fb6217b29fc58aa` |
| recheck.txt | 1927 | `f8ad0219faad475d5490573d3caf22127b7c56038b3af325b3c9a5b6f820d771` |
| checksums.sha256 | 1294 | `acb48d1a959b5897474254822ccb48d3a6ce2b82bcf6d51cc538398e5f0a72d1` |
