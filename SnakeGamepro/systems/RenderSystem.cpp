#include "RenderSystem.h"
#include <iostream>

RenderSystem::RenderSystem() : scoreText(nullptr), menuText(nullptr), pauseText(nullptr), gameOverText(nullptr) {
    initText();
}

RenderSystem::~RenderSystem() {
    delete scoreText;
    delete menuText;
    delete pauseText;
    delete gameOverText;
}

void RenderSystem::initText() {
    // 加载字体（SFML 3.0.2需确保字体文件存在，可使用系统字体）
    bool fontLoaded = font.openFromFile("C:/Windows/Fonts/arial.ttf");
    if (!fontLoaded) {
        std::cerr << "Failed to load font! Using default font." << std::endl;
        // 即使字体加载失败，也创建Text对象，只是不会渲染文本
    }

    // 分数文本
    if (fontLoaded) {
        scoreText = new sf::Text(font);
        scoreText->setCharacterSize(24);
        scoreText->setFillColor(sf::Color::White);
        scoreText->setPosition({10, 10});
    }

    // 菜单文本
    if (fontLoaded) {
        menuText = new sf::Text(font);
        menuText->setCharacterSize(36);
        menuText->setFillColor(sf::Color::Yellow);
        menuText->setString("SNAKE GAME\nPress ENTER to Start\nPress ESC to Exit");
        menuText->setPosition({WINDOW_WIDTH/2 - menuText->getLocalBounds().size.x/2, WINDOW_HEIGHT/2 - 100});
    }

    // 暂停文本
    if (fontLoaded) {
        pauseText = new sf::Text(font);
        pauseText->setCharacterSize(36);
        pauseText->setFillColor(sf::Color::Cyan);
        pauseText->setString("PAUSED\nPress P to Resume");
        pauseText->setPosition({WINDOW_WIDTH/2 - pauseText->getLocalBounds().size.x/2, WINDOW_HEIGHT/2});
    }

    // 游戏结束文本
    if (fontLoaded) {
        gameOverText = new sf::Text(font);
        gameOverText->setCharacterSize(36);
        gameOverText->setFillColor(sf::Color::Red);
        gameOverText->setString("GAME OVER\nPress ENTER to Restart\nPress ESC to Exit");
        gameOverText->setPosition({WINDOW_WIDTH/2 - gameOverText->getLocalBounds().size.x/2, WINDOW_HEIGHT/2 - 100});
    }
}

void RenderSystem::render(sf::RenderWindow& window, GameState state, const Snake& snake, const Food& food, int score, SpeedLevel speed) {
    // 渲染蛇
    for (const auto& segment : snake.getBody()) {
        sf::RectangleShape snakeSegment(sf::Vector2f(GRID_SIZE - 1, GRID_SIZE - 1));
        snakeSegment.setFillColor(sf::Color::Green);
        snakeSegment.setPosition({static_cast<float>(segment.x * GRID_SIZE), static_cast<float>(segment.y * GRID_SIZE)});
        window.draw(snakeSegment);
    }

    // 渲染食物
    sf::RectangleShape foodShape(sf::Vector2f(GRID_SIZE - 1, GRID_SIZE - 1));
    foodShape.setFillColor(sf::Color::Red);
    foodShape.setPosition({static_cast<float>(food.getPosition().x * GRID_SIZE), static_cast<float>(food.getPosition().y * GRID_SIZE)});
    window.draw(foodShape);

    // 渲染分数
    if (scoreText) {
        scoreText->setString("Score: " + std::to_string(score) + " | Speed: " + 
            (speed == SpeedLevel::LOW ? "LOW" : (speed == SpeedLevel::MEDIUM ? "MED" : "HIGH")));
        window.draw(*scoreText);
    }

    // 根据状态渲染UI
    switch (state) {
        case GameState::MENU:
            if (menuText) window.draw(*menuText);
            break;
        case GameState::PAUSED:
            if (pauseText) window.draw(*pauseText);
            break;
        case GameState::GAME_OVER:
            if (gameOverText) window.draw(*gameOverText);
            break;
        default:
            break;
    }
}