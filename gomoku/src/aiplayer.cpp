#include "aiplayer.h"
#include <QRandomGenerator>
#include <limits>

namespace Gomoku {

AIPlayer::AIPlayer(QObject *parent)
    : QObject(parent)
{
}

bool AIPlayer::isValid(int row, int col) const
{
    return row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE;
}

void AIPlayer::countLine(const BoardData& board, int row, int col,
                         int dRow, int dCol, Player player,
                         int& count, int& openEnds)
{
    count = 1;
    openEnds = 0;
    
    // 正方向
    int r = row + dRow;
    int c = col + dCol;
    while (isValid(r, c) && board[r][c] == player) {
        count++;
        r += dRow;
        c += dCol;
    }
    if (isValid(r, c) && board[r][c] == Player::None) {
        openEnds++;
    }
    
    // 反方向
    r = row - dRow;
    c = col - dCol;
    while (isValid(r, c) && board[r][c] == player) {
        count++;
        r -= dRow;
        c -= dCol;
    }
    if (isValid(r, c) && board[r][c] == Player::None) {
        openEnds++;
    }
}

int AIPlayer::getScore(int count, int openEnds)
{
    if (openEnds == 0 && count < 5) {
        return 0; // 被堵死
    }
    
    switch (count) {
        case 5: return 100000;  // 五连
        case 4:
            if (openEnds == 2) return 10000;  // 活四
            if (openEnds == 1) return 1000;   // 冲四
            break;
        case 3:
            if (openEnds == 2) return 1000;   // 活三
            if (openEnds == 1) return 100;    // 眠三
            break;
        case 2:
            if (openEnds == 2) return 100;    // 活二
            if (openEnds == 1) return 10;     // 眠二
            break;
        case 1:
            if (openEnds == 2) return 10;
            if (openEnds == 1) return 1;
            break;
    }
    
    return 0;
}

int AIPlayer::evaluatePosition(const BoardData& board, int row, int col, Player player)
{
    if (board[row][col] != Player::None) {
        return -1;
    }
    
    int score = 0;
    Player opponent = getOpponent(player);
    
    // 四个方向
    const int directions[4][2] = {
        {0, 1}, {1, 0}, {1, 1}, {1, -1}
    };
    
    // 创建临时棋盘评估
    BoardData tempBoard = board;
    tempBoard[row][col] = player;
    
    for (const auto& dir : directions) {
        int count, openEnds;
        
        // 评估己方得分
        countLine(tempBoard, row, col, dir[0], dir[1], player, count, openEnds);
        score += getScore(count, openEnds);
        
        // 评估防守得分（假设对手下在这里）
        tempBoard[row][col] = opponent;
        countLine(tempBoard, row, col, dir[0], dir[1], opponent, count, openEnds);
        score += getScore(count, openEnds) * 0.9; // 防守权重略低
        
        tempBoard[row][col] = player;
    }
    
    return score;
}

QPoint AIPlayer::calculateMove(const BoardData& board, Player aiPlayer)
{
    int bestScore = -1;
    QVector<QPoint> bestMoves;
    
    // 检查棋盘是否为空
    bool isEmpty = true;
    for (int i = 0; i < BOARD_SIZE && isEmpty; ++i) {
        for (int j = 0; j < BOARD_SIZE && isEmpty; ++j) {
            if (board[i][j] != Player::None) {
                isEmpty = false;
            }
        }
    }
    
    // 如果棋盘为空，下在中心
    if (isEmpty) {
        return QPoint(BOARD_SIZE / 2, BOARD_SIZE / 2);
    }
    
    // 遍历所有空位，找最佳位置
    for (int row = 0; row < BOARD_SIZE; ++row) {
        for (int col = 0; col < BOARD_SIZE; ++col) {
            if (board[row][col] != Player::None) {
                continue;
            }
            
            // 只考虑周围有棋子的位置（优化搜索范围）
            bool hasNeighbor = false;
            for (int dr = -2; dr <= 2 && !hasNeighbor; ++dr) {
                for (int dc = -2; dc <= 2 && !hasNeighbor; ++dc) {
                    if (dr == 0 && dc == 0) continue;
                    int nr = row + dr;
                    int nc = col + dc;
                    if (isValid(nr, nc) && board[nr][nc] != Player::None) {
                        hasNeighbor = true;
                    }
                }
            }
            
            if (!hasNeighbor) continue;
            
            int score = evaluatePosition(board, row, col, aiPlayer);
            
            if (score > bestScore) {
                bestScore = score;
                bestMoves.clear();
                bestMoves.append(QPoint(row, col));
            } else if (score == bestScore) {
                bestMoves.append(QPoint(row, col));
            }
        }
    }
    
    // 从最佳位置中随机选择一个
    if (!bestMoves.isEmpty()) {
        int index = QRandomGenerator::global()->bounded(bestMoves.size());
        return bestMoves[index];
    }
    
    // 兜底：返回第一个空位
    for (int row = 0; row < BOARD_SIZE; ++row) {
        for (int col = 0; col < BOARD_SIZE; ++col) {
            if (board[row][col] == Player::None) {
                return QPoint(row, col);
            }
        }
    }
    
    return QPoint(-1, -1);
}

} // namespace Gomoku
