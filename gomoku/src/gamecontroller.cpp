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

GameController::~GameController()
{
}

void GameController::startGame(GameMode mode)
{
    // 通过 State 对象初始化游戏
    m_state.startGame(mode);
    
    qDebug() << "Game started, mode:" << (mode == GameMode::PVP ? "PVP" : "PVE");
    
    emit gameStarted();
    emit boardUpdated();
    emit currentPlayerChanged(m_state.getCurrentPlayer());
}

void GameController::makeMove(int row, int col)
{
    if (!m_state.isPlaying()) {
        qDebug() << "Game not in playing state";
        return;
    }
    
    // PVE 模式下，只有人类玩家回合才能落子
    if (m_state.isPVE() && !m_state.isHumanTurn()) {
        qDebug() << "Not human player's turn";
        return;
    }
    
    // 通过 State 对象执行落子
    if (!m_state.placePiece(row, col, m_state.getCurrentPlayer())) {
        qDebug() << "Invalid move at" << row << col;
        return;
    }
    
    qDebug() << "Move placed at" << row << col << "by" << playerName(m_state.getCurrentPlayer());
    
    emit boardUpdated();
    
    // 检查游戏结束
    if (handleGameEnd(row, col)) {
        return;
    }
    
    // 通过 State 对象切换玩家
    m_state.switchPlayer();
    emit currentPlayerChanged(m_state.getCurrentPlayer());
    
    // PVE 模式下，AI 自动落子
    if (m_state.isPVE() && !m_state.isHumanTurn()) {
        QTimer::singleShot(300, this, &GameController::aiMove);
    }
}

void GameController::aiMove()
{
    if (!m_state.isPlaying()) {
        return;
    }
    
    QPoint move = m_ai->calculateMove(m_state.getBoard(), m_state.getCurrentPlayer());
    
    if (move.x() >= 0 && move.y() >= 0) {
        // 通过 State 对象执行落子
        if (m_state.placePiece(move.x(), move.y(), m_state.getCurrentPlayer())) {
            qDebug() << "AI move at" << move.x() << move.y();
            
            emit boardUpdated();
            
            if (handleGameEnd(move.x(), move.y())) {
                return;
            }
            
            // 通过 State 对象切换玩家
            m_state.switchPlayer();
            emit currentPlayerChanged(m_state.getCurrentPlayer());
        }
    }
}

void GameController::undoMove()
{
    if (!m_state.isPlaying() && !m_state.isGameOver()) {
        qDebug() << "Cannot undo in current state";
        return;
    }
    
    // 如果游戏已结束，恢复游戏状态
    if (m_state.isGameOver()) {
        m_state.setGameState(GameState::Playing);
    }
    
    // 通过 State 对象执行悔棋
    if (m_state.isPVE()) {
        // PVE 模式悔两步（玩家和 AI 各一步）
        m_state.undoMoves(2);
    } else {
        // PVP 模式悔一步
        m_state.undoMove();
    }
    
    // 通过 State 对象恢复当前玩家
    m_state.restoreCurrentPlayerFromHistory();
    
    qDebug() << "Undo move, current player:" << playerName(m_state.getCurrentPlayer());
    
    emit boardUpdated();
    emit currentPlayerChanged(m_state.getCurrentPlayer());
}

bool GameController::handleGameEnd(int row, int col)
{
    // 使用 GameLogic 进行只读规则检查
    Player winner = GameLogic::checkWin(m_state, row, col);
    
    if (winner == Player::Black) {
        m_state.setGameState(GameState::BlackWin);
        qDebug() << "Black wins!";
        emit gameOver(m_state.getGameState());
        return true;
    } else if (winner == Player::White) {
        m_state.setGameState(GameState::WhiteWin);
        qDebug() << "White wins!";
        emit gameOver(m_state.getGameState());
        return true;
    } else if (GameLogic::isDraw(m_state)) {
        m_state.setGameState(GameState::Draw);
        qDebug() << "Draw!";
        emit gameOver(m_state.getGameState());
        return true;
    }
    
    return false;
}

} // namespace Gomoku
