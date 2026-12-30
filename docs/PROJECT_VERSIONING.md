# StarFlash Seat 项目版本管理规范

> 项目名称：星闪联座（StarFlash Seat）
>
> 项目平台：OpenHarmony + WS63
>
> 开发环境：WSL2 + Ubuntu 22.04
>
> SDK：WS63 sdkv102（SDK_VERSION 为 1.10.102）
>
> 版本管理工具：Git

## 1. 版本管理目标

本项目使用 Git 管理业务源码、项目文档、构建配置、测试代码及开发过程中的重要技术成果。

版本管理遵循以下原则：

1. 所有重要修改均应具有可追溯的提交记录。
2. 不将整个 OpenHarmony SDK 纳入本项目 Git 仓库。
3. 不将大量厂商原始资料、课程教材和第三方工具直接推送到公开仓库。
4. Codex 修改代码前应检查 Git 工作区状态。
5. Codex 完成任务后应提供修改文件清单和变更说明。
6. 重要功能经过编译、测试和人工验收后才能合并到 main。
7. 重要版本必须保留对应的 Git 标签。

## 2. Git 仓库管理范围

Git 仓库根目录：

`~/projects/StarFlash-Seat`

### 2.1 应纳入 Git 管理的文件

- AGENTS.md
- README.md
- .gitignore
- docs/ 下的项目技术文档
- references/INDEX.md
- 自主编写的 C/H 源代码
- BUILD.gn 等项目构建配置
- 测试代码及测试脚本
- 自主编写的辅助工具
- 项目级 Codex 开发规范

### 2.2 默认不纳入 Git 管理的文件

- WS63V102 完整 SDK 源码
- 厂商提供的原始开发资料
- 未经授权的教材、课件和实验手册
- 编译产生的临时文件
- 自动生成的构建产物
- 日志、缓存和临时文件
- 个人账号、密码、Token、密钥
- 不必要的大型二进制文件

### 2.3 SDK 与业务工程的关系

项目源码和 GN 目标在 `~/projects/StarFlash-Seat` 维护。原 SDK 树为 `~/near_link_sdk`，课程产品使用独立副本 `~/near_link_sdk_starflash`。两棵 SDK 树均位于仓库外。应用同步和副本配置见[基线构建步骤](BASELINE_BUILD_PLAN.md)。

## 3. 原始参考资料管理

原始参考资料保存在本地 references 资料库中。

Git 默认只跟踪：

`references/INDEX.md`

不跟踪 references 下的其他原始资料。

索引文件应记录：

- 资料名称
- 资料类型
- 本地相对路径
- 资料用途
- 相关技术主题
- 证据等级
- 是否完成核验

新增参考资料时，应同步更新 INDEX.md。

如果其他开发设备需要复现项目，应提供合法的资料获取方式及环境配置说明，不应依赖公开上传受版权保护的资料。

## 4. 固件及构建产物管理

普通开发过程中生成的固件和编译中间文件不纳入 Git。

重要发布版本应单独归档，并记录：

- 对应 Git 标签
- SDK 版本
- 产品配置
- 编译日期
- 编译参数
- 固件文件名
- SHA-256 校验值
- 烧录及测试结果

正式固件可保存在本地发布归档目录或适当的制品存储中。

不得将未经授权的厂商固件上传至公开仓库。

## 5. 分支管理规范

### main

主分支。

仅保存已经完成基本验证和人工验收的稳定版本。

### feat/*

功能开发分支。

示例：

- feat/adc-pressure-sensor
- feat/sle-communication
- feat/seat-state-machine
- feat/nfc-identification
- feat/oled-display

### fix/*

问题修复分支。

示例：

- fix/adc-sampling-error
- fix/sle-disconnect

### docs/*

文档维护分支。

示例：

- docs/sdk-audit
- docs/project-architecture

初期只使用 main 和必要的功能分支。

项目进入多模块集成阶段后，可以增加 develop 分支。

## 6. Commit 提交规范

提交信息采用：

`<type>: <description>`

推荐类型：

| 类型 | 用途 |
|---|---|
| feat | 新增功能 |
| fix | 修复问题 |
| docs | 文档修改 |
| refactor | 代码重构 |
| test | 测试相关 |
| build | 构建配置 |
| chore | 维护性修改 |

示例：

- docs: initialize project documentation
- docs: add WS63 SDK audit
- feat: add ADC pressure sensing
- feat: implement SLE communication
- fix: correct sensor sampling
- test: add seat detection tests
- build: configure WS63 application target

每次提交应尽量围绕一个明确的修改目标。

避免一次提交包含大量无关修改。

## 7. Codex 开发协作规范

