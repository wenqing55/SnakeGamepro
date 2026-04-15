#ifndef FOOD_H
#define FOOD_H

#include "common.h"
#include "Snake.h"
#include <random>

class Food {
private:
    Point position;
    std::mt19937 rng;

public:
    Food();
    void spawn(const std::vector<Point>& snakeBody);
    Point getPosition() const;
};

#endif // FOOD_H