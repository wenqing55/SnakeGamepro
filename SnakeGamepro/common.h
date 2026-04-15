#ifndef COMMON_H
#define COMMON_H

#include <SFML/Graphics.hpp>

// 方向枚举
enum class Direction {
    UP,
    DOWN,
    LEFT,
    RIGHT,
    NONE
};

// 游戏状态枚举（FSM）
enum class GameState {
    MENU,
    RUNNING,
    PAUSED,
    GAME_OVER,
    EXIT
};

// 速度档位
enum class SpeedLevel {
    LOW,
    MEDIUM,
    HIGH
};

// 全局常量
const int GRID_SIZE = 20;          // 格子大小
const int GRID_WIDTH = 30;        // 横向格子数
const int GRID_HEIGHT = 20;       // 纵向格子数
const int WINDOW_WIDTH = GRID_WIDTH * GRID_SIZE;
const int WINDOW_HEIGHT = GRID_HEIGHT * GRID_SIZE;

#endif // COMMON_H