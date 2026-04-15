#include "GameLoop.h"
#include <iostream>

GameLoop::GameLoop() 
    : window(sf::VideoMode({WINDOW_WIDTH, WINDOW_HEIGHT}), "Snake Game (SFML 3.0.2)"),
      score(0) {
    if (!window.isOpen()) {
        std::cerr << "Failed to create window!" << std::endl;
        return;
    }
    window.setFramerateLimit(60);  // 限制渲染帧率60FPS
    std::cout << "Window created successfully!" << std::endl;
    std::cout << "Initial state: MENU" << std::endl;
}

void GameLoop::processInput() {
    // 输入采集：仅在RUNNING状态处理方向输入，其他状态仅处理菜单/暂停/退出
    inputSystem.processInput(window, stateMachine.getCurrentState(), snake);
    
    // 处理开始游戏请求
    if (inputSystem.isStartGameRequested()) {
        stateMachine.changeState(GameState::RUNNING);
        inputSystem.resetRequests();
    }
    
    // 处理重新开始游戏请求
    if (inputSystem.isRestartGameRequested()) {
        // 重置游戏状态
        snake.reset();
        food.spawn(snake.getBody());
        score = 0;
        stateMachine.changeState(GameState::RUNNING);
        inputSystem.resetRequests();
    }
}

void GameLoop::update(float deltaTime) {
    GameState currentState = stateMachine.getCurrentState();
    
    // 仅RUNNING状态执行游戏逻辑更新
    if (currentState == GameState::RUNNING) {
        // 基于时间的更新控制（固定时间步长+deltaTime兼容）
        if (timeSystem.shouldUpdate(deltaTime)) {
            // 应用最新合法输入方向
            snake.setDirection(inputSystem.getNextDirection());
            // 更新蛇位置
            snake.move();
            
            // 碰撞检测：撞墙/撞自己
            if (snake.checkWallCollision() || snake.checkSelfCollision()) {
                stateMachine.changeState(GameState::GAME_OVER);
                return;
            }
            
            // 吃食物逻辑
            if (snake.getHeadPosition() == food.getPosition()) {
                snake.grow();
                food.spawn(snake.getBody());
                score += 10;
                // 随得分动态加速（可选）
                timeSystem.updateSpeedByScore(score);
            }
        }
    }
}

void GameLoop::render() {
    window.clear(sf::Color::Black);
    
    // 根据状态渲染对应内容
    GameState currentState = stateMachine.getCurrentState();
    renderSystem.render(window, currentState, snake, food, score, timeSystem.getCurrentSpeed());
    
    window.display();
}

void GameLoop::run() {
    sf::Clock clock;
    std::cout << "Entering game loop..." << std::endl;
    
    int frameCount = 0;
    while (window.isOpen()) {
        float deltaTime = clock.restart().asSeconds();  // 获取帧间隔时间
        
        std::cout << "Frame " << frameCount << ", State: " << static_cast<int>(stateMachine.getCurrentState()) << std::endl;
        frameCount++;
        
        processInput();    // 1. 输入采集
        update(deltaTime); // 2. 状态更新
        render();          // 3. 渲染输出
        
        // 状态机EXIT状态退出循环
        if (stateMachine.getCurrentState() == GameState::EXIT) {
            std::cout << "Exiting due to EXIT state" << std::endl;
            window.close();
        }
    }
    
    std::cout << "Game loop exited" << std::endl;
}