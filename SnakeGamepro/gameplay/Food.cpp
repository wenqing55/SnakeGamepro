#include "Food.h"
#include <algorithm>

Food::Food() {
    std::random_device rd;
    rng.seed(rd());
    spawn({});  // 初始生成食物
}

void Food::spawn(const std::vector<Point>& snakeBody) {
    std::uniform_int_distribution<int> distX(0, GRID_WIDTH - 1);
    std::uniform_int_distribution<int> distY(0, GRID_HEIGHT - 1);

    // 确保食物不生成在蛇身上
    do {
        position.x = distX(rng);
        position.y = distY(rng);
    } while (std::find(snakeBody.begin(), snakeBody.end(), position) != snakeBody.end());
}

Point Food::getPosition() const {
    return position;
}