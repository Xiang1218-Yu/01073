#include "gamelogic.h"

namespace Gomoku {

bool GameLogic::isValidMove(const BoardData& board, int row, int col)
{
    if (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE) {
        return false;
    }
    return board[row][col] == Player::None;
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

Player GameLogic::checkWin(const BoardData& board, int row, int col)
{
    Player player = board[row][col];
    if (player == Player::None) {
        return Player::None;
    }
    
    const int directions[4][2] = {
        {0, 1}, {1, 0}, {1, 1}, {1, -1}
    };
    
    for (const auto& dir : directions) {
        int count = 1;
        count += countDirection(board, row, col, dir[0], dir[1], player);
        count += countDirection(board, row, col, -dir[0], -dir[1], player);
        
        if (count >= 5) {
            return player;
        }
    }
    
    return Player::None;
}

bool GameLogic::isBoardFull(int moveCount)
{
    return moveCount >= BOARD_SIZE * BOARD_SIZE;
}

} // namespace Gomoku
