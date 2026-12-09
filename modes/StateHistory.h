#ifndef STATE_HISTORY_H
#define STATE_HISTORY_H

#include "StateMemento.h"
#include <vector>

class StateHistory {
private:
    std::vector<StateMemento> history;
    int currentIndex;

public:
    StateHistory();

    void save(const StateMemento& memento);

    bool canUndo() const;
    bool canRedo() const;

    const StateMemento& undo();
    const StateMemento& redo();

    int getHistorySize() const;
};

#endif
