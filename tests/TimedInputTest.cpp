
#include <iostream>
#include <cassert>
#include <windows.h>

#include "../security/Alarm.h"
#include "../security/TimedInput.h"

int main() {
    std::cout << "MY SWEET HOME (MSH)"
              << std::endl;

    std::cout << "Timed Input Test\n"
              << std::endl;

    Alarm& alarm = Alarm::getInstance();

    // TEST 1: Waiting duration

    DWORD startTime = GetTickCount();

    TimedInput::waitSeconds(1);

    DWORD elapsed = GetTickCount() - startTime;

    assert(elapsed >= 900);

    std::cout << "[PASS] Waiting duration verified."
              << std::endl;

    // TEST 2: Zero timeout

    bool zeroTimeout =
        TimedInput::waitForAcknowledgement(0);

    assert(!zeroTimeout);

    std::cout << "[PASS] Zero timeout handled."
              << std::endl;

    // TEST 3: Manual acknowledgement

    std::cout << "\n--- ACKNOWLEDGEMENT TEST ---"
              << std::endl;

    std::cout << "Press Y within 10 seconds."
              << std::endl;

    alarm.activate();

    bool acknowledged =
        TimedInput::waitForAcknowledgement(10);

    alarm.deactivate();

    assert(acknowledged);
    assert(!alarm.isRinging());
    assert(alarm.isPoweredOn());

    std::cout << "[PASS] Alarm acknowledged "
              << "and silenced."
              << std::endl;

    // TEST 4: Timeout test

    std::cout << "\n--- TIMEOUT TEST ---"
              << std::endl;

    std::cout << "Do not press any key for 5 seconds."
              << std::endl;

    alarm.activate();

    startTime = GetTickCount();

    bool acknowledgedBeforeTimeout =
        TimedInput::waitForAcknowledgement(5);

    elapsed = GetTickCount() - startTime;

    alarm.deactivate();

    assert(!acknowledgedBeforeTimeout);
    assert(elapsed >= 4900);

    std::cout << "[PASS] Timeout handled."
              << std::endl;

    // TEST 5: Critical alarm remains powered

    assert(alarm.isPoweredOn());
    assert(!alarm.isRinging());

    std::cout << "[PASS] Alarm remains powered on."
              << std::endl;

    std::cout << "\n--- FINAL ALARM STATUS ---"
              << std::endl;

    alarm.showStatus();

    std::cout << "\nALL 5 TIMED INPUT TESTS PASSED."
              << std::endl;

    return 0;
}

