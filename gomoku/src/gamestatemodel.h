#ifndef GAMESTATEMODEL_H
#define GAMESTATEMODEL_H

#include "types.h"
#include <QVector>

namespace Gomoku {

// 游戏状态模型 - 唯一状态持有者
// 所有状态修改必须通过此类的方法进行
class GameStateModel {
public:
    GameStateModel();
    
    // ========== 初始化 ==========
    void reset();
    void startGame(GameMode mode);
    
    // ========== 棋盘状态（只读访问） ==========
    const BoardData& getBoard() const { return m_board; }
    Player getPiece(int row, int col) const;
    bool isValidPosition(int row, int col) const;
    bool isEmpty(int row, int col) const;
    
    // ========== 历史记录（只读访问） ==========
    const QVector<Move>& getHistory() const { return m_history; }
    bool hasHistory() const { return !m_history.isEmpty(); }
    
    // ========== 游戏状态（只读访问） ==========
    GameState getGameState() const { return m_gameState; }
    bool isPlaying() const { return m_gameState == GameState::Playing; }
    bool isGameOver() const;
    
    // ========== 当前玩家（只读访问） ==========
    Player getCurrentPlayer() const { return m_currentPlayer; }
    bool isHumanTurn() const { return m_currentPlayer == m_humanPlayer; }
    
    // ========== 游戏模式（只读访问） ==========
    GameMode getGameMode() const { return m_gameMode; }
    bool isPVE() const { return m_gameMode == GameMode::PVE; }
    
    // ========== 人类玩家（只读访问） ==========
    Player getHumanPlayer() const { return m_humanPlayer; }
    
    // ========== 落子计数（只读访问） ==========
    int getMoveCount() const { return m_moveCount; }
    bool isBoardFull() const { return m_moveCount >= BOARD_SIZE * BOARD_SIZE; }
    
    // ========== 状态修改方法（唯一修改入口） ==========
    
    // 执行落子，返回是否成功
    bool placePiece(int row, int col, Player player);
    
    // 执行悔棋，返回被移除的落子记录
    Move undoMove();
    
    // 悔棋指定步数（PVE模式用）
    int undoMoves(int count);
    
    // 切换当前玩家
    void switchPlayer();
    
    // 根据历史记录恢复当前玩家
    void restoreCurrentPlayerFromHistory();
    
    // 设置游戏状态
    void setGameState(GameState state) { m_gameState = state; }
    
    // 设置当前玩家
    void setCurrentPlayer(Player player) { m_currentPlayer = player; }

private:
    // 棋盘状态
    BoardData m_board;
    
    // 历史记录
    QVector<Move> m_history;
    
    // 游戏流程状态
    GameState m_gameState;
    Player m_currentPlayer;
    GameMode m_gameMode;
    Player m_humanPlayer;
    
    // 统计
    int m_moveCount;
};

} // namespace Gomoku

#endif // GAMESTATEMODEL_H
