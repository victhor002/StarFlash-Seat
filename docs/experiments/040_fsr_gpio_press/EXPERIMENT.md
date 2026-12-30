# 实验 040 · HH-D01 单片 FSR 手按与释放

2026-12-30（UTC+8）。按 [D-031](../../DECISIONS_AND_OPEN_QUESTIONS.md) 验证裸片能否用 GPIO10 普通内部上拉演示按下、保持和松开。**三轮正常手按和复位后一次独立复验均形成完整按放，最长稳定按下 10.421 s。** 轻压和准备复位期间观察到短暂释放。

## 实物、固件与方法

- HH-D01（WS63，标称 Flash 4 MB），一片长尾两脚 FSR，具体料号待核。按[两线接法](../../D3_FSR_HARDWARE.md)提示拔 USB，裸片两脚分别接 J6-9 GPIO10 和 J6-4 GND，3V3、VIN 留空，接回 USB。操作者点击接好后开始采集。用指腹按桌面上的感应圆片，未独立测量接线、电压、施力大小或物理接触时刻。
- `feat/fsr-load-sensing`，HEAD `4aeea4f07009291d82cd3d6feb58e432bfcf78ed`，与本地远端跟踪分支一致，采集前工作树、暂存区干净。沿用 [037 构建](../037_fsr_gpio_build/EXPERIMENT.md)、[038 下载](../038_fsr_gpio_flash/EXPERIMENT.md) 与 [039 空引脚基线](../039_fsr_gpio_serial/EXPERIMENT.md)。WSL2、ohos-build 1.0.0、RISC-V GCC 7.3.0 ver105.010、nearlink_dk_3863、liteos_m、sdkv102 1.10.102、ws63-liteos-app。复核产品 `out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg`，1,379,220 B，SHA-256 `1278b657784e58b78271c20114083e421cc247b14bf1061ddef235ceb68a8830`。
- D3 工作树根执行 `powershell.exe -STA -NoProfile -NonInteractive -Command`，参数为 `& ([scriptblock]::Create([IO.File]::ReadAllText("<capture-command.txt 的 Windows 路径>")))`，标准输出重定向至同目录 `capture.log`。Windows PowerShell 5.1.26100.10248，CH340K COM6，115200 8N1，无流控，DTR/RTS 关，缓冲区 65536 B，读取超时 250 ms。窗口依次提示松手复位、轻压、三轮按放、点按、按住复位和独立复验。22:45:03.801–22:46:27.844 共 84,043 ms，退出码 0，已释放 COM6。
- 执行 `python3 .local/experiments/040_fsr_gpio_press/verify.py`，结果存入同目录 `verification.txt`。检查 217 个接收块的连续偏移、板端时序和计数。按原始日志第 2、143 行 `boot.` 分段，排除首次复位前输出，用提示事件和接收偏移定位操作窗口。下表时间为各次复位后两个 `STABLE` 事件的板端 `ms`。持续时间取两者之差。主机提示至报告的时间含人手反应，无法据此确定传感器延迟。

## 按放结果

| 轮次 | 启动段 | 按下 ms | 松开 ms | 持续 ms | edges 按下 → 松开 | 原始行 |
| --- | ---: | ---: | ---: | ---: | --- | --- |
| 1 | 1 | 12686 | 16167 | 3481 | 7 → 8 | 79–83 |
| 2 | 1 | 21767 | 25207 | 3440 | 9 → 10 | 90–94 |
| 3 · 长按 | 1 | 30167 | 40588 | 10421 | 11 → 12 | 99–111 |
| 独立复验 | 2 | 12206 | 16647 | 4441 | 2 → 3 | 218–223 |

四个区间内 `raw=0`、`state=PRESSED`，直到松开时 `edges` 才再加 1 并转为 `raw=1 state=RELEASED`。第 3 轮 10 条连续保持报告的 `edges` 都为 11。独立复验后高电平连续时间达 3040 ms。

- 两次启动均见 `SF-D3-GPIO-01 FSR_DIGITAL`、`GPIO10 pull=UP active=0`。首个稳定状态均在第 3 次轮询、板端 226 ms、同值连续 40 ms 时出现。松手复位读高，按住复位读低，第二段至 8186 ms 转回高。此项为 RST 复位，断电冷启动带载待验证。
- 轻压阶段按下后，7226–7306 ms 出现 80 ms 的 RELEASED，8906 ms 再次松开。点按窗口提示一次，实际记录 3 段 PRESSED，分别持续 160、220、340 ms。按住复位的准备阶段又有两段 60 ms 的 RELEASED，原始跳变数从 18 增至 41。没有独立的动作时序或力值参照，无法区分手指动作、接触变化和电平抖动。
- 两段各 75、22 条采样报告，全程 `gaps=0`。请求休眠 10 ms，按 `ms` 和 `poll` 差值计算平均每次约 20 ms，报告行的 `gap` 为 13–21 ms。[采集程序](../../../src/platform/ws63v102/starflash_fsr_gpio/fsr_gpio.c)在变化、断档或约每秒报告，无法还原所有单次采样。第 123、217 行原始值已低、稳定状态仍是 RELEASED，20 ms 后才确认 PRESSED。
- 两次仍见 Q-013 的早期 Flash Init Fail 后 SSB 成功、IRQ 53/46、LittleFS、空任务及优先级参数告警。未见应用停止、意外复位或模拟版标识。高电平亦可表示开路。结论限于数字手按演示，ADC、人体占用和六态业务接入另行取证。

## 私有证据

D3 工作树 `.local/experiments/040_fsr_gpio_press/` 与主工作树 `.local/backups/20261230-fsr-gpio/040_fsr_gpio_press/` 各 8/8 校验通过。两处 `checksums.sha256` 的 SHA-256 均为 `6c9ea8b2d3aa98b1ea10519ca0b235dc41e6a288030db8d88f48b42e5aaba726`。

| 文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| 20261230-224503-781.csv | 10759 | 600e01e53f83d69ef55c15b5e0742c5c6ea37e830b807f323ac68672f5d52d9e |
| 20261230-224503-781.events.csv | 1477 | 98f22eb980e40648105b051f1900529924267eb3cea7098c0df9fea90ae561d7 |
| 20261230-224503-781.json | 327 | d0c0962bc30709ecf5ac7c17cf4d54b3e5089e5a541c335e38986f695a926325 |
| 20261230-224503-781.raw | 18025 | 1b0a173b34b9c011e91416a9f35e87e3d6962a5a086ab1a585c390bc603012fb |
| capture-command.txt | 9423 | 9247db4756dc473236331cb1fa80ac6f51f1b854a8bec80241446c81090f9250 |
| capture.log | 462 | ee6150a10065c29594318e5615a1ae66d8169f6ff933390b1182c794c953bba5 |
| verification.txt | 5251 | bd5fa2e63dfb23cfd17ded0104ccd4b55a848d66f7a65398663b8211e9d52145 |
| verify.py | 3265 | a649f472da91e70b523d292fafa0f4d4371538a9718afe6bfb8da32f57c6d612 |
