#include "game.h"

namespace Gomoku {

Game::Game()
    : m_currentPlayer(Player::Black)
    , m_state(GameState::NotStarted)
    , m_mode(GameMode::PVP)
    , m_winner(Player::None)
    , m_moveCount(0)
{
    reset();
}

void Game::reset()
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
    m_currentPlayer = Player::Black;
    m_state = GameState::NotStarted;
    m_mode = GameMode::PVP;
    m_winner = Player::None;
    m_moveCount = 0;
}

void Game::start(GameMode mode)
{
    reset();
    m_mode = mode;
    m_state = GameState::Playing;
}

bool Game::isValidMove(int row, int col) const
{
    if (m_state != GameState::Playing) {
        return false;
    }
    if (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE) {
        return false;
    }
    return m_board[row][col] == Player::None;
}

MoveResult Game::placePiece(int row, int col)
{
    if (!isValidMove(row, col)) {
        return MoveResult::Invalid;
    }
    
    Player current = m_currentPlayer;
    m_board[row][col] = current;
    m_history.append(Move(row, col, current));
    m_moveCount++;
    
    MoveResult result = MoveResult::Success;
    updateGameState(row, col, result);
    
    if (result == MoveResult::Success) {
        m_currentPlayer = getOpponent(current);
    }
    
    return result;
}

void Game::updateGameState(int row, int col, MoveResult& result)
{
    Player winner = checkWin(row, col);
    
    if (winner == Player::Black) {
        m_state = GameState::BlackWin;
        m_winner = Player::Black;
        result = MoveResult::Win;
    } else if (winner == Player::White) {
        m_state = GameState::WhiteWin;
        m_winner = Player::White;
        result = MoveResult::Win;
    } else if (isDraw()) {
        m_state = GameState::Draw;
        result = MoveResult::Draw;
    }
}

Player Game::getPiece(int row, int col) const
{
    if (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE) {
        return Player::None;
    }
    return m_board[row][col];
}

int Game::countDirection(int row, int col, int dRow, int dCol, Player player) const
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

Player Game::checkWin(int row, int col) const
{
    Player player = m_board[row][col];
    if (player == Player::None) {
        return Player::None;
    }
    
    const int directions[4][2] = {
        {0, 1}, {1, 0}, {1, 1}, {1, -1}
    };
    
    for (const auto& dir : directions) {
        int count = 1;
        count += countDirection(row, col, dir[0], dir[1], player);
        count += countDirection(row, col, -dir[0], -dir[1], player);
        
        if (count >= 5) {
            return player;
        }
    }
    
    return Player::None;
}

bool Game::isDraw() const
{
    return m_moveCount >= BOARD_SIZE * BOARD_SIZE;
}

bool Game::undoMove()
{
    if (m_history.isEmpty()) {
        return false;
    }
    
    if (isGameOver()) {
        m_state = GameState::Playing;
        m_winner = Player::None;
    }
    
    Move lastMove = m_history.takeLast();
    m_board[lastMove.row][lastMove.col] = Player::None;
    m_moveCount--;
    m_currentPlayer = lastMove.player;
    
    return true;
}

}
