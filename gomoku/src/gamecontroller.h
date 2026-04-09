#ifndef GAMECONTROLLER_H
#define GAMECONTROLLER_H

#include <QObject>
#include "types.h"
#include "gamestatemodel.h"
#include "aiplayer.h"

namespace Gomoku {

// 前向声明
class GameLogic;

// 游戏控制器 - 负责事件转发与 UI 协调
// 状态管理：通过 GameStateModel 进行所有状态修改
// 规则验证：通过 GameLogic 进行只读规则检查
class GameController : public QObject {
    Q_OBJECT

public:
    explicit GameController(QObject *parent = nullptr);
    ~GameController();
    
    // 开始新游戏
    void startGame(GameMode mode);
    
    // 落子
    void makeMove(int row, int col);
    
    // 悔棋
    void undoMove();
    
    // 获取当前玩家（委托给 State）
    Player getCurrentPlayer() const { return m_state.getCurrentPlayer(); }
    
    // 获取游戏状态（委托给 State）
    GameState getGameState() const { return m_state.getGameState(); }
    
    // 获取游戏模式（委托给 State）
    GameMode getGameMode() const { return m_state.getGameMode(); }
    
    // 获取棋盘数据（委托给 State）
    const BoardData& getBoardData() const { return m_state.getBoard(); }
    
    // 游戏是否进行中（委托给 State）
    bool isPlaying() const { return m_state.isPlaying(); }

signals:
    // 棋盘更新信号
    void boardUpdated();
    
    // 游戏结束信号
    void gameOver(GameState state);
    
    // 当前玩家变更信号
    void currentPlayerChanged(Player player);
    
    // 游戏开始信号
    void gameStarted();

private slots:
    // AI 落子
    void aiMove();

private:
    // 检查游戏结束，更新状态并发射信号，返回是否已结束
    bool handleGameEnd(int row, int col);
    
    // 游戏状态（唯一状态持有者）
    GameStateModel m_state;
    
    // AI 玩家
    AIPlayer* m_ai;
};

} // namespace Gomoku

#endif // GAMECONTROLLER_H
