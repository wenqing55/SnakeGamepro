#ifndef GAMELOOP_H
#define GAMELOOP_H

#include "common.h"
#include "StateMachine.h"
#include "InputSystem.h"
#include "TimeSystem.h"
#include "RenderSystem.h"
#include "Snake.h"
#include "Food.h"

class GameLoop {
private:
    sf::RenderWindow window;
    StateMachine stateMachine;
    InputSystem inputSystem;
    TimeSystem timeSystem;
    RenderSystem renderSystem;
    Snake snake;
    Food food;
    int score;

    void processInput();
    void update(float deltaTime);
    void render();

public:
    GameLoop();
    void run();
};

#endif // GAMELOOP_H