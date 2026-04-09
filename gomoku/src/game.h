#ifndef GAME_H
#define GAME_H

#include "types.h"

namespace Gomoku {

class Game {
public:
    Game();
    
    void reset();
    bool placePiece(int row, int col, Player player);
    bool undoMove();
    
    Player getPiece(int row, int col) const;
    const BoardData& getBoard() const { return m_board; }
    const QVector<Move>& getHistory() const { return m_history; }
    
    Player getCurrentPlayer() const { return m_currentPlayer; }
    void setCurrentPlayer(Player player) { m_currentPlayer = player; }
    void switchPlayer() { m_currentPlayer = getOpponent(m_currentPlayer); }
    
    GameState getState() const { return m_state; }
    void setState(GameState state) { m_state = state; }
    
    bool isPlaying() const { return m_state == GameState::Playing; }
    bool isValidMove(int row, int col) const;
    bool isDraw() const;
    Player checkWin(int row, int col) const;

private:
    int countDirection(int row, int col, int dRow, int dCol, Player player) const;
    
    BoardData m_board;
    QVector<Move> m_history;
    Player m_currentPlayer;
    GameState m_state;
    int m_moveCount;
};

}

#endif
