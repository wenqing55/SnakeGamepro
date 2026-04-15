#include "InputSystem.h"

InputSystem::InputSystem() : nextDirection(Direction::RIGHT), currentDirection(Direction::RIGHT), startGameRequested(false), restartGameRequested(false) {}

bool InputSystem::isOpposite(Direction dir1, Direction dir2) const {
    // 严格判断180°反向
    if ((dir1 == Direction::UP && dir2 == Direction::DOWN) ||
        (dir1 == Direction::DOWN && dir2 == Direction::UP) ||
        (dir1 == Direction::LEFT && dir2 == Direction::RIGHT) ||
        (dir1 == Direction::RIGHT && dir2 == Direction::LEFT)) {
        return true;
    }
    return false;
}

bool InputSystem::isInputValid(Direction input, Direction current) const {
    // 非法输入过滤：180°反向直接忽略
    return !isOpposite(input, current);
}

void InputSystem::processInput(sf::RenderWindow& window, GameState currentState, const Snake& snake) {
    currentDirection = snake.getCurrentDirection();
    Direction tempNext = nextDirection;  // 初始为上一次的方向，而不是当前方向
    startGameRequested = false;
    restartGameRequested = false;

    // 事件轮询：同一帧内处理所有输入，仅保留最后一个合法方向
    while (const std::optional<sf::Event> event = window.pollEvent()) {
        // 窗口关闭事件
        if (event->is<sf::Event::Closed>()) {
            window.close();
            return;
        }

        // 仅RUNNING状态处理方向输入
        if (currentState == GameState::RUNNING && event->is<sf::Event::KeyPressed>()) {
            const auto* keyEvent = event->getIf<sf::Event::KeyPressed>();
            if (keyEvent) {
                Direction inputDir = Direction::NONE;

                // 方向键映射
                switch (keyEvent->code) {
                    case sf::Keyboard::Key::Up:
                        inputDir = Direction::UP;
                        break;
                    case sf::Keyboard::Key::Down:
                        inputDir = Direction::DOWN;
                        break;
                    case sf::Keyboard::Key::Left:
                        inputDir = Direction::LEFT;
                        break;
                    case sf::Keyboard::Key::Right:
                        inputDir = Direction::RIGHT;
                        break;
                    default:
                        break;
                }

                // 最新合法输入覆盖策略：仅合法方向才覆盖
                if (inputDir != Direction::NONE && isInputValid(inputDir, currentDirection)) {
                    tempNext = inputDir;  // 同一帧内最后一个合法方向生效
                }
            }
        }

        // 全局状态控制输入（与状态绑定）
        if (event->is<sf::Event::KeyPressed>()) {
            const auto* keyEvent = event->getIf<sf::Event::KeyPressed>();
            if (keyEvent) {
                switch (keyEvent->code) {
                    case sf::Keyboard::Key::Escape:
                        // RUNNING→PAUSED，PAUSED→RUNNING，其他状态→EXIT
                        if (currentState == GameState::RUNNING) {
                            // 暂停状态由外部StateMachine处理
                        } else if (currentState == GameState::PAUSED) {
                            // 恢复运行
                        } else {
                            window.close();
                        }
                        break;
                    case sf::Keyboard::Key::P:
                        // 暂停/恢复
                        break;
                    case sf::Keyboard::Key::Enter:
                        if (currentState == GameState::MENU) {
                            startGameRequested = true;
                        } else if (currentState == GameState::GAME_OVER) {
                            restartGameRequested = true;
                        }
                        break;
                    default:
                        break;
                }
            }
        }
    }

    nextDirection = tempNext;  // 应用最终方向
}

Direction InputSystem::getNextDirection() const {
    return nextDirection;
}

void InputSystem::resetInput(Direction initialDir) {
    currentDirection = initialDir;
    nextDirection = initialDir;
    startGameRequested = false;
    restartGameRequested = false;
}

bool InputSystem::isStartGameRequested() const {
    return startGameRequested;
}

bool InputSystem::isRestartGameRequested() const {
    return restartGameRequested;
}

void InputSystem::resetRequests() {
    startGameRequested = false;
    restartGameRequested = false;
}