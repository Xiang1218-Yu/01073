#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMessageBox>
#include "gameboard.h"
#include "controlpanel.h"
#include "gamecontroller.h"

namespace Gomoku {

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onStartGame();
    void onGameStarted();
    void onUndoMove();
    void onRestartGame();
    void onBoardUpdated();
    void onGameOver(GameStatus status);
    void onCurrentPlayerChanged(Player player);
    void onCellClicked(int row, int col);

private:
    void setupUI();
    void setupConnections();
    void setupMenuBar();
    
    GameBoard* m_board;
    ControlPanel* m_controlPanel;
    GameController* m_controller;
};

} // namespace Gomoku

#endif // MAINWINDOW_H