适用于修改工作区的任务。纯问答、进度查询和只读核对按 [AGENTS.md](../AGENTS.md) 查所需信息。每次开始独立变更或切换工作区时执行以下检查，同一任务内根据变化复查。

1. **动手前**，用 `pwd`、`git rev-parse --show-toplevel`、`git status --short --branch` 和 `git rev-parse HEAD` 核对仓库、分支、改动和基线。先看 `git diff --stat` 与 `git diff --cached --stat`，有改动时按路径核对相关差异和未跟踪文件。追溯历史或全面审计时补查 `git log -5 --oneline` 及所需历史。分支选择见第 5、9 节。
2. **修改时**，只处理任务相关文件。保留已有修改、暂存内容和原始资料，发生冲突先请用户决定。未经授权不得修改 SDK 核心、执行破坏性操作或更改 Git 暂存区与历史。调用 SDK 前核对 API 和配置。
3. **收尾时**，复查 `git status --short --branch`、`git diff`、`git diff --cached` 及相关未跟踪文件，执行 `git diff --check`。按第 10 节检查公开内容。报告增删改、目的、验证命令、结果、未验证项和建议提交信息。阶段完成时全面核对源码、配置、文档、实验证据与生成物，说明是否适合提交。可按独立目标分次提交。
4. **提交前**，确认暂存内容与任务一致，人工审查完整暂存差异。按第 10 节执行公开文件检查。暂存、提交和推送分别取得明确授权。

在“项目记录与 Git 状态”中，按实际改动、分支和远端给出用户可直接复制的完整 Git 命令，逐步说明用途。包含具体路径的 `git add --`、暂存差异与公开文件检查、带建议提交信息的 `git commit`、目标明确的 `git push` 和推送后核验。提供命令不代表授权执行，暂存、提交和推送均须用户明确授权。

## 8. 版本标签管理

采用语义化版本号：

`v主版本.次版本.修订版本`

示例：

- v0.1.0：项目基础框架
- v0.2.0：ADC 感知功能
- v0.3.0：SLE 通信功能
- v0.5.0：多节点协同
- v1.0.0：课程大作业稳定版本
- v2.0.0：嵌入式竞赛版本
- v3.0.0：本科毕业设计最终版本

上述版本仅为规划示例，实际版本号以功能完成情况为准。

发布标签时使用：

`git tag -a v1.0.0 -m "StarFlash Seat course project release"`

重要标签应推送至远程仓库。

## 9. 日常开发流程

每次开发遵循：

1. 检查 Git 状态。
2. 创建或切换到对应功能分支。
3. 让 Codex 执行明确的开发任务。
4. 检查代码修改。
5. 执行编译和测试。
6. 人工验收。
7. 提交 Commit。
8. 合并到 main。
9. 必要时创建版本标签。

## 10. 安全与备份

- 不提交密码、Token、SSH 私钥及其他敏感信息。
- 本项目按 GitHub Public 管理。每次核查实际跟踪文件、暂存内容与日志，特别留意本机路径、个人标识、卡号、网络凭据、原始资料与固件。
- 原始日志、固件包和个人备份由忽略规则排除。已跟踪文件仍需核对索引及历史。
- 公开上传厂商 SDK 和课程资料前须取得相应授权。
- 重要版本保留本地和远程备份。
- 不把 Git 当作固件制品存储系统。
- 定期检查仓库中是否存在误提交的大型文件和敏感文件。

### 实验公开流程

1. 在 `.local/experiments/<编号>_<名称>/` 保存原始日志、实际绝对路径和原始清单，另做私有备份。公开记录放在同编号的 `docs/experiments/` 子目录。
2. 优先发布摘要。需要逐行证据时，从原件生成 `*.public.txt`。主目录用 `~`，项目和 SDK 文件使用相对路径并写明基准。移除账号、凭据、姓名、学号、班级、网络名称。卡号、UID、MAC、序列号使用实验内别名，映射留在本地。检查截图、文件名及照片元数据。
3. 保留真实命令参数的含义、版本、警告、错误码、时间间隔及测量结果。记录原件和副本各自大小、SHA-256、替换范围及行号变化。逐行复核后再发布。
4. 从仓库根运行 `python3 tools/check_public_files.py` 检查工作区。用 `git add -- <具体路径>` 或 `git add -p` 选择改动，复核 `git diff --cached`、`git diff --cached --check` 和 `python3 tools/check_public_files.py --staged`。后者检查整个索引，包含已跟踪的旧文件。规则仅检查常见模式，仍需人工审查。提交和推送分别取得授权。
5. 若秘密已公开，先撤销或轮换，再评估历史、分支、标签与外部副本。历史重写、强制推送需单独授权。

---

**本规范是 StarFlash Seat 项目的基础版本管理约定。**

后续如有必要，应通过 Git 提交记录对规范进行修订。
