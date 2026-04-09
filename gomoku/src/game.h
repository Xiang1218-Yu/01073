#ifndef GAME_H
#define GAME_H

#include "types.h"

namespace Gomoku {

enum class MoveResult {
    Invalid,
    Success,
    Win,
    Draw
};

class Game {
public:
    Game();
    
    void start(GameMode mode);
    
    MoveResult placePiece(int row, int col);
    bool undoMove();
    void reset();
    
    Player getPiece(int row, int col) const;
    const BoardData& getBoard() const { return m_board; }
    const QVector<Move>& getHistory() const { return m_history; }
    
    Player getCurrentPlayer() const { return m_currentPlayer; }
    GameState getState() const { return m_state; }
    GameMode getMode() const { return m_mode; }
    Player getWinner() const { return m_winner; }
    
    bool isPlaying() const { return m_state == GameState::Playing; }
    bool isGameOver() const { return m_state == GameState::BlackWin || m_state == GameState::WhiteWin || m_state == GameState::Draw; }
    bool isValidMove(int row, int col) const;

private:
    int countDirection(int row, int col, int dRow, int dCol, Player player) const;
    Player checkWin(int row, int col) const;
    bool isDraw() const;
    void updateGameState(int row, int col, MoveResult& result);
    
    BoardData m_board;
    QVector<Move> m_history;
    Player m_currentPlayer;
    GameState m_state;
    GameMode m_mode;
    Player m_winner;
    int m_moveCount;
};

}

#endif
