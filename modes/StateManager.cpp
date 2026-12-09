#include "StateManager.h"
#include <iostream>

StateManager::StateManager()
    : currentState(NORMAL_STATE) {

    history.save(createMemento());
}

StateMemento StateManager::createMemento() const {
    return StateMemento(currentState);
}

void StateManager::restoreMemento(
    const StateMemento& memento) {

    currentState = memento.getState();
}

void StateManager::changeState(
    SystemState newState) {

    if (newState == currentState) {
        return;
    }

    currentState = newState;

    history.save(createMemento());

    std::cout << "State changed to "
              << getCurrentStateName()
              << std::endl;
}

bool StateManager::previousState() {
    if (!history.canUndo()) {
        std::cout << "No previous state available."
                  << std::endl;

        return false;
    }

    restoreMemento(history.undo());

    std::cout << "State changed to "
              << getCurrentStateName()
              << std::endl;

    return true;
}

bool StateManager::nextState() {
    if (!history.canRedo()) {
        std::cout << "No next state available."
                  << std::endl;

        return false;
    }

    restoreMemento(history.redo());

    std::cout << "State changed to "
              << getCurrentStateName()
              << std::endl;

    return true;
}

SystemState StateManager::getCurrentState() const {
    return currentState;
}

std::string StateManager::getCurrentStateName() const {
    switch (currentState) {
        case NORMAL_STATE:
            return "Normal";

        case HIGH_PERFORMANCE_STATE:
            return "High Performance";

        case LOW_POWER_STATE:
            return "Low Power";

        case SLEEP_STATE:
            return "Sleep";

        default:
            return "Unknown";
    }
}

bool StateManager::hasPreviousState() const {
    return history.canUndo();
}

bool StateManager::hasNextState() const {
    return history.canRedo();
}

int StateManager::getHistorySize() const {
    return history.getHistorySize();
}
