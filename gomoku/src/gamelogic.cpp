#include "gamelogic.h"

namespace Gomoku {

GameLogic::GameLogic(QObject *parent)
    : QObject(parent)
    , m_moveCount(0)
{
    reset();
}

void GameLogic::reset()
{
    m_board.clear();
    m_board.resize(BOARD_SIZE);
    for (int i = 0; i < BOARD_SIZE; ++i) {
        m_board[i].resize(BOARD_SIZE);
        for (int j = 0; j < BOARD_SIZE; ++j) {
            m_board[i][j] = Player::None;
        }
    }
    m_history.clear();
    m_moveCount = 0;
}

bool GameLogic::isValidMove(int row, int col) const
{
    if (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE) {
        return false;
    }
    return m_board[row][col] == Player::None;
}

bool GameLogic::placePiece(int row, int col, Player player)
{
    if (!isValidMove(row, col) || player == Player::None) {
        return false;
    }
    
    m_board[row][col] = player;
    m_history.append(Move(row, col, player));
    m_moveCount++;
    
    return true;
}

Player GameLogic::getPiece(int row, int col) const
{
    if (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE) {
        return Player::None;
    }
    return m_board[row][col];
}

int GameLogic::countDirection(int row, int col, int dRow, int dCol, Player player) const
{
    int count = 0;
    int r = row + dRow;
    int c = col + dCol;
    
    while (r >= 0 && r < BOARD_SIZE && c >= 0 && c < BOARD_SIZE) {
        if (m_board[r][c] == player) {
            count++;
            r += dRow;
            c += dCol;
        } else {
            break;
        }
    }
    
    return count;
}

Player GameLogic::checkWin(int row, int col) const
{
    Player player = m_board[row][col];
    if (player == Player::None) {
        return Player::None;
    }
    
    // 四个方向：水平、垂直、主对角线、副对角线
    const int directions[4][2] = {
        {0, 1},   // 水平
        {1, 0},   // 垂直
        {1, 1},   // 主对角线
        {1, -1}   // 副对角线
    };
    
    for (const auto& dir : directions) {
        int count = 1; // 包含当前棋子
        count += countDirection(row, col, dir[0], dir[1], player);
        count += countDirection(row, col, -dir[0], -dir[1], player);
        
        if (count >= 5) {
            return player;
        }
    }
    
    return Player::None;
}

bool GameLogic::isDraw() const
{
    return m_moveCount >= BOARD_SIZE * BOARD_SIZE;
}

bool GameLogic::undoMove()
{
    if (m_history.isEmpty()) {
        return false;
    }
    
    Move lastMove = m_history.takeLast();
    m_board[lastMove.row][lastMove.col] = Player::None;
    m_moveCount--;
    
    return true;
}

} // namespace Gomoku
