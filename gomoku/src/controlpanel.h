#ifndef CONTROLPANEL_H
#define CONTROLPANEL_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QRadioButton>
#include <QButtonGroup>
#include "types.h"

namespace Gomoku {

class ControlPanel : public QWidget {
    Q_OBJECT

public:
    explicit ControlPanel(QWidget *parent = nullptr);
    
    // 更新当前玩家显示
    void setCurrentPlayer(Player player);
    
    // 更新游戏状态显示
    void setGameStatus(GameStatus status);
    
    // 获取选择的游戏模式
    GameMode getSelectedMode() const;
    
    // 设置按钮状态
    void setGameStarted(bool started);
    
    // 游戏结束，允许切换模式
    void setGameEnded();

signals:
    void startGameClicked();
    void undoClicked();
    void restartClicked();

private:
    void setupUI();
    void setupStyles();
    
    QLabel* m_titleLabel;
    QLabel* m_statusLabel;
    QLabel* m_currentPlayerLabel;
    QLabel* m_playerIndicator;
    
    QRadioButton* m_pvpRadio;
    QRadioButton* m_pveRadio;
    QButtonGroup* m_modeGroup;
    
    QPushButton* m_startButton;
    QPushButton* m_undoButton;
    QPushButton* m_restartButton;
};

} // namespace Gomoku

#endif // CONTROLPANEL_H
