#ifndef GAMECONTROLLER_H
#define GAMECONTROLLER_H

#include <QObject>
#include "types.h"
#include "gamestate.h"
#include "aiplayer.h"

namespace Gomoku {

class GameController : public QObject {
    Q_OBJECT

public:
    explicit GameController(QObject *parent = nullptr);
    ~GameController();
    
    void startGame(GameMode mode);
    void makeMove(int row, int col);
    void undoMove();
    
    Player getCurrentPlayer() const { return m_gameState.getCurrentPlayer(); }
    GameStatus getGameStatus() const { return m_gameState.getStatus(); }
    GameMode getGameMode() const { return m_gameState.getMode(); }
    const BoardData& getBoardData() const { return m_gameState.getBoard(); }
    bool isPlaying() const { return m_gameState.isPlaying(); }

signals:
    void gameStarted();
    void boardUpdated();
    void gameOver(GameStatus status);
    void currentPlayerChanged(Player player);

private slots:
    void aiMove();

private:
    void checkGameEnd(int row, int col);
    
    GameState m_gameState;
    AIPlayer* m_ai;
};

} // namespace Gomoku

#endif // GAMECONTROLLER_H
