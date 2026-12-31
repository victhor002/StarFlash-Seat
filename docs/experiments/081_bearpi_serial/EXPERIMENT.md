# 实验 081 · 小熊派首次自定义启动异常

2026-12-31，UTC+8。`feat/seat-sle-dual-board`，HEAD `0e3f327370ec25c2c1d2cba710caded887a22d71`，079 文档修改中，暂存区空。BearPi-Pico H3863 RevA01 独立 USB，WS63 / evb，sdkv102 1.10.102，LiteOS，`ws63-liteos-app`，RISC-V GCC 7.3.0 ver105.010。Windows PowerShell 5.1.26100.10248、WSL2 Python 3.10.12。HH-D01 / COM6 维持 069 整插接线。

**验收失败**　[080 下载](../080_bearpi_flash/EXPERIMENT.md)后验证两轮 RST、启动标识、版本和周期计数。本树 .local/experiments 下 `079_bearpi_preflight/BearPi_COM7_078/BearPi-H3863_078_SF-D5-BEARPI-01_load_only.fwpkg`，1310740 B，SHA-256 `f1062ce351bf5ce84be4eb31bf287cb8d9bd9e274ab76ee4a58f73108bced53c`。COM7 刚打开即反复复位，第一轮用户确认一次 RST 后依然如此，提前结束采集并释放串口，第二轮未执行。已提示用户停止该版本运行。排除 078，应用修正见 [082](../082_bearpi_boot_fix/EXPERIMENT.md)。

## 采集与定位

- 18:24:59.914–18:25:44.443。CH340 COM7 115200、8N1、无流控，DTR/RTS 关闭，只读。计时器 44562 ms，1767 块连续偏移覆盖 227806 B，首末数据 82 / 44262 ms。7167 ms 为按键后窗口确认时刻，此前已有 5 条完整异常 PC。人工复位电气时刻未测。捕获 37 个 boot.、37 条 Load access fault、36 组完整异常寄存器、36 条 Reboot core:2 cause 0x20。相邻完整异常 PC 时间差中位数 1202 ms。SF-D5-BEARPI-01 出现 0 次，启动计数和心跳均未输出。
- 36 组均为 BearPiBoot，mcause=5、mtval=0x5702C014、mepc=0x23E532、ra=0x2510F6，栈内 0x34D9DE。按 [078](../078_bearpi_rebuild/EXPERIMENT.md) ELF 反汇编，bearpi_task 0x34D9DA 调用 system_boot_status_init，后者在 0x2510F2 调用 hal_reboot_get_ulp_aon_no_poweroff_flag。0x23E52E 将 0x5702C000 装入 a5，0x23E532 执行 `lhu a0,20(a5)`。地址吻合 drivers/chips/ws63/include/platform_core.h:43、porting/reboot/reboot_porting.h:53 与 drivers/drivers/hal/reboot/hal_reboot.c:30。故障在打印前，底层地址不可读的具体硬件原因未核实。078 主机桩模拟了这个调用，未覆盖板上访问。
- 早期 0x80001341 共 37 次，后续 Flash Init Succ! 74 次，No need to fix SR! 与 Flashboot 1.10.102 各 37 次。IRQ 53、46 的 LOS_HwiCreate 0x2000904 各 37 次，对应 LiteOS LOS_ERRNO_HWI_ALREADY_CREATED。thread[11] func null 37 次。单独跟踪这些告警。未回读设备存储，异常期间 SDK 自身的存储行为待核。

## 证据

在本次私有目录执行以下脱敏命令，`$base` 对应该目录的 UNC 路径。

~~~bash
powershell.exe -NoProfile -NonInteractive -Command '$base="<实验私有目录>"; [Console]::OutputEncoding=[Text.Encoding]::UTF8; & ([scriptblock]::Create([IO.File]::ReadAllText($base+"\capture.txt")))' > console.txt 2>&1
python3 analyze.py > analysis.txt
~~~

本树 `.local/experiments/081_bearpi_serial/` 和主树 `.local/backups/20261231-seat-sle/081_bearpi_serial/` 两份各校验 11 项通过，共用存储介质。绝对路径和命令见 manifest.txt、commands.txt。

| 文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| serial.raw | 227806 | `f5f85efebb674f0da1baea12006cec87aa3433130b3f7e8d05e0522e706ef22e` |
| timing.csv | 89911 | `ae9688b315343673e5d4e96805fb3db0d51c9c40a1380a60086fe085b7bedba4` |
| console.txt | 488 | `6a9afa21531ecaba64f36dc1e39c72fdcab386ce35e426df0c44b03a078355c8` |
| analysis.txt | 1235 | `233773df749cf13a0d4194bb0b0dfdae8cfa60c390da47e38d5348657816cc14` |
| checksums.sha256 | 845 | `e12ba442fe0db929bd4d80b27e0d8142d6e2ee8bb896ef58b8b7c771faac3a4f` |
