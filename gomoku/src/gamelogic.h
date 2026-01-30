#ifndef GAMELOGIC_H
#define GAMELOGIC_H

#include <QObject>
#include "types.h"

namespace Gomoku {

class GameLogic : public QObject {
    Q_OBJECT

public:
    explicit GameLogic(QObject *parent = nullptr);
    
    // 重置棋盘
    void reset();
    
    // 落子
    bool placePiece(int row, int col, Player player);
    
    // 检查是否有效落子位置
    bool isValidMove(int row, int col) const;
    
    // 检查胜利（返回获胜玩家，None 表示未结束）
    Player checkWin(int row, int col) const;
    
    // 检查是否平局
    bool isDraw() const;
    
    // 获取棋盘数据
    const BoardData& getBoardData() const { return m_board; }
    
    // 获取指定位置的棋子
    Player getPiece(int row, int col) const;
    
    // 悔棋
    bool undoMove();
    
    // 获取历史记录
    const QVector<Move>& getHistory() const { return m_history; }

private:
    // 检查某方向是否连成五子
    int countDirection(int row, int col, int dRow, int dCol, Player player) const;
    
    BoardData m_board;
    QVector<Move> m_history;
    int m_moveCount;
};

} // namespace Gomoku

#endif // GAMELOGIC_H
