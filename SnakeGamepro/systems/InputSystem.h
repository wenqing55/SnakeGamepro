#ifndef INPUTSYSTEM_H
#define INPUTSYSTEM_H

#include "common.h"
#include "Snake.h"
#include <SFML/Window/Event.hpp>

class InputSystem {
private:
    Direction nextDirection;
    Direction currentDirection;
    bool startGameRequested;
    bool restartGameRequested;

    bool isOpposite(Direction dir1, Direction dir2) const;  // 180°反向判断
    bool isInputValid(Direction input, Direction current) const;

public:
    InputSystem();
    void processInput(sf::RenderWindow& window, GameState currentState, const Snake& snake);
    Direction getNextDirection() const;
    void resetInput(Direction initialDir);
    bool isStartGameRequested() const;
    bool isRestartGameRequested() const;
    void resetRequests();
};

#endif // INPUTSYSTEM_H