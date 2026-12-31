# 实验 132 · 129 共存包第二次下载记录

2026-12-31，UTC+8，WSL2，feat/seat-sle-dual-board，HEAD 90a5ebb79362dc62f91b859bd7a896231620bb0c，Server 入口、主机测试与文档修改，D5.4 应用、专项测试和记录未跟踪，暂存区空。BearPi-Pico H3863 RevA01，sdkv102 1.10.102，ws63-liteos-app，RISC-V GCC 7.3.0 ver105.010，Python 3.10.12。 小熊派 CH340 COM7，HH-D01 CH340K COM6 保持 109。两板独立 USB，EXB、OLED、SSL 隔离。使用 [129 SF-D5-BEARPI-FSR-SLE-01](../129_bearpi_fsr_sle_build/EXPERIMENT.md)，BearPi_COM7_FSR_SLE_129/BearPi-H3863_129_SF-D5-BEARPI-FSR-SLE-01_load_only.fwpkg，1317844 B，SHA-256 1f73f97b50f7af50d0b5c940b868c521cb80995b7bfaea03e80ead910e38b4c7。 FSR 按 130 断电隔离。

双串口 131 已开始时完整核验发现第二条，按发现顺序补登记。最后一次可见工具窗口仅有一组 StartBurn、Ready for download、All images burn successfully、Execution Successful 和 Disconnect，显示 normal。未单独记录第二次操作前的枚举与排针检查。131 采集在此轮之后。

用户操作 BurnTool 5.0.39，指导单次写入，完整 optLog 同一文件有两次成功，原因及 Auto burn 复选状态未证实。本条 22:20:36–22:21:10，COM7，包名路径、两镜像和成功结果匹配。WS63 / 921600 / normal / 关闭 Auto burn 为指定设置，主日志有 921600。RAM Loader 0x7AC0，应用地址 0x230000、长 0x13A080。按 129 预计物理 [0x030000,0x16B000)，未回读实际扇区。恢复候选 082、092、118。

工作树根运行 130 私有目录 command.txt，Windows PowerShell 5.1.26100.10248 只读核窗口与工具指纹，再在该目录 bash verify.sh 执行 python3 verify.py COM7 加 129 路径和摘要。两编号保留同份工具日志和最后窗口，record.txt 标识对应记录。私有 .local/experiments/132_bearpi_fsr_sle_second_flash 与主树 .local/backups/20261231-seat-sle 同名目录各校验 17 项，清单 1343 B，SHA-256 9899fa91d7b8a60a1f0f16e9eca306f349ed4a331bafdfd12305dd1041399248。
