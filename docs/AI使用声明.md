# AI 使用声明

> 项目：2048（cocos-2048）· 程序设计范式 2026 期末项目
> 更新日期：2026-12-21

按课程要求，本项目中使用 AI 辅助开发的部分、对应的文件/模块及对话记录说明如下。

## 1. 使用的 AI 工具

| 工具 | 模型 | 使用方式 |
|---|---|---|
| DeepSeek Harness | DeepSeek-V4.1-Flash / deepseek-flash | 对话式编程助手 |

## 2. 文件 / 模块对应表

| 文件 / 模块 | 负责人 | AI 使用情况 | 说明 |
|---|---|---|---|
| `Classes/Board.h` / `Board.cpp` | Yi_xin | 初版由 AI 生成；`slideLine` 合并算法由本人重写；撤销（`Snapshot` / `history_` / `undo`）在 AI 建议下实现 | 本人已理解 |
| `Classes/SaveSystem.h` / `SaveSystem.cpp` | Yi_xin | AI 生成 | 本人测试并理解 |
| `Classes/HelloWorldScene.h` / `HelloWorldScene.cpp` | Yi_xin | 初版由 AI 生成；撤销、配色、挑战模式、存档时机、结算跳转等在 AI 协助下完成 | 本人已理解 |
| `Classes/AppDelegate.cpp` | Yi_xin | BGM 播放代码、退出崩溃修复在 AI 协助下完成 | 本人已理解 |
| `Classes/SettingsScene.cpp`（彩蛋部分）、`Classes/GameAudio.h`（`playMusic`） | Yi_xin | AI 给出设计与代码，本人实现 | 本人已理解 |
| `docs/规则说明.md`、`docs/RULES-en.md` | Yi_xin | AI 生成初稿，本人修改维护 | |
| `Classes/MainMenuScene.*`、`LeaderboardScene.*`、`ResultScene.*`、`ChallengeSelectScene.*`、`SettingsScene.*`、`Theme.h`、`GameAudio.h` | j0di3 | 组员负责，AI 使用情况由组员本人补充 | |
| `Resources/bgm_v1.mp3`、`bgm_egg.mp3` | Yi_xin | 音频素材由本人收集；彩蛋音频的压缩与音量调整由 AI 脚本完成 | 非代码 |

## 3. 对话记录

- 见 `docs/ai-logs/` 目录。
- 会话时间：2026-11-29 ～ 2026-12-21，共 340 条用户消息。
- 原始记录为 DeepSeek Harness 的会话文件，已导出为 Markdown。

## 4. 理解声明

本人（Yi_xin）已阅读并理解上述由 AI 辅助生成的代码，包括其执行流程、与其他模块的交互以及边界情况的处理；答辩时可结合代码进行解释。
