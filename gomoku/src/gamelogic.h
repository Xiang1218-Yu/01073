#ifndef GAMELOGIC_H
#define GAMELOGIC_H

#include "types.h"

namespace Gomoku {

// 前向声明
class GameStateModel;

// 游戏逻辑类 - 纯规则计算，只读不修改
// 所有方法均为静态 const，不维护任何成员变量，不修改任何状态
class GameLogic {
public:
    // ========== 落子验证（只读） ==========
    // 检查是否是有效的落子位置
    static bool isValidMove(const GameStateModel& state, int row, int col);
    
    // 检查是否可以落子（位置有效且为空）
    static bool canPlacePiece(const GameStateModel& state, int row, int col);
    
    // ========== 胜利检查（只读） ==========
    // 检查指定位置是否产生胜利
    static Player checkWin(const GameStateModel& state, int row, int col);
    
    // 检查是否平局
    static bool isDraw(const GameStateModel& state);
    
    // 检查游戏是否结束，返回获胜方或 None
    static Player checkGameEnd(const GameStateModel& state, int row, int col);

private:
    // 检查某方向连续棋子数（只读）
    static int countDirection(const BoardData& board, int row, int col, 
                               int dRow, int dCol, Player player);
};

} // namespace Gomoku

#endif // GAMELOGIC_H
