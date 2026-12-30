# 实验 039 · SF-D3-GPIO-01 空引脚串口启动验证

2026-12-30（UTC+8），HH-D01（WS63，标称 Flash 4 MB）。D3 工作树 `feat/fsr-load-sensing`，HEAD `a47dc781d709e77fd6d04ed703dbcdc5166d4c02`，与本地远端跟踪分支一致，操作前工作树和暂存区干净。WSL2、ohos-build 1.0.0、RISC-V GCC 7.3.0 ver105.010、nearlink_dk_3863、liteos_m、sdkv102 1.10.102、ws63-liteos-app。[038](../038_fsr_gpio_flash/EXPERIMENT.md) 下载成功后按 D-030 验证两次启动、GPIO10 内部上拉配置和连续采样。按用户此前说明和本次提示，板上仅接 USB，FSR 待接。接线和电压未独立测量。

## 方法

- [037 产品包](../037_fsr_gpio_build/artifacts.sha256) `ws63-liteos-app_load_only.fwpkg`，1,379,220 B，SHA-256 `1278b657784e58b78271c20114083e421cc247b14bf1061ddef235ceb68a8830`。采集程序为 [fsr_gpio.c](../../../src/platform/ws63v102/starflash_fsr_gpio/fsr_gpio.c)，应用标识 `SF-D3-GPIO-01 FSR_DIGITAL`。
- 退出 BurnTool 后用 Windows PowerShell 5.1.26100.10248、`System.IO.Ports.SerialPort` 只读采集 CH340K COM6，115200 8N1，无流控，DTR/RTS 关闭，读取超时 250 ms，接收缓冲区 65536 B。D3 根执行 `powershell.exe -STA -NoProfile -NonInteractive -Command`，参数 `& ([scriptblock]::Create([IO.File]::ReadAllText("<capture-command.txt 的 Windows 路径>")))`，输出重定向到同目录 `capture.log`。按提示每轮短按 RST 一次，收到调试 UART 启动行后观察 16 秒。脚本退出码 0，finally 释放 COM6。
- 22:32:32.794–22:33:10.411，共 37,617 ms。执行 `python3 .local/experiments/039_fsr_gpio_serial/verify.py`，结果存入同目录 `verification.txt`。核对 109 个接收块的连续偏移和 9,669 B 原始数据。以 `boot.` 至相应 `round_end` 截取两轮，排除首轮前 1 条及轮间 3 条状态报告。

## 两轮结果

| 轮次 | boot. 行号 | 主机收到调试 UART 启动行 | 配置行 | 板端首条稳定报告 | 板端末条报告 | 报告数 |
| --- | ---: | --- | ---: | --- | --- | ---: |
| 1 | 2 | 22:32:34.974 | 49 | poll=3，226 ms | poll=753，15226 ms | 16 |
| 2 | 83 | 22:32:54.386 | 130 | poll=3，226 ms | poll=753，15226 ms | 16 |

- 两轮均进入调度器，出现 `GPIO10 pull=UP active=0 poll_ms=10 min_samples=3 confirm_ms=30 max_gap_ms=80`。首次稳定报告 `run_ms=40`，末条 `run_ms=15040`。每轮 1 条 STABLE 和 15 条 STATUS，全部为 `raw=1 edges=0 state=RELEASED gaps=0`。未观察到按压、断档、任务停止、异常重启或模拟版标识。
- 每轮相邻报告均跨 50 次轮询、1000 ms，平均轮询间隔 **20 ms**（50 Hz）。`poll_ms=10` 是请求休眠时长。报告所带 `gap` 值有 13、19、20 ms，仅反映打印时的最近一次间隔。按压响应和释放延迟需接入裸片后实测。
- 每轮均有 1 条 SYS INFO，drop/all 为 0/0。[Q-013](../../DECISIONS_AND_OPEN_QUESTIONS.md) 仍在。早期 Flash Init Fail 0x80001341 后 SSB Flash Init Succ，IRQ 53、46 各一次 0x2000904，LittleFS 错误 6 条，thread[11] func null 1 条，优先级 parameter invalid 2 条。未见本应用的任务创建失败或默认优先级回退提示。告警根因仍待查。

两轮空引脚启动及高电平基线通过。断线也可读高，`RELEASED` 无法证明传感器在位。真实手按、ADC 标定和 RTOS 六态接入待验证。下一步见[手按计划](../../D3_FSR_PLAN.md)。

## 私有归档

D3 工作树 `.local/experiments/039_fsr_gpio_serial/` 保存脚本、原始串口、时间、事件、配置及核验结果，主工作树 `.local/backups/20261230-fsr-gpio/039_fsr_gpio_serial/` 保存备份。两处各 8/8 校验通过。

| 文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| 20261230-223232-770.csv | 5357 | 3aad24e32e3ac686e52f6bbbced51a367437336c2094a83ff7ecf8e6607f8171 |
| 20261230-223232-770.events.csv | 412 | 5f92f16c1ace65e0d2ec576a8b5a321af68e0893488fa283c390bdc7d7040d20 |
| 20261230-223232-770.json | 327 | c680c16187f7203ea812d76124b49bc308c376ca9cd637c66acf8894b9dbc40a |
| 20261230-223232-770.raw | 9669 | 60f908ba659d1e10aef5115348719d2e4a65dcd08be6b75fbd4770ee99ca3629 |
| capture.log | 147 | 2af9a2903cea3f61bbc2c5c809a7da3c637981672e7e65a6c46eebaf241da5e4 |
