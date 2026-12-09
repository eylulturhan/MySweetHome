
#include <iostream>
#include <cassert>

#include "../modes/StateManager.h"
#include "../modes/ModeManager.h"
#include "../modes/HomeModes.h"
#include "../devices/DeviceManager.h"

int main() {
    std::cout << "MY SWEET HOME (MSH)"
              << std::endl;

    std::cout << "Memento Pattern Test\n"
              << std::endl;

    StateManager stateManager;

    // TEST 1: Default state
    assert(stateManager.getCurrentState()
           == NORMAL_STATE);

    assert(stateManager.getHistorySize() == 1);

    std::cout << "[PASS] Default Normal State."
              << std::endl;

    // TEST 2: Change state
    stateManager.changeState(SLEEP_STATE);
    stateManager.changeState(HIGH_PERFORMANCE_STATE);

    assert(stateManager.getCurrentState()
           == HIGH_PERFORMANCE_STATE);

    assert(stateManager.getHistorySize() == 3);

    std::cout << "[PASS] State changes saved."
              << std::endl;

    // TEST 3: Restore previous state
    bool previous = stateManager.previousState();

    assert(previous);

    assert(stateManager.getCurrentState()
           == SLEEP_STATE);

    std::cout << "[PASS] Previous State restored."
              << std::endl;

    // TEST 4: Restore next state
    bool next = stateManager.nextState();

    assert(next);

    assert(stateManager.getCurrentState()
           == HIGH_PERFORMANCE_STATE);

    std::cout << "[PASS] Next State restored."
              << std::endl;

    // TEST 5: History boundaries
    bool unavailableNext = stateManager.nextState();

    assert(!unavailableNext);

    stateManager.previousState();
    stateManager.previousState();

    assert(stateManager.getCurrentState()
           == NORMAL_STATE);

    bool unavailablePrevious =
        stateManager.previousState();

    assert(!unavailablePrevious);

    std::cout << "[PASS] History boundaries handled."
              << std::endl;

    // TEST 6: New state after undo
    stateManager.changeState(LOW_POWER_STATE);

    assert(stateManager.getCurrentState()
           == LOW_POWER_STATE);

    assert(!stateManager.hasNextState());

    assert(stateManager.getHistorySize() == 2);

    std::cout << "[PASS] Forward history cleared."
              << std::endl;

    // TEST 7: Duplicate state prevention
    stateManager.changeState(LOW_POWER_STATE);

    assert(stateManager.getHistorySize() == 2);

    std::cout << "[PASS] Duplicate state prevented."
              << std::endl;

    // TEST 8: Mode and State independence
    DeviceManager deviceManager;
    ModeManager modeManager(deviceManager);

    modeManager.setMode(new EveningMode());

    stateManager.changeState(SLEEP_STATE);

    assert(modeManager.getCurrentModeName()
           == "Evening");

    assert(stateManager.getCurrentStateName()
           == "Sleep");

    std::cout << "[PASS] Mode and State independence."
              << std::endl;

    std::cout << "\n--- FINAL SYSTEM STATUS ---"
              << std::endl;

    std::cout << "Mode: "
              << modeManager.getCurrentModeName()
              << std::endl;

    std::cout << "State: "
              << stateManager.getCurrentStateName()
              << std::endl;

    std::cout << "\nALL 8 MEMENTO TESTS PASSED."
              << std::endl;

    return 0;
}

