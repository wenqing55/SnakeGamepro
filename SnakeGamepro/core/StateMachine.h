#ifndef STATEMACHINE_H
#define STATEMACHINE_H

#include "common.h"

class StateMachine {
private:
    GameState currentState;

public:
    StateMachine();
    GameState getCurrentState() const;
    void changeState(GameState newState);
    bool isStateTransitionValid(GameState from, GameState to) const;
};

#endif // STATEMACHINE_H