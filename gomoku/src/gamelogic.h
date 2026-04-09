#ifndef GAMELOGIC_H
#define GAMELOGIC_H

#include "types.h"

namespace Gomoku {

class GameLogic {
public:
    static bool isValidMove(const BoardData& board, int row, int col);
    static Player checkWin(const BoardData& board, int row, int col);
    static bool isBoardFull(int moveCount);

private:
    static int countDirection(const BoardData& board, int row, int col, 
                               int dRow, int dCol, Player player);
};

} // namespace Gomoku

#endif // GAMELOGIC_H
