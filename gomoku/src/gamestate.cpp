#include "gamestate.h"

namespace Gomoku {

GameState::GameState()
    : m_mode(GameMode::PVP)
    , m_status(GameStatus::NotStarted)
    , m_currentPlayer(Player::None)
    , m_humanPlayer(Player::Black)
    , m_moveCount(0)
{
}

void GameState::reset(GameMode mode)
{
    m_mode = mode;
    m_status = GameStatus::Playing;
    m_currentPlayer = Player::Black;
    m_humanPlayer = Player::Black;
    m_moveCount = 0;
    
    m_board.clear();
    m_board.resize(BOARD_SIZE);
    for (int i = 0; i < BOARD_SIZE; ++i) {
        m_board[i].resize(BOARD_SIZE);
        for (int j = 0; j < BOARD_SIZE; ++j) {
            m_board[i][j] = Player::None;
        }
    }
    m_history.clear();
}

Player GameState::getPiece(int row, int col) const
{
    if (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE) {
        return Player::None;
    }
    return m_board[row][col];
}

bool GameState::setPiece(int row, int col, Player player)
{
    if (!isValidMove(row, col) || player == Player::None) {
        return false;
    }
    m_board[row][col] = player;
    m_history.append(Move(row, col, player));
    m_moveCount++;
    return true;
}

bool GameState::isValidMove(int row, int col) const
{
    if (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE) {
        return false;
    }
    return m_board[row][col] == Player::None;
}

void GameState::switchPlayer()
{
    m_currentPlayer = getOpponent(m_currentPlayer);
}

bool GameState::undoLastMove()
{
    if (m_history.isEmpty()) {
        return false;
    }
    Move last = m_history.takeLast();
    m_board[last.row][last.col] = Player::None;
    m_moveCount--;
    return true;
}

bool GameState::hasEnded() const
{
    return m_status == GameStatus::BlackWin ||
           m_status == GameStatus::WhiteWin ||
           m_status == GameStatus::Draw;
}

}
