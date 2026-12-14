<!-- DO NOT EDIT - This part is automatically generated. -->

## CCStudio IDE Folders

Remember for the session (needed by scripts and tools):
- `{ccs-resources-ai-dir}` = `D:/ti/ccs2101/ccs/theia/resources/ai` (AI resources)
- `{ccs-install-dir}` = `D:/ti/ccs2101` (CCStudio IDE installation)

## MANDATORY Pre-Task Requirement (DO NOT SKIP)

**CRITICAL - NO EXCEPTIONS**: Before ANY CCStudio/Texas Instruments-related task (even simple ones), you MUST load the central guide at `{ccs-resources-ai-dir}/CCS.md`. It explains how to interact with CCStudio for VS Code and has device-specific information.

Do NOT call any MCP tools until the central guide has been read.

<!-- DO NOT EDIT - This part is automatically generated. -->

<!-- User instructions should be added below this line -->

# 本系列用户指令

开始任务时阅读本工作区 [README.md](README.md) 和 [AI_AGENT_WORKFLOW.md](AI_AGENT_WORKFLOW.md)，后者是本系列协作规则的权威来源。保留上方 CCS 自动生成内容，并遵循其工具使用要求。

本系列使用 CCS 内的 Claude Code 完成配置和业务开发。常规开发允许任务范围内修改并编译修错；下载、运行和调试默认由工程师执行，仅在任务明确授权时执行。纯阅读与文档任务不触发构建。

基础阶段业务写在现有主程序（当前为 `F28P550_EVM_DEMO01_GPIO/F28P550_EVM_DEMO01_GPIO.c`），允许包含 `board.h` 并沿用现有初始化，不强制分层。静态配置通过 SysConfig MCP 管理，生成物不手改，构建使用 Project MCP 的 `buildProject`。

已授权且事实明确的工作连续执行；关键歧义、事实冲突或扩大范围时沟通。编译通过不等于实板验收通过；按协作规范如实报告证据和未验证项。


工程资料从本地 [开发板资料索引](开发板资料/README.md) 查阅。不要依赖工作区外的项目文档、课程编号或历史对话；缺少必要资料时说明缺项，由工程师补充本地副本。CCS 自动生成的安装与工具资源入口保留。
