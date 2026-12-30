# 实验 029 · HH-D01 单次手动下载 SF-028-01

2026-12-30（UTC+8）。**BurnTool 报告下载成功。D-023 单次授权已使用。**

## 目的与授权

将 [028 独立蜂鸣器应用](../028_buzzer_build/EXPERIMENT.md) 写入当前 HH-D01（WS63，标称 4 MB Flash），此前实板为 SF-025-01。用户确认已断电改线，3V3、GND、GPIO10 → SSL BEEP，GPIO07、GPIO09 空置。[D-023](../../DECISIONS_AND_OPEN_QUESTIONS.md) 仅授权本板本包一次手动 normal。BurnTool 5.0.39、WS63、CH340K COM6、921600，Auto burn 关。用户自行核对界面。禁止全片擦除、额外 NV 写入和 eFuse 操作。失败即停，重试或恢复另取授权。成功后允许另做 030。

- feat/gpio-led，HEAD 9ba7fb87aad1c0b6acaf09a5a6ae2d112202cba2，下载前 11 份文档有修改，023–028 记录及 LED、蜂鸣器源码未跟踪，暂存区为空。WSL2、sdkv102 1.10.102、nearlink_dk_3863、ws63-liteos-app、ohos-build 1.0.0、RISC-V GCC 7.3.0 ver105.010。
- SDK 副本 out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg，1,380,884 字节，SHA-256 4e9ca2cab193b29696ac1da544a9fb564c65f1aead2ad98c41113f1447612bc1，头 CRC16 0xCCE7。
- 加载 root_loaderboot_sign.bin，Type 0，索引 0x74、大小 0x7AC0、地址 0、Burn Size 0x200000。写 ws63-liteos-app-sign.bin，Type 1，索引 0x7B44、大小及 Burn Size 0x1496C0、地址 0x230000。按 4 KiB 估算映射 [0x230000, 0x37A000)、物理 [0x030000, 0x17A000)。沿用启动区，包内无根参数、分区表、SSB、主备 flashboot、NV 或 eFuse 镜像。首选恢复为 028 私有归档 previous-025/ 的 025 两项包。未独立验签，未回读 Flash 或 NV。[分区及恢复依据](../028_buzzer_build/EXPERIMENT.md#下载前核对与恢复)

## 下载前核对

1. 工作树根执行 git status --short --branch -uall、git diff --stat、git diff --cached --stat。用 sha256sum -c 核验 028 原件和备份各 64/64，SDK 与 028 归档各 9/9，025 恢复包所在归档 9/9。核对全部 64 个输入输出。python3 .local/experiments/028_buzzer_build/verify-package.py 返回结果与原始 package-check.txt 一致。
2. 18:26:51 读取 026 使用的 Windows 安装目录。配置芯片 ID 13、BAUD=921600。18:27:01–06 用 powershell.exe -NoProfile -NonInteractive -Command 加载 before-burn/gui-query.txt，核对 028 产品与归档及五版恢复包的长度和哈希，7/7 相符。唯一 CH340K COM6 状态 OK。BurnTool 进程 18:23:13 启动，EXE 为 1,854,632 字节，SHA-256 a7c11913a9d14ac5ce113a173afa713d5164099eed1843d35e1d2b328510bd76。窗口显示 COM6、normal。
3. 同命令加载 monitor/gui-query.txt，只读采集窗口变化。18:28:05 已读取正确产品路径及 COM6、normal。自动选项和镜像勾选由用户自行核对。工具目录配置 isErase=1 的枚举含义未独立确认。
4. 原件 .local/experiments/029_buzzer_flash/，备份 .local/backups/20261230-buzzer/029_buzzer_flash/。before-burn 两份各 13/13 通过，checksums.sha256 为 1,159 字节，SHA-256 9558d7fe12028e3db89a564919ead96de2d4b2143565153c7bed961369a810df。reference-copy/ 为仓库资料副本旧日志，本次以 Windows 安装目录及窗口为准。公开记录仅保留相对路径和脱敏摘要。

## 下载结果

- 现场指导顺序为关闭 Auto burn，开启 Auto disconnect，选择两项包，Connect、短按一次 RST、打断后点一次 Send file。工具主日志在 18:28:25.336 新增一次 921600 记录。18:28:32.321 的窗口首次见 StartBurn，18:28:34.371 已出现 Ready for download。窗口采样时间反映读取时刻，实际按键时刻未知。
- monitor/windows-gui.txt 收到 13 帧变化，文本框按帧重复展示同一段历史。第 222–259 行的末帧（18:29:03.032）含一次 StartBurn、Loader 0x7AC0、load loaderboot succeed、三条 secure verify disable!、Flash Init Succ!、应用 0x1496C0、Execution Successful、All images burn successfully、Disconnect、Reset device 和 update_reset_count 0x1。未见失败、超时或第二次下载。上述安全提示不能确定板上安全配置。Loader 阶段初始化与 Q-013 启动阶段分别核对。
- 监测时七项包大小和哈希保持一致。下载后重跑 028 的 verify-package.py 与归档结果相同。工具主日志 18:29:42.142 记录退出，optLog 只提供启停证据。串口和现场听感见 [030](../030_buzzer_serial/EXPERIMENT.md)。monitor、after-burn、exit 的原件和备份分别通过 2/2、7/7、6/6。after-burn 和 exit 保存了同一只读脚本副本，窗口实际由 monitor 采集。

| 文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| before-burn/checksums.sha256 | 1159 | 9558d7fe12028e3db89a564919ead96de2d4b2143565153c7bed961369a810df |
| before-burn/log.txt | 2240 | da3c1b27ec7dd102b0f410034607ab4300cbe1a97f72e920931a17afd83d8045 |
| before-burn/optLog_20261230182313.txt | 89 | bf07689ccddc5e224c440d3c8b80671e97f54ecff32696800a7410db8dce5e28 |
| before-burn/windows-gui.txt | 891 | 1e2ce4891ac4cfdf21e6f5bfc52575eceb035fc8dc693ba3e0a3755efc2fdd4b |
| monitor/checksums.sha256 | 162 | 64314b629e68983d3e0bfa8bebd22e9e1645bc98859f4d386e6c7dff5d794792 |
| monitor/windows-gui.txt | 5978 | 58be68fbefae30a5cd2e4b8b1640ecc4e0c659e3a934a5ce7cd28d42d25011d5 |
| after-burn/checksums.sha256 | 590 | 4037b1d380413ca543bca4b8173f5ed1b5dfd1a2aaf7d94d2c419151db441d72 |
| after-burn/log.txt | 2357 | 9f75e7ec86101164ac6efa192b051bb1926f456a8ba0a582ba4ace0faf2c6f22 |
| after-burn/optLog_20261230182313.txt | 89 | bf07689ccddc5e224c440d3c8b80671e97f54ecff32696800a7410db8dce5e28 |
| exit/checksums.sha256 | 506 | e60fd65d0e242e2795721147ee99e0b2089779dc278eeb1ac204bd7171ae7cc9 |
| exit/log.txt | 2433 | 72234c759ee1cfe5f73448f2344ad2b68dda7ee9a59fb01c360b528fa0d51780 |
| exit/optLog_20261230182313.txt | 178 | 1d2010049c2ddb41a0d485d60df35731cdb9c450ff34761dae135b3d80849dd5 |
