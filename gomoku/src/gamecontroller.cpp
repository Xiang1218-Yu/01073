#include "gamecontroller.h"
#include "gamelogic.h"
#include <QTimer>
#include <QDebug>

namespace Gomoku {

GameController::GameController(QObject *parent)
    : QObject(parent)
    , m_ai(new AIPlayer(this))
{
}

GameController::~GameController() = default;

void GameController::startGame(GameMode mode)
{
    m_gameState.reset(mode);
    
    qDebug() << "Game started, mode:" << (mode == GameMode::PVP ? "PVP" : "PVE");
    
    emit gameStarted();
    emit boardUpdated();
    emit currentPlayerChanged(m_gameState.getCurrentPlayer());
}

void GameController::makeMove(int row, int col)
{
    if (!m_gameState.isPlaying()) {
        qDebug() << "Game not in playing state";
        return;
    }
    
    Player current = m_gameState.getCurrentPlayer();
    
    if (m_gameState.getMode() == GameMode::PVE && current != m_gameState.getHumanPlayer()) {
        qDebug() << "Not human player's turn";
        return;
    }
    
    if (!m_gameState.setPiece(row, col, current)) {
        qDebug() << "Invalid move at" << row << col;
        return;
    }
    
    qDebug() << "Move placed at" << row << col << "by" << playerName(current);
    emit boardUpdated();
    
    checkGameEnd(row, col);
    
    if (m_gameState.isPlaying()) {
        m_gameState.switchPlayer();
        emit currentPlayerChanged(m_gameState.getCurrentPlayer());
        
        if (m_gameState.getMode() == GameMode::PVE && 
            m_gameState.getCurrentPlayer() != m_gameState.getHumanPlayer()) {
            QTimer::singleShot(300, this, &GameController::aiMove);
        }
    }
}

void GameController::aiMove()
{
    if (!m_gameState.isPlaying()) {
        return;
    }
    
    QPoint move = m_ai->calculateMove(m_gameState.getBoard(), m_gameState.getCurrentPlayer());
    
    if (move.x() >= 0 && move.y() >= 0) {
        Player aiPlayer = m_gameState.getCurrentPlayer();
        
        if (m_gameState.setPiece(move.x(), move.y(), aiPlayer)) {
            qDebug() << "AI move at" << move.x() << move.y();
            emit boardUpdated();
            
            checkGameEnd(move.x(), move.y());
            
            if (m_gameState.isPlaying()) {
                m_gameState.switchPlayer();
                emit currentPlayerChanged(m_gameState.getCurrentPlayer());
            }
        }
    }
}

void GameController::undoMove()
{
    if (m_gameState.hasEnded()) {
        m_gameState.setStatus(GameStatus::Playing);
    }
    
    if (!m_gameState.isPlaying() || m_gameState.getHistory().isEmpty()) {
        return;
    }
    
    if (m_gameState.getMode() == GameMode::PVE) {
        m_gameState.undoLastMove();
        m_gameState.undoLastMove();
        m_gameState.setCurrentPlayer(m_gameState.getHumanPlayer());
    } else {
        m_gameState.undoLastMove();
        m_gameState.switchPlayer();
    }
    
    qDebug() << "Undo move, current player:" << playerName(m_gameState.getCurrentPlayer());
    
    emit boardUpdated();
    emit currentPlayerChanged(m_gameState.getCurrentPlayer());
}

void GameController::checkGameEnd(int row, int col)
{
    const BoardData& board = m_gameState.getBoard();
    Player winner = GameLogic::checkWin(board, row, col);
    
    if (winner == Player::Black) {
        m_gameState.setStatus(GameStatus::BlackWin);
        qDebug() << "Black wins!";
        emit gameOver(m_gameState.getStatus());
    } else if (winner == Player::White) {
        m_gameState.setStatus(GameStatus::WhiteWin);
        qDebug() << "White wins!";
        emit gameOver(m_gameState.getStatus());
    } else if (GameLogic::isBoardFull(m_gameState.getMoveCount())) {
        m_gameState.setStatus(GameStatus::Draw);
        qDebug() << "Draw!";
        emit gameOver(m_gameState.getStatus());
    }
}

} // namespace Gomoku
