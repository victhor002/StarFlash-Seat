# 星闪联座基线构建计划

更新时间：2026-12-28
执行状态：仅给出命令和条件，本阶段未执行构建、烧录或清理输出

## 1. 基线目标

基线构建只证明以下链路可以复现：

    sdkv102 配置 -> ws63-liteos-app -> ELF/MAP/BIN/FWPkg -> 串口启动日志

基线不包含座位业务，不接 FSR，不做 NFC 读卡，也不要求两块板同时运行。

正式基线选择 ~/near_link_sdk/device/soc/hisilicon/ws63v100/sdkv102 的 ws63-liteos-app target。OpenHarmony 产品层的 nearlink_dk_3863 构建作为后续应用集成验证，不能用已有 out 文件直接替代 sdkv102 配置证据。

## 2. 已确认的构建元数据

| 项目 | 结论 | 证据位置 |
| --- | --- | --- |
| SDK 根目录 | ~/near_link_sdk | 用户环境和本地目录 |
| SoC 工程目录 | device/soc/hisilicon/ws63v100 | 本地 SDK 目录 |
| 正式 SDK 树 | device/soc/hisilicon/ws63v100/sdkv102 | Phase 1 审计 |
| SDK target | ws63-liteos-app | sdkv102/build/config/target_config/ws63/ws63.json、deveco_config.json |
| target ELF | output/ws63/acore/ws63-liteos-app/ws63-liteos-app.elf | ws63.json |
| target MAP | output/ws63/acore/ws63-liteos-app/ws63-liteos-app.map | ws63.json |
| target FWPkg | output/ws63/fwpkg/ws63-liteos-app/ws63-liteos-app_all.fwpkg | ws63.json |
| 烧录协议 | serial 或 SWD | ws63.json |
| 烧录默认速率 | 921600 | ws63.json 和 deveco_config.json |
| 控制台速率 | 115200 | ws63.json，套件样例 README |
| OpenHarmony 产品 | nearlink_dk_3863，liteos_m | vendor/hihope/nearlink_dk_3863/config.json |

nearlink_dk_3863/config.json 的 third_party_dir 仍使用 sdkv100 风格字段。正式执行前必须通过 args.gn、GN 依赖和编译日志确认实际使用 sdkv102，不能只看产品名。

## 3. 构建命令

以下命令是执行阶段使用的基线命令，本阶段不执行。命令中的路径来自当前实际 SDK。

### 3.1 sdkv102 原生基线

build.py 的使用说明明确支持 -c 清理后构建，target 配置明确为 ws63-liteos-app。

    cd ~/near_link_sdk/device/soc/hisilicon/ws63v100/sdkv102
    python3 build.py -c ws63-liteos-app

执行前确认 cmake、ninja 或 make、Python 解释器和 sdkv102 内置 RISC-V 工具链可用。若要保留现有 sdkv102 输出，先选择独立输出目录或完成输出归档。不得在未确认的情况下直接执行 rm -rf 覆盖用户已有产物。

### 3.2 OpenHarmony 产品层参考命令

套件参考工程使用以下产品层命令：

    cd ~/near_link_sdk
    hb set -p nearlink_dk_3863
    hb build -f

该命令适合产品组件集成验证。执行前必须确认：

- device/soc/hisilicon/ws63v100/BUILD.gn 的 enable_soc_his_sdkv100 选择了 sdkv102 分支。
- 产品组件和业务代码没有从 sdkv100 引入头文件或库。
- out/nearlink_dk_3863/nearlink_dk_3863/args.gn、build.log 和 GN 依赖能够证明实际树。

当前阶段不执行该命令，也不把旧 out/nearlink_dk_3863 产物视为本阶段构建结果。

## 4. 产物核验

构建完成后只接受同时满足以下条件的结果：

