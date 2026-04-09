#ifndef GAMECONTROLLER_H
#define GAMECONTROLLER_H

#include <QObject>
#include "types.h"
#include "game.h"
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
    
    Player getCurrentPlayer() const { return m_game.getCurrentPlayer(); }
    GameState getGameState() const { return m_game.getState(); }
    GameMode getGameMode() const { return m_gameMode; }
    const BoardData& getBoardData() const { return m_game.getBoard(); }
    bool isPlaying() const { return m_game.isPlaying(); }

signals:
    void boardUpdated();
    void gameOver(GameState state);
    void currentPlayerChanged(Player player);
    void gameStarted();

private slots:
    void aiMove();

private:
    void checkGameEnd(int row, int col);
    void triggerAIMove();
    
    Game m_game;
    AIPlayer* m_ai;
    GameMode m_gameMode;
    Player m_humanPlayer;
};

}

#endif
