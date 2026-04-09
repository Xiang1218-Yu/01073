#include "gamecontroller.h"
#include <QTimer>
#include <QDebug>

namespace Gomoku {

GameController::GameController(QObject *parent)
    : QObject(parent)
    , m_ai(new AIPlayer(this))
    , m_humanPlayer(Player::Black)
{
}

GameController::~GameController()
{
}

void GameController::startGame(GameMode mode)
{
    m_humanPlayer = Player::Black;
    m_game.start(mode);
    
    qDebug() << "Game started, mode:" << (mode == GameMode::PVP ? "PVP" : "PVE");
    
    emit gameStarted();
    emit boardUpdated();
    emit currentPlayerChanged(m_game.getCurrentPlayer());
}

void GameController::makeMove(int row, int col)
{
    if (!m_game.isPlaying()) {
        qDebug() << "Game not in playing state";
        return;
    }
    
    if (m_game.getMode() == GameMode::PVE && m_game.getCurrentPlayer() != m_humanPlayer) {
        qDebug() << "Not human player's turn";
        return;
    }
    
    MoveResult result = m_game.placePiece(row, col);
    if (result == MoveResult::Invalid) {
        qDebug() << "Invalid move at" << row << col;
        return;
    }
    
    qDebug() << "Move placed at" << row << col << "by" << playerName(m_game.getWinner() != Player::None ? m_game.getWinner() : getOpponent(m_game.getCurrentPlayer()));
    
    emit boardUpdated();
    
    handleGameResult(result);
    
    if (m_game.isPlaying()) {
        emit currentPlayerChanged(m_game.getCurrentPlayer());
        triggerAIMove();
    }
}

void GameController::triggerAIMove()
{
    if (m_game.getMode() == GameMode::PVE && m_game.getCurrentPlayer() != m_humanPlayer) {
        QTimer::singleShot(300, this, &GameController::aiMove);
    }
}

void GameController::aiMove()
{
    if (!m_game.isPlaying()) {
        return;
    }
    
    QPoint move = m_ai->calculateMove(m_game.getBoard(), m_game.getCurrentPlayer());
    
    if (move.x() >= 0 && move.y() >= 0) {
        MoveResult result = m_game.placePiece(move.x(), move.y());
        if (result != MoveResult::Invalid) {
            qDebug() << "AI move at" << move.x() << move.y();
            
            emit boardUpdated();
            
            handleGameResult(result);
            
            if (m_game.isPlaying()) {
                emit currentPlayerChanged(m_game.getCurrentPlayer());
            }
        }
    }
}

void GameController::undoMove()
{
    if (m_game.getMode() == GameMode::PVE) {
        m_game.undoMove();
        m_game.undoMove();
    } else {
        m_game.undoMove();
    }
    
    qDebug() << "Undo move, current player:" << playerName(m_game.getCurrentPlayer());
    
    emit boardUpdated();
    emit currentPlayerChanged(m_game.getCurrentPlayer());
}

void GameController::handleGameResult(MoveResult result)
{
    if (result == MoveResult::Win) {
        emit gameOver(m_game.getState());
        qDebug() << (m_game.getWinner() == Player::Black ? "Black" : "White") << "wins!";
    } else if (result == MoveResult::Draw) {
        emit gameOver(m_game.getState());
        qDebug() << "Draw!";
    }
}

}
