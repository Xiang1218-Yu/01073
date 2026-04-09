#ifndef GAMESTATE_H
#define GAMESTATE_H

#include "types.h"

namespace Gomoku {

class GameState {
public:
    GameState();
    
    void reset(GameMode mode);
    
    GameMode getMode() const { return m_mode; }
    GameStatus getStatus() const { return m_status; }
    void setStatus(GameStatus status) { m_status = status; }
    Player getCurrentPlayer() const { return m_currentPlayer; }
    void setCurrentPlayer(Player player) { m_currentPlayer = player; }
    Player getHumanPlayer() const { return m_humanPlayer; }
    
    const BoardData& getBoard() const { return m_board; }
    Player getPiece(int row, int col) const;
    bool setPiece(int row, int col, Player player);
    
    bool isValidMove(int row, int col) const;
    void switchPlayer();
    
    const QVector<Move>& getHistory() const { return m_history; }
    bool undoLastMove();
    int getMoveCount() const { return m_moveCount; }
    
    bool isPlaying() const { return m_status == GameStatus::Playing; }
    bool hasEnded() const;

private:
    GameMode m_mode;
    GameStatus m_status;
    Player m_currentPlayer;
    Player m_humanPlayer;
    BoardData m_board;
    QVector<Move> m_history;
    int m_moveCount;
};

}

#endif // GAMESTATE_H