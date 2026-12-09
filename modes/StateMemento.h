#ifndef STATE_MEMENTO_H
#define STATE_MEMENTO_H

enum SystemState {
    NORMAL_STATE,
    HIGH_PERFORMANCE_STATE,
    LOW_POWER_STATE,
    SLEEP_STATE
};

class StateMemento {
private:
    SystemState savedState;

    explicit StateMemento(SystemState state)
        : savedState(state) {
    }

    SystemState getState() const {
        return savedState;
    }

    friend class StateManager;
};

#endif
