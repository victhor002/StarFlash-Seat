# 星闪联座：Codex 项目上下文包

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
