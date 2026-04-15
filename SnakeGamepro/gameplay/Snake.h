#ifndef SNAKE_H
#define SNAKE_H

#include "common.h"
#include <vector>

struct Point {
    int x;
    int y;
    Point(int x_ = 0, int y_ = 0) : x(x_), y(y_) {}
    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }
};

class Snake {
private:
    std::vector<Point> body;
    Direction currentDirection;

public:
    Snake();
    void move();
    void grow();
    void setDirection(Direction newDir);
    Direction getCurrentDirection() const;
    Point getHeadPosition() const;
    const std::vector<Point>& getBody() const;
    bool checkWallCollision() const;
    bool checkSelfCollision() const;
    void reset();
};

#endif // SNAKE_H