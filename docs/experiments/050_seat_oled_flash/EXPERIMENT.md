# 实验 050 · HH-D01 单次 normal 下载 D4.1 业务显示固件

2026-12-31（UTC+8），HH-D01、WS63、标称 Flash 4 MB，USB-SERIAL CH340K（COM6），WSL2、Windows PowerShell 5.1.26100.10248。feat/seat-oled-display，HEAD 0ff66aa40a1b7ce33ff26369dc3ca66288fbc051。固件 [049](../049_seat_oled_build/EXPERIMENT.md) 由 57c0473 构建，nearlink_dk_3863、liteos_m、sdkv102 1.10.102、ws63-liteos-app，ohos-build 1.0.0、RISC-V GCC 7.3.0 ver105.010。real_oled 版 SF-D4-OLED-01 FSR，产品 out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg，1391572 B，SHA-256 53591033ac77438f88ccbe7560f5a503fbd76634bef8d801baee64684e512ca9。

## 准备与实际操作

[D-038](../../DECISIONS_AND_OPEN_QUESTIONS.md) 生效。写入前工作树与暂存区干净。按[烧录准备](../002_baseline_flash/FLASH_PREPARATION.md)和 049 清单核对 92 项输入输出、12 件源码与 HEAD、产品和留档九项、两套 112 项私有证据及 previous-043 九项恢复材料。重跑 049 包解析与归档一致。Flash 标称容量依据 HH-D01 V03，板载 Flash ID 和分区未独立读取。

Windows 仅一个 CH340K，COM6 状态 OK。当前工具 BurnTool 5.0.39，EXE 1854632 B，SHA-256 a7c11913a9d14ac5ce113a173afa713d5164099eed1843d35e1d2b328510bd76。启动前核对默认芯片 ID 13（WS63）、921600、Windows 侧产品包长度和 SHA-256，确认无同名工具进程。COM6 以 115200、8N1、无流控、DTR/RTS 关闭静听 3 s，读到三条 SF-D3-REAL-01 FSR 管理摘要后释放端口。

按 WS63V100 BurnTool 工具使用指南第 1.3 节表 1-1 使用 CLI，显式指定 -erasemode:0（normal）。以 PowerShell Start-Process 从厂商工具目录启动一次，脚本用独占创建的标记防止重复启动。下列为实际参数摘要，包路径已替换为占位符，未设置自动复位或循环烧写。

~~~text
BurnTool.exe -com:6 -bin:<049产品两项包的Windows绝对路径> -signalbaud:921600 -erasemode:0 -timeout:180000 -console
~~~

D4 根使用 python3 -u 执行私有 before/preflight.py、postflight.py。powershell.exe -NoProfile -NonInteractive -Command 通过 ReadAllText 和 ScriptBlock 加载 burn-once.txt，后续 check-once.txt 只用于恢复工具配置和读取串口。单次写入参数与结果如下。

- 13:34:11 启动，控制台提示复位。optLog 记录 13:34:33–13:35:01，COM6、两项、成功。Loader 长度 0x7AC0，应用 0x14C080。控制台依次见 load loaderboot succeed、Flash Init Succ!、Ready for download、100%、All images burn successfully、Execution Successful。出现三条 secure verify disable!。主日志 13:34:33.101 记录 921600，13:35:02.259 记录 ret: 0。PowerShell 的子进程退出码字段为空，optLog 的文件路径字段为空，实际路径及哈希由调用脚本留存。
- 仅加载 root_loaderboot_sign.bin 并写入 ws63-liteos-app-sign.bin。按 049 的包内地址和 4 KiB 对齐估算，映射覆盖 [0x230000, 0x37D000)，物理 [0x030000, 0x17D000)，位于应用分区内。两项包不含启动区、根参数、NV、eFuse 写入镜像。未回读 Flash 或测量实际擦除扇区。
- 初次 postflight 的默认配置一致性检查失败。CLI 运行期间 config_chip_type.ini 从 ID 13 变为 3（5GRedCap）。保存前后两份，按差异复核，WS63 专用配置和波特率文件一致。退出后确认进程已结束且文件仍匹配该次变更哈希，按备份恢复 ID 13，SHA-256 与执行前一致。未重复烧录。后续使用 CLI 前后均须核对默认芯片。启动证据见 [051](../051_seat_oled_serial/EXPERIMENT.md)。

## 本地证据

D4 工作树 .local/experiments/050_seat_oled_flash/ 与主工作树 .local/backups/20261231-seat-oled/050_seat_oled_flash/ 各通过 sha256sum -c checksums.sha256 校验 30/30。绝对路径及完整清单见 manifest.txt，执行命令见 commands.txt。

| 相对路径 | 字节 | SHA-256 |
| --- | ---: | --- |
| before/board.raw | 978 | e8a81472b6b7a74cb91fd5179ec456db4811b2ce2b9e0e8e63a4929fb5c43b75 |
| burn-once.txt | 3206 | 6b982e13aeec048f38a3d256d58db0f01e02be448a36fb2b9ad3f9a38dd2c143 |
| execution.txt | 649 | 081abf18823a6e59a7816b7c8c9cbc6d832358736cd29834e0577cff1a4da03e |
| burn-stdout.txt | 29191 | ce0692f76af928fe0787eca97416132b79598dc5fef574390f3f44d0aa549a97 |
| burn-stderr.txt | 0 | e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855 |
| after/log.txt | 3205 | a2db54677cc9360a60a543d6c08a5d73402c4dc3e4dae2644cd553332cc89f9f |
| after/optLog_20261231133411.txt | 230 | 8a42fa5aecb8b7c6fe3e1a9ed45f49ab6c7004fc30dfd7e13097d781d9ab560e |
| before/config_chip_type.ini | 34 | 44c69b5767d1ca3db8d8542ae718e362c452066dff902fca0dd21482a16887d7 |
| after/config_chip_type.ini | 33 | ad5426b1b2f685d915325835bc5a4e983ad55fb0510318fd61e1f0778b97f885 |
| after-check.txt | 226 | be0ba973357560c69cbee8b9fa4015e78920a8cb256ff8385c8a6c6b623d022c |
| checksums.sha256 | 2589 | e0f16f7cf883852091c6f846ea8fef0da8b215921c7478eb57bc450edac80b6a |
