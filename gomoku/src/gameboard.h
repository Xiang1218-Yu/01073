#ifndef GAMEBOARD_H
#define GAMEBOARD_H

#include <QWidget>
#include <QPoint>
#include "types.h"

namespace Gomoku {

class GameBoard : public QWidget {
    Q_OBJECT

public:
    explicit GameBoard(QWidget *parent = nullptr);
    
    // 设置棋盘数据
    void setBoardData(const BoardData& data);
    
    // 设置是否可交互
    void setInteractive(bool interactive) { m_interactive = interactive; }
    
    // 设置当前玩家（用于预览）
    void setCurrentPlayer(Player player) { m_currentPlayer = player; }

signals:
    // 点击棋盘格子信号
    void cellClicked(int row, int col);

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void leaveEvent(QEvent *event) override;

private:
    // 绘制棋盘背景
    void drawBoard(QPainter& painter);
    
    // 绘制棋子
    void drawPieces(QPainter& painter);
    
    // 绘制悬停预览
    void drawHoverPreview(QPainter& painter);
    
    // 绘制最后落子标记
    void drawLastMoveMarker(QPainter& painter);
    
    // 坐标转换：像素 -> 格子
    QPoint pixelToCell(const QPoint& pixel) const;
    
    // 坐标转换：格子 -> 像素中心
    QPoint cellToPixel(int row, int col) const;
    
    BoardData m_boardData;
    QPoint m_hoverCell;
    QPoint m_lastMove;
    Player m_currentPlayer;
    bool m_interactive;
};

} // namespace Gomoku

#endif // GAMEBOARD_H