1. 输出目录为 sdkv102 output/ws63，或产品层输出明确由 sdkv102 目标生成。
2. 存在 ws63-liteos-app.elf、ws63-liteos-app.map 和 ws63-liteos-app_all.fwpkg。
3. build.log 中包含 target 名称、SDK 版本和没有切换到 sdkv100 的证据。
4. 对固件包计算 SHA-256，并记录文件大小、构建时间、Git 工作区状态和构建命令。
5. 把产物路径和校验值写入 docs/test-results/ 或阶段记录，不把固件包提交到 Git。

建议核验命令如下。它们只读，不代表已经执行：

    cd ~/near_link_sdk/device/soc/hisilicon/ws63v100/sdkv102
    test -f output/ws63/acore/ws63-liteos-app/ws63-liteos-app.elf
    test -f output/ws63/acore/ws63-liteos-app/ws63-liteos-app.map
    test -f output/ws63/fwpkg/ws63-liteos-app/ws63-liteos-app_all.fwpkg
    sha256sum output/ws63/fwpkg/ws63-liteos-app/ws63-liteos-app_all.fwpkg

## 5. 烧录工具和串口

### 5.1 烧录

参考资料中包含 BurnTool_5.0.39 和 WS63 配置文件。sdkv102 target 配置同时声明 serial 和 SWD 协议，默认串口烧录速率 921600。

执行条件如下：

- 确认开发板型号与 ws63 配置一致。
- 确认 BurnTool 的版本、固件包格式和 Windows USB 驱动。
- WSL2 是否能直接访问 USB 串口和烧录设备需要单独确认。没有确认前，烧录在有厂商工具的 Windows 主机上进行。
- 烧录前保存旧固件文件名和 SHA-256，烧录后记录工具日志和板卡序列标识。
- 本阶段不烧录。

### 5.2 串口调试

ws63.json 的 console 配置为 115200，停止位字段为 0，校验字段为 N。套件样例 README 也要求使用 115200。实际串口设备名、数据位和复位行为以板卡手册和工具界面为准。

建议先用只读串口工具观察：

    ls /dev/ttyUSB* /dev/ttyACM* 2>/dev/null

观察内容包括启动标识、SDK 版本、target 名称、异常重启和 SLE/ADC 初始化日志。不要在未确认串口占用关系时同时打开多个串口程序。

## 6. 一次基线构建验证

### 前置检查

1. git status --short 确认项目工作区状态。
2. 保存 sdkv102 目标配置文件和当前产品 config.json。
3. 检查两套 SDK 树的路径，确认构建环境没有混用 include 或 library。
4. 记录 python3 --version、cmake --version、ninja --version 或 make --version。
5. 确认输出归档位置，不直接删除已有 out。

### 执行步骤

1. 在 sdkv102 目录执行 python3 build.py -c ws63-liteos-app。
2. 保存终端输出和 sdkv102 生成的构建日志。
3. 按产物核验表检查 ELF、MAP 和 FWPkg。
4. 暂不烧录，先记录固件包哈希。
5. 经用户确认后再选择一块板进行烧录和串口启动观察。

### 成功判据

- 构建过程完成且 target 为 ws63-liteos-app。
- 产物路径和 SDK 版本能够从日志和文件结构复核。
- 固件包存在且哈希已记录。
- 烧录前后没有修改 SDK 核心源码。

### 失败排查顺序

1. 检查命令是否在 sdkv102 根目录执行。
2. 检查 cmake、构建工具和内置工具链路径。
3. 检查 target 配置和 Kconfig 文件是否属于 sdkv102。
4. 检查输出目录是否有旧版本残留，必要时先归档再清理。
5. 检查产品层是否仍通过 sdkv100 路径拉取组件。
6. 保留完整日志后再决定是否需要调整配置。不要直接复制 sdkv100 头文件或库来绕过错误。

## 7. 基线记录模板

    日期：
    SDK 根目录：
    SDK 树：sdkv102
    target：ws63-liteos-app
    产品配置：
    板卡型号：
    构建命令：
    配置文件和 args.gn：
    ELF：
    MAP：
    FWPkg：
    SHA-256：
    烧录工具和版本：未执行/
    串口设备：
    串口配置：115200，其他参数按实物确认
    串口日志：
    结果：
    未解决问题：

