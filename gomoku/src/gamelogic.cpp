#include "gamelogic.h"
#include "gamestatemodel.h"

namespace Gomoku {

bool GameLogic::isValidMove(const GameStateModel& state, int row, int col)
{
    return state.isEmpty(row, col);
}

bool GameLogic::canPlacePiece(const GameStateModel& state, int row, int col)
{
    return isValidMove(state, row, col);
}

int GameLogic::countDirection(const BoardData& board, int row, int col, 
                               int dRow, int dCol, Player player)
{
    int count = 0;
    int r = row + dRow;
    int c = col + dCol;
    
    while (r >= 0 && r < BOARD_SIZE && c >= 0 && c < BOARD_SIZE) {
        if (board[r][c] == player) {
            count++;
            r += dRow;
            c += dCol;
        } else {
            break;
        }
    }
    
    return count;
}

Player GameLogic::checkWin(const GameStateModel& state, int row, int col)
{
    Player player = state.getPiece(row, col);
    if (player == Player::None) {
        return Player::None;
    }
    
    const BoardData& board = state.getBoard();
    
    // 四个方向：水平、垂直、主对角线、副对角线
    const int directions[4][2] = {
        {0, 1},   // 水平
        {1, 0},   // 垂直
        {1, 1},   // 主对角线
        {1, -1}   // 副对角线
    };
    
    for (const auto& dir : directions) {
        int count = 1; // 包含当前棋子
        count += countDirection(board, row, col, dir[0], dir[1], player);
        count += countDirection(board, row, col, -dir[0], -dir[1], player);
        
        if (count >= 5) {
            return player;
        }
    }
    
    return Player::None;
}

bool GameLogic::isDraw(const GameStateModel& state)
{
    return state.isBoardFull();
}

Player GameLogic::checkGameEnd(const GameStateModel& state, int row, int col)
{
    Player winner = checkWin(state, row, col);
    if (winner != Player::None) {
        return winner;
    }
    
    if (isDraw(state)) {
        // 返回特殊值表示平局，使用 None 表示但调用方需要额外检查 isDraw
        return Player::None;
    }
    
    return Player::None;
}

} // namespace Gomoku
