#include "StateHistory.h"
#include <stdexcept>

StateHistory::StateHistory()
    : currentIndex(-1) {
}

void StateHistory::save(
    const StateMemento& memento) {

    // Remove forward history after a new change
    if (currentIndex + 1 <
        static_cast<int>(history.size())) {

        history.erase(
            history.begin() + currentIndex + 1,
            history.end());
    }

    history.push_back(memento);

    currentIndex =
        static_cast<int>(history.size()) - 1;
}

bool StateHistory::canUndo() const {
    return currentIndex > 0;
}

bool StateHistory::canRedo() const {
    return currentIndex + 1 <
           static_cast<int>(history.size());
}

const StateMemento& StateHistory::undo() {
    if (!canUndo()) {
        throw std::out_of_range(
            "No previous state available.");
    }

    --currentIndex;

    return history[currentIndex];
}

const StateMemento& StateHistory::redo() {
    if (!canRedo()) {
        throw std::out_of_range(
            "No next state available.");
    }

    ++currentIndex;

    return history[currentIndex];
}

int StateHistory::getHistorySize() const {
    return static_cast<int>(history.size());
}
