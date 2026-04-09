#include "gamestatemodel.h"

namespace Gomoku {

GameStateModel::GameStateModel()
    : m_gameState(GameState::NotStarted)
    , m_currentPlayer(Player::Black)
    , m_gameMode(GameMode::PVP)
    , m_humanPlayer(Player::Black)
    , m_moveCount(0)
{
    reset();
}

void GameStateModel::reset()
{
    // 重置棋盘
    m_board.clear();
    m_board.resize(BOARD_SIZE);
    for (int i = 0; i < BOARD_SIZE; ++i) {
        m_board[i].resize(BOARD_SIZE);
        for (int j = 0; j < BOARD_SIZE; ++j) {
            m_board[i][j] = Player::None;
        }
    }
    
    // 重置历史记录
    m_history.clear();
    
    // 重置游戏状态
    m_gameState = GameState::NotStarted;
    m_currentPlayer = Player::Black;
    m_humanPlayer = Player::Black;
    m_moveCount = 0;
}

void GameStateModel::startGame(GameMode mode)
{
    reset();
    m_gameMode = mode;
    m_gameState = GameState::Playing;
    m_currentPlayer = Player::Black;
    m_humanPlayer = Player::Black;
}

Player GameStateModel::getPiece(int row, int col) const
{
    if (!isValidPosition(row, col)) {
        return Player::None;
    }
    return m_board[row][col];
}

bool GameStateModel::isValidPosition(int row, int col) const
{
    return row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE;
}

bool GameStateModel::isEmpty(int row, int col) const
{
    return isValidPosition(row, col) && m_board[row][col] == Player::None;
}

bool GameStateModel::isGameOver() const
{
    return m_gameState == GameState::BlackWin ||
           m_gameState == GameState::WhiteWin ||
           m_gameState == GameState::Draw;
}

bool GameStateModel::placePiece(int row, int col, Player player)
{
    if (!isEmpty(row, col) || player == Player::None) {
        return false;
    }
    
    m_board[row][col] = player;
    m_history.append(Move(row, col, player));
    m_moveCount++;
    
    return true;
}

Move GameStateModel::undoMove()
{
    if (m_history.isEmpty()) {
        return Move();
    }
    
    Move lastMove = m_history.takeLast();
    m_board[lastMove.row][lastMove.col] = Player::None;
    m_moveCount--;
    
    return lastMove;
}

int GameStateModel::undoMoves(int count)
{
    int undone = 0;
    for (int i = 0; i < count; ++i) {
        Move move = undoMove();
        if (move.player == Player::None) {
            break;
        }
        undone++;
    }
    return undone;
}

void GameStateModel::switchPlayer()
{
    m_currentPlayer = getOpponent(m_currentPlayer);
}

void GameStateModel::restoreCurrentPlayerFromHistory()
{
    if (m_history.isEmpty()) {
        m_currentPlayer = Player::Black;
    } else {
        m_currentPlayer = getOpponent(m_history.last().player);
    }
}

} // namespace Gomoku
