#ifndef AIPLAYER_H
#define AIPLAYER_H

#include <QObject>
#include <QPoint>
#include "types.h"

namespace Gomoku {

class AIPlayer : public QObject {
    Q_OBJECT

public:
    explicit AIPlayer(QObject *parent = nullptr);
    
    // 计算最佳落子位置
    QPoint calculateMove(const BoardData& board, Player aiPlayer);

private:
    // 评估某个位置的分数
    int evaluatePosition(const BoardData& board, int row, int col, Player player);
    
    // 计算某方向的连子数和开放端数
    void countLine(const BoardData& board, int row, int col, 
                   int dRow, int dCol, Player player,
                   int& count, int& openEnds);
    
    // 根据连子数和开放端计算分数
    int getScore(int count, int openEnds);
    
    // 检查位置是否有效
    bool isValid(int row, int col) const;
};

} // namespace Gomoku

#endif // AIPLAYER_H
