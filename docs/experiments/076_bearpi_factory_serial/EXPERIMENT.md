# 实验 076 · BearPi-Pico H3863 出厂串口

2026-12-31，UTC+8，WSL2，`feat/seat-sle-dual-board`，HEAD `6fb1ee3bf49b4aba9ed95ea01da8c4fb2394a957`。采集时工作区干净、暂存区空。目的为保留首次开发前的复位输出并确认 COM7。检测端 RevA01 由用户确认从未自行烧录。管理端 HH-D01 保留 069 整插接线。两板各用 Type-C，COM6 仅枚举。

## 方法

Windows PowerShell 5.1.26100.10248。WSL 沙箱内首次枚举因 vsock 失败，经授权调用 Windows。以下为实际命令的脱敏形式，第二条 `$base` 指向本次私有目录的 Windows UNC 路径，完整采集命令见 command.txt。

~~~bash
powershell.exe -NoProfile -NonInteractive -Command '$PSVersionTable.PSVersion.ToString(); [System.IO.Ports.SerialPort]::GetPortNames(); Get-CimInstance Win32_SerialPort | Select-Object DeviceID,Name,Status; Get-PnpDevice -PresentOnly -Class Ports | Select-Object FriendlyName,Status | Format-Table'
powershell.exe -NoProfile -NonInteractive -Command '$base="<本次私有目录>"; & ([scriptblock]::Create([IO.File]::ReadAllText($base+"\capture.txt")))'
~~~

`SerialPort.GetPortNames()` 列出 COM4–7。`Win32_SerialPort` 仅列 COM4、5，`Get-PnpDevice` 两次均见 CH340K COM6 与 CH340 COM7 OK。以 [072](../072_seat_slot_serial/EXPERIMENT.md) 的 COM6 启动和本次 COM7 复位交叉识别。COM6 占用未探测。COM7 打开成功，回读 115200、8N1、Handshake None、DTR/RTS False。弹窗提示只按小熊派 RST 一次并点击确认。通过 `SerialPort.Read` 按字节留存，未发 AT、写板、烧录或擦除。

## 结果

16:51:33.184–16:52:09.499。主机计时 7643–7843 ms 收到 8 块、744 B、22 个换行。21314 ms 确认，续采约 15 s，最终释放串口。按 timing.csv 的墙钟、单调毫秒、起始偏移、字节数核对，偏移连续且累计等于原件长度。接收时间只代表主机读块时间。

- `boot.` 后报 `Flash Init Fail! ret = 0x80001341`。随后 SSB UART 和 Flash 均报成功，Flashboot UART、Malloc 和 Flash 初始化成功，报告无需修复 SR。对照本地 `include/errcode.h:236` 为 `ERRCODE_SFC_FLASH_NOT_SUPPORT`，首阶段 ROM 的具体原因及真实器件 ID 待查。
- 可见 `level[chip]:0x33`、`flashboot version : 1.10.102`、升级初始化成功且无需升级，另有 `secure verify disable!` 和 `flash_encrypt disable.` 字样。末次镜像检查提示后至结束无新增字节。仅记录输出，未测电压或安全配置。
- 通过 COM7 出厂启动链日志采集。应用是否运行、名称、操作系统和应用 SDK 版本、SoC ID、Flash 型号和实容、在板分区、无线初始化及运行行为均无法由该窗口确认。没有取得恢复镜像。下一步见[适配核验](../../D5_SLE_COMPATIBILITY.md#开发环境与恢复)。

## 私有证据

D5 工作树 `.local/experiments/076_bearpi_factory_serial/` 和主工作树 `.local/backups/20261231-seat-sle/076_bearpi_factory_serial/` 分别执行 `sha256sum -c checksums.sha256`，各 6 项通过。console.txt 为采集进程控制台两段输出合并，serial.raw 为原始串口字节。公开仅保留上述摘要。

| 文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| capture.txt | 2493 | d141da3ca5593272d723bc8c48c81d2ed7db79d351c38c366cbbd9a2080e13c4 |
| checksums.sha256 | 467 | 9fcf4095e14dbcb832eadd8e015b1f0abc1d83e8bd66e86148c5c13b1678782d |
| command.txt | 279 | a6625c64d3e8eb7a9b7ea8f392a867db936bf9c2cb78628edd0c9cdd474498f4 |
| console.txt | 456 | ae17971de60cdda88b94c55b4075faa4ff15072921980a56620b3e0ff8bcd3ef |
| manifest.txt | 189 | bb88c7d78b120951714060ee9d5ff336747bd0676351b5eb1e579602c81f5c91 |
| serial.raw | 744 | 03391e745bded45233901423fa5907a8fe8d7945f7b61417ad3df587f807756d |
| timing.csv | 374 | 6b0c3b000238a607d5fafaae724bf72a78ef82de79ad8f14ff7d487075e928a7 |
