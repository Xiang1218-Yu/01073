#ifndef TYPES_H
#define TYPES_H

#include <QPoint>
#include <QVector>

namespace Gomoku {

// 棋盘大小
constexpr int BOARD_SIZE = 15;

// 格子大小（像素）
constexpr int CELL_SIZE = 40;

// 棋子半径
constexpr int PIECE_RADIUS = 18;

// 棋盘边距
constexpr int BOARD_MARGIN = 30;

// 玩家枚举
enum class Player {
    None = 0,
    Black = 1,
    White = 2
};

// 游戏模式
enum class GameMode {
    PVP,    // 人人对战
    PVE     // 人机对战
};

// 游戏状态
enum class GameStatus {
    NotStarted,
    Playing,
    BlackWin,
    WhiteWin,
    Draw
};

// 落子记录
struct Move {
    int row;
    int col;
    Player player;
    
    Move(int r = -1, int c = -1, Player p = Player::None)
        : row(r), col(c), player(p) {}
};

// 棋盘状态类型
using BoardData = QVector<QVector<Player>>;

// 获取对手
inline Player getOpponent(Player p) {
    if (p == Player::Black) return Player::White;
    if (p == Player::White) return Player::Black;
    return Player::None;
}

// 玩家名称
inline QString playerName(Player p) {
    switch (p) {
        case Player::Black: return "黑棋";
        case Player::White: return "白棋";
        default: return "无";
    }
}

inline QString gameStatusName(GameStatus s) {
    switch (s) {
        case GameStatus::NotStarted: return "未开始";
        case GameStatus::Playing: return "进行中";
        case GameStatus::BlackWin: return "黑棋胜";
        case GameStatus::WhiteWin: return "白棋胜";
        case GameStatus::Draw: return "平局";
        default: return "未知";
    }
}

} // namespace Gomoku

#endif // TYPES_H
