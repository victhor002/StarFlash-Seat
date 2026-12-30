# 实验 034 · HH-D01 单次手动下载 SF-D2-01

2026-12-30，时间为 UTC+8。将 [033 产物](../033_seat_build/EXPERIMENT.md)写入此前运行 [SF-028-01](../030_buzzer_serial/EXPERIMENT.md) 的同一 HH-D01（WS63，标称 Flash 4 MB）。[D-026](../../DECISIONS_AND_OPEN_QUESTIONS.md) 授权一次手动 normal，成功后单独开展 [035 串口验证](../035_seat_serial/EXPERIMENT.md)。D2 只用板载 GPIO13 USER 和 USB 串口，操作前提示断电拆除 SSL，实际接线无独立核验记录。

## 输入和核查

- `feat/seat-rtos-integration`，HEAD `5d98d9e2370fec16409212360445877f9713c09e`，与本地远端跟踪分支一致，工作树和暂存区干净。033 构建时基于 6505018 的工作区，现核对七份源码及 GN 与 HEAD、归档一致。WSL2、ohos-build 1.0.0、RISC-V GCC 7.3.0 ver105.010、nearlink_dk_3863、liteos_m、sdkv102 1.10.102、ws63-liteos-app。
- 产品包相对 SDK 副本根为 `out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg`。1,384,788 B，头 CRC16 0xE208，SHA-256 `cc84050cfca6d9371b9f946dfacf0e58d6e8160cd2aaae9b2e50462195e6d1a6`。[033 清单](../033_seat_build/artifacts.sha256)与产品路径一致。
- 工作树根执行 `python3 .local/experiments/034_seat_flash/before-burn/preflight.py`。033 原件与私有备份各 74/74，当前输入输出 66/66，副本与 033 归档、028 恢复归档各 9/9。Windows 端核对产品、归档及恢复包大小与哈希 3/3。写入前后运行 `python3 .local/experiments/033_seat_build/verify-package.py`，解析结果与 033 一致。
- Type 0 为 root_loaderboot_sign.bin，加载地址 0、长度 0x7AC0、包内范围字段 0x200000。Type 1 为 ws63-liteos-app-sign.bin，0x230000 起、长度 0x14A600。按 [normal 估算方法](../002_baseline_flash/FLASH_PREPARATION.md#normal-擦除范围的判断依据)向上取整到 4 KiB，应用映射 [0x230000, 0x37B000)，物理 [0x030000, 0x17B000)。两项包无分区表、启动区、NV 和 eFuse 镜像。恢复候选为本地 033 的 previous-028/ 下同路径[产品两项包](../028_buzzer_build/artifacts.sha256)，末端短一个扇区，可能留下 033 尾部，无法恢复个性化 NV。

## 操作和结果

1. Windows BurnTool 5.0.39，EXE 1,854,632 B，SHA-256 `a7c11913a9d14ac5ce113a173afa713d5164099eed1843d35e1d2b328510bd76`。20:38:31 未见 CH340，20:42:50 检出 CH340K COM6，20:53:26 复核唯一端口状态 OK、一个工具进程。20:53:32 窗口显示正确产品路径、COM6、normal。配置芯片 ID 13、921600。要求 Auto burn 关、Auto disconnect 开，界面由操作者核对，窗口采集未独立确认两个选项实值。配置 isErase=1 的枚举含义待核。
2. 用户在 GUI 手动 normal 下载。用 `powershell.exe -STA -NoProfile -NonInteractive -Command` 执行本地 monitor/gui-query.txt，每秒只读查询界面。20:57:46 Connecting，20:57:50 已见 StartBurn，20:57:52 Ready for download。8 个变化帧含重复历史，20:58:21.719 末帧（第 163–197 行）只见一次 StartBurn，Loader 0x7AC0、load loaderboot succeed、三条 secure verify disable!、Flash Init Succ!、All images burn successfully、Disconnect、应用 0x14A600、Execution Successful、update_reset_count 0x1。
3. 工具操作日志仅一条烧写，20:57:49–20:58:21，COM6、产品路径和两项镜像相符，结果成功。主日志新增 20:57:48.956 的 921600 记录及 20:58:51.632 退出记录。未见失败、超时或第二次下载。**D-026 单次写入已使用**。新写入、重试、恢复另行授权，禁止全片擦除、额外 NV 写入及 eFuse 操作。

未独立验签或回读 Flash、Flash ID、板上分区与 NV。工具提示无法证明安全配置或实际擦写范围。Loader 阶段 Flash 成功与 [035](../035_seat_serial/EXPERIMENT.md) 的启动告警分别记录。

## 私有证据

原件位于工作树 `.local/experiments/034_seat_flash/`。before-burn、authorized、monitor、after-burn 四目录与私有备份按各自 checksums.sha256 核验，分别 9、6、2、5 项一致。保留绝对路径、配置、工具日志和只读采集脚本。公开摘要如下。

| 文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| monitor/windows-gui.txt | 5358 | 688d0446f3baabcfc5937aa70149b1a5d54d57152ce1ee3b868453cadf66a07f |
| after-burn/log.txt | 2626 | c04d4ea9efb0218aa682c21841c7b5e744b49d942e96a1dfbf1ecd715d7ecdcb |
| after-burn/optLog_20261230205125.txt | 557 | e7e33b5dae4ee8f3ad1ab86aab708828006eb379c8a1fffe6ef8a44ccd8407eb |
