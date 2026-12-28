# 星闪联座：Codex 项目上下文包

## 当前目标：课程作业 V1.0

当前进入 Phase 2 工程落地准备阶段，第一目标是完成本科 OpenHarmony 课程大作业。V1.0 的交付范围是一个管理网关加一个座位检测节点，完成 FSR/ADC 采集、NFC 演示签到、OLED、LED/GPIO、蜂鸣器、WS63 双端 SLE 通信、座位预约与状态管理，并让 ADC、定时器、信号量、消息队列和互斥锁承担明确的业务职责。

本阶段只做技术规格、工程集成、基线构建计划和双板最小验证计划，不修改 SDK 或现有业务源码，不执行完整构建、烧录和采购。正式开发基线选择 ~/near_link_sdk 中的 sdkv102，实际构建前必须排除 sdkv100/sdkv102 混用。

主要规划文件：

- docs/COURSE_PROJECT_SPEC.md：V1.0 技术规格、状态机、协议、验收标准和硬件验证顺序。
- docs/COURSE_IMPLEMENTATION_PLAN.md：sdkv102 工程集成方式、源码目录和实施阶段。
- docs/BASELINE_BUILD_PLAN.md：构建目标、命令、产物、烧录工具和串口记录方法。
- docs/SLE_DUAL_BOARD_TEST_PLAN.md：Central/Server 双板最小验证流程和成功判据。

当前尚未验证的内容包括第二块兼容 WS63 的可用性、FSR 分压和 ADC 输入范围、套件 NFC 驱动、实际板卡引脚、双板 SLE 链路以及 SLE 多连接数量。所有性能数据和功能完成状态都要以真实实验记录为准。

这份资料包用于把 ChatGPT 中关于「星闪联座」的选题讨论，迁移为本地 Codex 可持续读取的项目上下文。它不是原始聊天记录逐字导出，而是将与项目决策、硬件条件、技术路线、预算、风险和阶段规划有关的信息整理成了可维护的项目文档。

## 如何导入到本地 Codex

### 方法 A：放进现有 OpenHarmony 工程（推荐）

1. 解压本压缩包。
2. 将解压后文件夹中的 `AGENTS.md`、`README.md`、`docs/`、`references/` 复制到你准备开发星闪联座的工程根目录。
3. 如果工程根目录已经有 `AGENTS.md`，不要直接覆盖。先合并两份内容，保留原项目已有的构建/开发约束。
4. 使用 Codex CLI 或 Codex IDE，在这个工程根目录打开项目。
5. 将 `docs/CODEX_FIRST_PROMPT.md` 中的提示词粘贴给 Codex。

如果你仍采用「Windows 上的 VS Code 连接 Ubuntu 虚拟机」的开发方式，务必在实际代码所在的 Ubuntu 工作区根目录中放置这些文件，并确认 Codex 运行/读取的是同一个工作区。历史环境线索见 `docs/ENVIRONMENT_NOTES.md`，其中路径和构建报错必须重新核实。
6. 让 Codex 先做只读检查，不要一上来就生成或覆盖源代码。

Codex 会识别项目中的 `AGENTS.md`，并将适用的项目指令作为持久上下文加载。`AGENTS.md` 已要求 Codex 在开始任务前阅读 `docs/` 中的详细文档。

### 方法 B：新建独立项目目录

如果你还没有为星闪联座建立代码工程，可以先把整个文件夹解压到一个固定目录，例如：

```text
D:\OpenHarmony\StarFlash-Seat\
```

然后在该目录中启动 Codex。后续把 OpenHarmony 工程代码放进这个目录，或将这些文档复制到真实工程根目录。

如果你的实际开发环境是 Ubuntu 虚拟机，也可以将目录放到 Ubuntu 工程根目录中，再从 VS Code Remote SSH/Remote-WSL 等你当前使用的方式打开。

## 建议的目录结构

```text
StarFlash-Seat/
├── AGENTS.md
├── README.md
├── docs/
│   ├── PROJECT_CONTEXT.md
│   ├── SESSION_HANDOFF.md
│   ├── ENVIRONMENT_NOTES.md
│   ├── TECHNICAL_PLAN.md
│   ├── HARDWARE_BUDGET.md
│   ├── ROADMAP.md
│   ├── DECISIONS_AND_OPEN_QUESTIONS.md
│   ├── REFERENCE_SOURCES.md
│   └── CODEX_FIRST_PROMPT.md
└── references/
    ├── kit-chip-specs-and-box-list.webp
    ├── kit-overview-and-board-specs.webp
    └── class-topic-selection-table.png
```

后续可以在此基础上增加 `src/`、`tests/`、`docs/test-results/`、`hardware/` 等目录，但应以实际 SDK 工程模板为准，不要提前假设目录结构。

## 如何维护上下文

- 项目目标、硬件数量、预算发生变化：更新 `docs/PROJECT_CONTEXT.md` 和 `docs/HARDWARE_BUDGET.md`。
- 技术架构确定或调整：更新 `docs/TECHNICAL_PLAN.md` 和 `docs/DECISIONS_AND_OPEN_QUESTIONS.md`。
- 阶段完成：更新 `docs/ROADMAP.md`，附实际构建与测试证据。
- 每次 Codex 完成重要工作：要求它总结新增事实、实测结果和未决问题，并更新对应文档。
- 不要把未实测的性能目标写成实验结果。

## 重要边界

这份上下文包基于当前对话、用户上传的三张图片，以及截至 2026-12-23 可查到的官方资料整理。它不能自动带入 ChatGPT 的全部原始消息、隐藏附件或后续对话；它的目的是保存本项目需要的有效上下文。若以后有新的硬件照片、SDK 版本、开发板数量或实验结果，应继续补充到本包中。
