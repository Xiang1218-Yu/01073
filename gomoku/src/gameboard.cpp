#include "gameboard.h"
#include <QPainter>
#include <QMouseEvent>
#include <QPainterPath>

namespace Gomoku {

GameBoard::GameBoard(QWidget *parent)
    : QWidget(parent)
    , m_hoverCell(-1, -1)
    , m_lastMove(-1, -1)
    , m_currentPlayer(Player::Black)
    , m_interactive(false)
{
    // 设置固定大小
    int size = BOARD_MARGIN * 2 + CELL_SIZE * (BOARD_SIZE - 1);
    setFixedSize(size, size);
    
    // 启用鼠标追踪
    setMouseTracking(true);
    
    // 初始化棋盘数据
    m_boardData.resize(BOARD_SIZE);
    for (int i = 0; i < BOARD_SIZE; ++i) {
        m_boardData[i].resize(BOARD_SIZE);
        for (int j = 0; j < BOARD_SIZE; ++j) {
            m_boardData[i][j] = Player::None;
        }
    }
}

void GameBoard::setBoardData(const BoardData& data)
{
    // 查找最后落子位置
    m_lastMove = QPoint(-1, -1);
    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            if (data[i][j] != Player::None && 
                (m_boardData[i][j] == Player::None || m_boardData[i][j] != data[i][j])) {
                m_lastMove = QPoint(i, j);
            }
        }
    }
    
    m_boardData = data;
    update();
}

QPoint GameBoard::pixelToCell(const QPoint& pixel) const
{
    int col = qRound((pixel.x() - BOARD_MARGIN) / static_cast<double>(CELL_SIZE));
    int row = qRound((pixel.y() - BOARD_MARGIN) / static_cast<double>(CELL_SIZE));
    
    // 严格边界检查
    if (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE) {
        return QPoint(-1, -1);
    }
    
    // 检查点击位置是否在格子交叉点附近（容差范围内）
    int centerX = BOARD_MARGIN + col * CELL_SIZE;
    int centerY = BOARD_MARGIN + row * CELL_SIZE;
    int tolerance = CELL_SIZE / 2;
    
    if (qAbs(pixel.x() - centerX) > tolerance || qAbs(pixel.y() - centerY) > tolerance) {
        return QPoint(-1, -1);
    }
    
    return QPoint(row, col);
}

QPoint GameBoard::cellToPixel(int row, int col) const
{
    int x = BOARD_MARGIN + col * CELL_SIZE;
    int y = BOARD_MARGIN + row * CELL_SIZE;
    return QPoint(x, y);
}

void GameBoard::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event)
    
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    
    drawBoard(painter);
    drawPieces(painter);
    drawLastMoveMarker(painter);
    drawHoverPreview(painter);
}

void GameBoard::drawBoard(QPainter& painter)
{
    // 绘制背景
    painter.fillRect(rect(), QColor("#DEB887"));
    
    // 绘制边框
    painter.setPen(QPen(QColor("#8B4513"), 2));
    painter.drawRect(rect().adjusted(1, 1, -1, -1));
    
    // 绘制网格线
    painter.setPen(QPen(QColor("#8B4513"), 1));
    
    for (int i = 0; i < BOARD_SIZE; ++i) {
        // 横线
        int y = BOARD_MARGIN + i * CELL_SIZE;
        painter.drawLine(BOARD_MARGIN, y, 
                        BOARD_MARGIN + (BOARD_SIZE - 1) * CELL_SIZE, y);
        
        // 竖线
        int x = BOARD_MARGIN + i * CELL_SIZE;
        painter.drawLine(x, BOARD_MARGIN, 
                        x, BOARD_MARGIN + (BOARD_SIZE - 1) * CELL_SIZE);
    }
    
    // 绘制星位（天元和四个角星）
    painter.setBrush(QColor("#8B4513"));
    painter.setPen(Qt::NoPen);
    
    const int starPoints[5][2] = {
        {7, 7},   // 天元
        {3, 3}, {3, 11}, {11, 3}, {11, 11}  // 四角星
    };
    
    for (const auto& point : starPoints) {
        QPoint center = cellToPixel(point[0], point[1]);
        painter.drawEllipse(center, 4, 4);
    }
}

