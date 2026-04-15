#ifndef RENDERSYSTEM_H
#define RENDERSYSTEM_H

#include "common.h"
#include "Snake.h"
#include "Food.h"
#include <SFML/Graphics.hpp>

class RenderSystem {
private:
    sf::Font font;
    sf::Text* scoreText;
    sf::Text* menuText;
    sf::Text* pauseText;
    sf::Text* gameOverText;

    void initText();

public:
    RenderSystem();
    ~RenderSystem();
    void render(sf::RenderWindow& window, GameState state, const Snake& snake, const Food& food, int score, SpeedLevel speed);
};

#endif // RENDERSYSTEM_H