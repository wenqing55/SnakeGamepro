#include "Snake.h"

Snake::Snake() : currentDirection(Direction::RIGHT) {
    // 初始蛇身：3段，位于屏幕中间
    body.emplace_back(GRID_WIDTH/2, GRID_HEIGHT/2);
    body.emplace_back(GRID_WIDTH/2 - 1, GRID_HEIGHT/2);
    body.emplace_back(GRID_WIDTH/2 - 2, GRID_HEIGHT/2);
}

void Snake::setDirection(Direction newDir) {
    if (newDir != Direction::NONE) {
        currentDirection = newDir;
    }
}

Direction Snake::getCurrentDirection() const {
    return currentDirection;
}

Point Snake::getHeadPosition() const {
    return body[0];
}

const std::vector<Point>& Snake::getBody() const {
    return body;
}

void Snake::move() {
    Point head = body[0];
    // 根据方向计算新头部
    switch (currentDirection) {
        case Direction::UP:
            head.y -= 1;
            break;
        case Direction::DOWN:
            head.y += 1;
            break;
        case Direction::LEFT:
            head.x -= 1;
            break;
        case Direction::RIGHT:
            head.x += 1;
            break;
        default:
            break;
    }

    // 插入新头部，移除尾部（未吃食物时）
    body.insert(body.begin(), head);
    body.pop_back();
}

void Snake::grow() {
    // 吃食物时不删除尾部，实现增长
    Point tail = body.back();
    body.push_back(tail);
}

bool Snake::checkWallCollision() const {
    Point head = body[0];
    return head.x < 0 || head.x >= GRID_WIDTH || head.y < 0 || head.y >= GRID_HEIGHT;
}

bool Snake::checkSelfCollision() const {
    Point head = body[0];
    for (size_t i = 1; i < body.size(); ++i) {
        if (head == body[i]) {
            return true;
        }
    }
    return false;
}

void Snake::reset() {
    body.clear();
    currentDirection = Direction::RIGHT;
    body.emplace_back(GRID_WIDTH/2, GRID_HEIGHT/2);
    body.emplace_back(GRID_WIDTH/2 - 1, GRID_HEIGHT/2);
    body.emplace_back(GRID_WIDTH/2 - 2, GRID_HEIGHT/2);
}