void GameBoard::drawPieces(QPainter& painter)
{
    for (int row = 0; row < BOARD_SIZE; ++row) {
        for (int col = 0; col < BOARD_SIZE; ++col) {
            Player piece = m_boardData[row][col];
            if (piece == Player::None) continue;
            
            QPoint center = cellToPixel(row, col);
            
            if (piece == Player::Black) {
                // 黑棋 - 渐变效果
                QRadialGradient gradient(center.x() - 3, center.y() - 3, PIECE_RADIUS);
                gradient.setColorAt(0, QColor("#4a4a4a"));
                gradient.setColorAt(1, QColor("#1a1a1a"));
                painter.setBrush(gradient);
                painter.setPen(Qt::NoPen);
            } else {
                // 白棋 - 渐变效果 + 阴影
                // 先画阴影
                painter.setBrush(QColor(0, 0, 0, 30));
                painter.setPen(Qt::NoPen);
                painter.drawEllipse(center + QPoint(2, 2), PIECE_RADIUS, PIECE_RADIUS);
                
                // 再画白棋
                QRadialGradient gradient(center.x() - 3, center.y() - 3, PIECE_RADIUS);
                gradient.setColorAt(0, QColor("#ffffff"));
                gradient.setColorAt(1, QColor("#d0d0d0"));
                painter.setBrush(gradient);
                painter.setPen(QPen(QColor("#a0a0a0"), 1));
            }
            
            painter.drawEllipse(center, PIECE_RADIUS, PIECE_RADIUS);
        }
    }
}

void GameBoard::drawHoverPreview(QPainter& painter)
{
    if (!m_interactive || m_hoverCell.x() < 0 || m_hoverCell.y() < 0) {
        return;
    }
    
    int row = m_hoverCell.x();
    int col = m_hoverCell.y();
    
    if (m_boardData[row][col] != Player::None) {
        return;
    }
    
    QPoint center = cellToPixel(row, col);
    
    // 半透明预览
    QColor previewColor = (m_currentPlayer == Player::Black) 
                          ? QColor(26, 26, 26, 100) 
                          : QColor(245, 245, 245, 150);
    
    painter.setBrush(previewColor);
    painter.setPen(Qt::NoPen);
    painter.drawEllipse(center, PIECE_RADIUS - 2, PIECE_RADIUS - 2);
}

void GameBoard::drawLastMoveMarker(QPainter& painter)
{
    if (m_lastMove.x() < 0 || m_lastMove.y() < 0) {
        return;
    }
    
    QPoint center = cellToPixel(m_lastMove.x(), m_lastMove.y());
    Player piece = m_boardData[m_lastMove.x()][m_lastMove.y()];
    
    // 在最后落子位置画一个小红点
    QColor markerColor = (piece == Player::Black) ? QColor("#ff6b6b") : QColor("#e74c3c");
    painter.setBrush(markerColor);
    painter.setPen(Qt::NoPen);
    painter.drawEllipse(center, 5, 5);
}

void GameBoard::mousePressEvent(QMouseEvent *event)
{
    if (!m_interactive) {
        return;
    }
    
    if (event->button() == Qt::LeftButton) {
        QPoint cell = pixelToCell(event->pos());
        if (cell.x() >= 0 && cell.y() >= 0) {
            emit cellClicked(cell.x(), cell.y());
        }
    }
}

void GameBoard::mouseMoveEvent(QMouseEvent *event)
{
    QPoint cell = pixelToCell(event->pos());
    if (cell != m_hoverCell) {
        m_hoverCell = cell;
        update();
    }
}

void GameBoard::leaveEvent(QEvent *event)
{
    Q_UNUSED(event)
    m_hoverCell = QPoint(-1, -1);
    update();
}

} // namespace Gomoku
