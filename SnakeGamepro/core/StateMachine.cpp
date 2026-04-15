#include "StateMachine.h"

StateMachine::StateMachine() : currentState(GameState::MENU) {}

GameState StateMachine::getCurrentState() const {
    return currentState;
}

bool StateMachine::isStateTransitionValid(GameState from, GameState to) const {
    // 严格遵循状态转换规则：MENU→RUNNING→PAUSED→GAME_OVER→EXIT
    switch (from) {
        case GameState::MENU:
            return to == GameState::RUNNING || to == GameState::EXIT;
        case GameState::RUNNING:
            return to == GameState::PAUSED || to == GameState::GAME_OVER || to == GameState::EXIT;
        case GameState::PAUSED:
            return to == GameState::RUNNING || to == GameState::EXIT;
        case GameState::GAME_OVER:
            return to == GameState::MENU || to == GameState::RUNNING || to == GameState::EXIT;
        case GameState::EXIT:
            return false;
        default:
            return false;
    }
}

void StateMachine::changeState(GameState newState) {
    if (isStateTransitionValid(currentState, newState)) {
        currentState = newState;
    }
}