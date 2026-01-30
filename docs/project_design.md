# 五子棋小游戏 - 项目设计文档

## 1. 系统架构

```mermaid
flowchart TD
    subgraph UI层
        A[MainWindow] --> B[GameBoard Widget]
        A --> C[ControlPanel Widget]
        A --> D[StatusBar]
    end

    subgraph 逻辑层
        E[GameController] --> F[GameLogic]
        F --> G[WinChecker]
        F --> H[AIPlayer]
    end

    subgraph 数据层
        I[BoardState]
        J[GameHistory]
    end

    B --> E
    C --> E
    E --> I
    E --> J
```

## 2. 核心模块说明

| 模块           | 职责                             |
| -------------- | -------------------------------- |
| MainWindow     | 主窗口，负责整体布局和菜单       |
| GameBoard      | 棋盘绘制、鼠标事件处理           |
| ControlPanel   | 游戏控制（开始、悔棋、模式切换） |
| GameController | 游戏流程控制、状态管理           |
| GameLogic      | 落子逻辑、胜负判断               |
| AIPlayer       | AI 对手（简单策略）              |

## 3. 类图

```mermaid
classDiagram
    class MainWindow {
        -GameBoard* board
        -ControlPanel* control
        -GameController* controller
        +setupUI()
        +setupConnections()
    }

    class GameBoard {
        -int boardSize
        -int cellSize
        -QVector~QVector~int~~ boardData
        +paintEvent()
        +mousePressEvent()
        +signal: cellClicked(row, col)
    }

    class GameController {
        -GameLogic* logic
        -AIPlayer* ai
        -GameMode mode
        -Player currentPlayer
        +startGame()
        +makeMove(row, col)
        +undoMove()
        +signal: gameOver(winner)
        +signal: boardUpdated()
    }

    class GameLogic {
        -BoardState state
        +placePiece(row, col, player)
        +checkWin(row, col)
        +isValidMove(row, col)
    }

    class AIPlayer {
        +calculateMove(boardState)
        -evaluatePosition()
    }

    MainWindow --> GameBoard
    MainWindow --> ControlPanel
    MainWindow --> GameController
    GameController --> GameLogic
    GameController --> AIPlayer
```

## 4. 游戏模式

- **人人对战 (PVP)**：两名玩家轮流落子
- **人机对战 (PVE)**：玩家与 AI 对战

## 5. UI/UX 规范

### 5.1 配色方案

| 元素     | 颜色                  |
| -------- | --------------------- |
| 棋盘背景 | #DEB887 (BurlyWood)   |
| 棋盘线条 | #8B4513 (SaddleBrown) |
| 黑棋     | #1a1a1a               |
| 白棋     | #f5f5f5 (带阴影)      |
| 窗口背景 | #f0f0f0               |
| 主按钮   | #4CAF50               |
| 危险按钮 | #f44336               |

### 5.2 尺寸规范

- 棋盘：15×15 格
- 格子大小：40px
- 棋子直径：36px
- 按钮圆角：8px
- 间距：16px

### 5.3 交互反馈

- 鼠标悬停棋盘：显示落子预览
- 落子成功：播放音效提示（可选）
- 游戏结束：弹窗显示胜负结果
- 按钮悬停：颜色加深

## 6. 胜负判断算法

检查最后落子位置的四个方向：

1. 水平方向 (-)
2. 垂直方向 (|)
3. 主对角线 (\)
4. 副对角线 (/)

任一方向连续 5 子即获胜。
