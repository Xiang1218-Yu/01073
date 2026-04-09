#include "mainwindow.h"
#include <QHBoxLayout>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QApplication>

namespace Gomoku {

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_board(new GameBoard(this))
    , m_controlPanel(new ControlPanel(this))
    , m_controller(new GameController(this))
{
    setupUI();
    setupConnections();
    setupMenuBar();
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUI()
{
    // 设置窗口属性
    setWindowTitle("五子棋 - Gomoku");
    setFixedSize(920, 720);
    
    // 设置窗口背景
    setStyleSheet(R"(
        QMainWindow {
            background-color: #ecf0f1;
        }
    )");
    
    // 创建中央部件
    QWidget* centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    
    // 主布局
    QHBoxLayout* mainLayout = new QHBoxLayout(centralWidget);
    mainLayout->setSpacing(16);
    mainLayout->setContentsMargins(16, 16, 16, 16);
    
    // 棋盘容器（带阴影效果）
    QWidget* boardContainer = new QWidget();
    boardContainer->setObjectName("boardContainer");
    boardContainer->setStyleSheet(R"(
        #boardContainer {
            background-color: #DEB887;
            border-radius: 12px;
            padding: 8px;
        }
    )");
    
    QVBoxLayout* boardLayout = new QVBoxLayout(boardContainer);
    boardLayout->setContentsMargins(8, 8, 8, 8);
    boardLayout->addWidget(m_board);
    
    // 控制面板容器
    QWidget* panelContainer = new QWidget();
    panelContainer->setObjectName("panelContainer");
    panelContainer->setFixedWidth(220);
    panelContainer->setStyleSheet(R"(
        #panelContainer {
            background-color: #f8f9fa;
            border-radius: 12px;
            border: 1px solid #dee2e6;
        }
    )");
    
    QVBoxLayout* panelLayout = new QVBoxLayout(panelContainer);
    panelLayout->setContentsMargins(0, 0, 0, 0);
    panelLayout->addWidget(m_controlPanel);
    
    mainLayout->addWidget(boardContainer);
    mainLayout->addWidget(panelContainer);
}

void MainWindow::setupConnections()
{
    // 控制面板信号
    connect(m_controlPanel, &ControlPanel::startGameClicked, 
            this, &MainWindow::onStartGame);
    connect(m_controlPanel, &ControlPanel::undoClicked, 
            this, &MainWindow::onUndoMove);
    connect(m_controlPanel, &ControlPanel::restartClicked, 
            this, &MainWindow::onRestartGame);
    
    // 游戏控制器信号
    connect(m_controller, &GameController::gameStarted,
            this, &MainWindow::onGameStarted);
    connect(m_controller, &GameController::boardUpdated, 
            this, &MainWindow::onBoardUpdated);
    connect(m_controller, &GameController::gameOver, 
            this, &MainWindow::onGameOver);
    connect(m_controller, &GameController::currentPlayerChanged, 
            this, &MainWindow::onCurrentPlayerChanged);
    
    // 棋盘点击信号
    connect(m_board, &GameBoard::cellClicked, 
            this, &MainWindow::onCellClicked);
}

void MainWindow::setupMenuBar()
{
    QMenuBar* menuBar = this->menuBar();
    
    // 游戏菜单
    QMenu* gameMenu = menuBar->addMenu("游戏(&G)");
    
    QAction* newGameAction = gameMenu->addAction("新游戏(&N)");
    newGameAction->setShortcut(QKeySequence::New);
    connect(newGameAction, &QAction::triggered, this, &MainWindow::onStartGame);
    
    QAction* undoAction = gameMenu->addAction("悔棋(&U)");
    undoAction->setShortcut(QKeySequence::Undo);
    connect(undoAction, &QAction::triggered, this, &MainWindow::onUndoMove);
    
    gameMenu->addSeparator();
    
    QAction* exitAction = gameMenu->addAction("退出(&X)");
    exitAction->setShortcut(QKeySequence::Quit);
    connect(exitAction, &QAction::triggered, qApp, &QApplication::quit);
    
    // 帮助菜单
    QMenu* helpMenu = menuBar->addMenu("帮助(&H)");
    
    QAction* aboutAction = helpMenu->addAction("关于(&A)");
    connect(aboutAction, &QAction::triggered, [this]() {
        QMessageBox msgBox(this);
        msgBox.setWindowTitle("关于五子棋");
        msgBox.setText("<h3>五子棋 v1.0</h3>"
            "<p>基于 Qt 6 开发的跨平台五子棋游戏</p>"
            "<p>支持人人对战和人机对战模式</p>"
            "<p>© 2024 Gomoku Game</p>");
        msgBox.setIcon(QMessageBox::Information);
        msgBox.addButton("确定", QMessageBox::AcceptRole);
        msgBox.exec();
    });
}

void MainWindow::onStartGame()
{
    GameMode mode = m_controlPanel->getSelectedMode();
    m_controller->startGame(mode);
}

void MainWindow::onGameStarted()
{
    m_board->setInteractive(true);
    m_controlPanel->setGameStarted(true);
    m_controlPanel->setGameStatus(GameStatus::Playing);
}

void MainWindow::onUndoMove()
{
    m_controller->undoMove();
}

void MainWindow::onRestartGame()
{
    QMessageBox msgBox(this);
    msgBox.setWindowTitle("确认");
    msgBox.setText("确定要重新开始游戏吗？");
    msgBox.setIcon(QMessageBox::Question);
    
    QPushButton* yesBtn = msgBox.addButton("确定", QMessageBox::YesRole);
    QPushButton* noBtn = msgBox.addButton("取消", QMessageBox::NoRole);
    msgBox.setDefaultButton(noBtn);
    
    msgBox.exec();
    
    if (msgBox.clickedButton() == yesBtn) {
        onStartGame();
    }
}

void MainWindow::onBoardUpdated()
{
    m_board->setBoardData(m_controller->getBoardData());
}

void MainWindow::onGameOver(GameStatus state)
{
    m_board->setInteractive(false);
    m_controlPanel->setGameStatus(state);
    m_controlPanel->setGameEnded(); // 游戏结束，允许切换模式
    
    QString message;
    switch (state) {
        case GameStatus::BlackWin:
            message = "黑棋获胜！";
            break;
        case GameStatus::WhiteWin:
            message = "白棋获胜！";
            break;
        case GameStatus::Draw:
            message = "平局！";
            break;
        default:
            return;
    }
    
    QMessageBox msgBox(this);
    msgBox.setWindowTitle("游戏结束");
    msgBox.setText(message);
    msgBox.setIcon(QMessageBox::Information);
    msgBox.addButton("确定", QMessageBox::AcceptRole);
    msgBox.exec();
}

void MainWindow::onCurrentPlayerChanged(Player player)
{
    m_controlPanel->setCurrentPlayer(player);
    m_board->setCurrentPlayer(player);
}

void MainWindow::onCellClicked(int row, int col)
{
    m_controller->makeMove(row, col);
}

} // namespace Gomoku
