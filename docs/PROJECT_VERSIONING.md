# StarFlash Seat 项目版本管理规范

> 项目名称：星闪联座（StarFlash Seat）
>
> 项目平台：OpenHarmony + WS63
>
> 开发环境：WSL2 + Ubuntu 22.04
>
> SDK：WS63 V1.0.2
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

SDK 根目录：

`~/near_link_sdk`

业务项目目录：

`~/projects/StarFlash-Seat`

两者独立管理。

业务源码最终应根据 WS63V102 实际构建机制确定集成位置，不得在尚未确认构建方式前随意迁移或复制 SDK 文件。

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

Codex 开始任务前：

1. 检查当前目录。
2. 检查 Git 分支。
3. 执行 git status。
4. 检查是否存在未提交修改。
5. 不得覆盖用户尚未提交的工作。

Codex 执行任务期间：

1. 只修改当前任务所需文件。
2. 不得擅自修改 SDK 核心源码。
3. 不得删除或覆盖原始参考资料。
4. 不得擅自执行 git reset --hard。
5. 不得擅自执行 git clean。
6. 不得擅自提交或推送代码。
7. 不得将未经核实的 API 当作真实接口。

Codex 完成任务后：

1. 执行 git status。
2. 检查 git diff。
3. 列出修改、新增和删除的文件。
4. 说明修改目的。
5. 说明编译及测试结果。
6. 给出建议的 Commit 信息。

最终提交由项目负责人审核决定。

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
- 远程仓库默认使用 Private。
- 不未经授权公开上传厂商 SDK 和课程资料。
- 重要版本保留本地和远程备份。
- 不把 Git 当作固件制品存储系统。
- 定期检查仓库中是否存在误提交的大型文件和敏感文件。

---

**本规范是 StarFlash Seat 项目的基础版本管理约定。**

后续如有必要，应通过 Git 提交记录对规范进行修订。
