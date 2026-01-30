# Qt 五子棋小游戏

基于 C++ 和 Qt 6 开发的跨平台五子棋游戏，支持人人对战和人机对战模式。

## How to Run

### 方式一：本地编译（推荐）

#### Windows 一键启动

双击运行 `build_and_run.bat`

脚本会自动完成以下操作：

- 下载并安装 CMake（便携版）
- 下载并安装 MinGW 编译器
- 下载并安装 Qt 6.5.3（从国内镜像）
- 编译项目并启动游戏

首次运行需下载约 800MB 依赖，之后直接编译运行。

#### macOS / Linux 一键启动

```bash
chmod +x build_and_run.sh
./build_and_run.sh
```

脚本会自动完成以下操作：

- macOS：通过 Homebrew 安装 Qt6 和 CMake（使用清华镜像加速）
- Linux：通过系统包管理器安装依赖（支持 Ubuntu/Debian/Fedora/Arch 等）
- 编译项目并启动游戏

### 方式二：Docker 启动

#### macOS / Linux

```bash
chmod +x docker_run.sh
./docker_run.sh
```

注意：

- macOS 需要安装 XQuartz（脚本会自动安装）
- 首次安装 XQuartz 后需要重启电脑
- Linux 需要有 X11 环境

## Services

| 服务   | 说明             | 类型          |
| ------ | ---------------- | ------------- |
| gomoku | 五子棋游戏主程序 | 桌面 GUI 应用 |

## 测试账号

本项目为单机游戏，无需账号登录。

## 题目内容

用 C++ 实现 Qt 五子棋小游戏项目

## 功能特性

- ✅ 15×15 标准棋盘
- ✅ 人人对战模式 (PVP)
- ✅ 人机对战模式 (PVE)
- ✅ 悔棋功能
- ✅ 重新开始
- ✅ 胜负判定与提示
- ✅ 落子预览
- ✅ 美观的 UI 界面
- ✅ 中文界面

## 项目结构

```
.
├── gomoku/                     # 主项目目录
│   ├── CMakeLists.txt          # CMake 构建配置
│   ├── Dockerfile              # Docker 构建文件
│   ├── build/                  # 编译输出目录（自动生成）
│   └── src/                    # 源代码
│       ├── main.cpp            # 程序入口
│       ├── mainwindow.cpp/h    # 主窗口
│       ├── gameboard.cpp/h     # 棋盘绘制
│       ├── gamecontroller.cpp/h # 游戏控制
│       ├── gamelogic.cpp/h     # 游戏逻辑
│       ├── aiplayer.cpp/h      # AI 对手
│       ├── controlpanel.cpp/h  # 控制面板
│       └── types.h             # 类型定义
├── docs/                       # 设计文档
│   └── project_design.md       # 项目设计文档
├── tools/                      # 自动下载的工具（Windows，自动生成）
├── build_and_run.bat           # Windows 一键启动
├── build_and_run.sh            # macOS/Linux 一键启动
├── docker_run.sh               # Docker 启动脚本
├── docker-compose.yml          # Docker Compose 配置
├── .gitignore
└── README.md
```

## 游戏截图

游戏界面包含：

- 左侧：15×15 木纹棋盘
- 右侧：控制面板（游戏模式选择、操作按钮、状态显示）

## 操作说明

1. 选择游戏模式（人人对战 / 人机对战）
2. 点击「开始游戏」
3. 在棋盘上点击落子
4. 先连成五子者获胜

## 技术栈

- C++ 17
- Qt 6
- CMake 3.16+
- Docker (可选)

## 系统要求

- Windows 10/11 (x64)
- macOS 10.15+ (Intel / Apple Silicon)
- Linux (Ubuntu 22.04+, Fedora 38+, Arch 等)
