#ifndef STATE_MANAGER_H
#define STATE_MANAGER_H

#include "StateMemento.h"
#include "StateHistory.h"
#include <string>

class StateManager {
private:
    SystemState currentState;
    StateHistory history;

    StateMemento createMemento() const;

    void restoreMemento(
        const StateMemento& memento);

public:
    StateManager();

    void changeState(SystemState newState);

    bool previousState();
    bool nextState();

    SystemState getCurrentState() const;

    std::string getCurrentStateName() const;

    bool hasPreviousState() const;
    bool hasNextState() const;

    int getHistorySize() const;
};

#endif
