#include "gamecontroller.h"
#include <QTimer>
#include <QDebug>

namespace Gomoku {

GameController::GameController(QObject *parent)
    : QObject(parent)
    , m_ai(new AIPlayer(this))
    , m_gameMode(GameMode::PVP)
    , m_humanPlayer(Player::Black)
{
}

GameController::~GameController()
{
}

void GameController::startGame(GameMode mode)
{
    m_gameMode = mode;
    m_humanPlayer = Player::Black;
    
    m_game.reset();
    m_game.setState(GameState::Playing);
    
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
    
    if (m_gameMode == GameMode::PVE && m_game.getCurrentPlayer() != m_humanPlayer) {
        qDebug() << "Not human player's turn";
        return;
    }
    
    Player current = m_game.getCurrentPlayer();
    
    if (!m_game.placePiece(row, col, current)) {
        qDebug() << "Invalid move at" << row << col;
        return;
    }
    
    qDebug() << "Move placed at" << row << col << "by" << playerName(current);
    
    emit boardUpdated();
    
    checkGameEnd(row, col);
    
    if (m_game.isPlaying()) {
        m_game.switchPlayer();
        emit currentPlayerChanged(m_game.getCurrentPlayer());
        triggerAIMove();
    }
}

void GameController::triggerAIMove()
{
    if (m_gameMode == GameMode::PVE && m_game.getCurrentPlayer() != m_humanPlayer) {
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
        Player current = m_game.getCurrentPlayer();
        
        if (m_game.placePiece(move.x(), move.y(), current)) {
            qDebug() << "AI move at" << move.x() << move.y();
            
            emit boardUpdated();
            
            checkGameEnd(move.x(), move.y());
            
            if (m_game.isPlaying()) {
                m_game.switchPlayer();
                emit currentPlayerChanged(m_game.getCurrentPlayer());
            }
        }
    }
}

void GameController::undoMove()
{
    GameState currentState = m_game.getState();
    
    if (currentState != GameState::Playing && currentState != GameState::NotStarted) {
        m_game.setState(GameState::Playing);
    }
    
    if (m_gameMode == GameMode::PVE) {
        if (m_game.undoMove()) {
            m_game.undoMove();
            m_game.setCurrentPlayer(m_humanPlayer);
        }
    } else {
        if (m_game.undoMove()) {
            m_game.switchPlayer();
        }
    }
    
    qDebug() << "Undo move, current player:" << playerName(m_game.getCurrentPlayer());
    
    emit boardUpdated();
    emit currentPlayerChanged(m_game.getCurrentPlayer());
}

void GameController::checkGameEnd(int row, int col)
{
    Player winner = m_game.checkWin(row, col);
    GameState endState = GameState::Playing;
    
    if (winner == Player::Black) {
        endState = GameState::BlackWin;
        qDebug() << "Black wins!";
    } else if (winner == Player::White) {
        endState = GameState::WhiteWin;
        qDebug() << "White wins!";
    } else if (m_game.isDraw()) {
        endState = GameState::Draw;
        qDebug() << "Draw!";
    }
    
    if (endState != GameState::Playing) {
        m_game.setState(endState);
        emit gameOver(endState);
    }
}

}
