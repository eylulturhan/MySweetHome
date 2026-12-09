
#include <iostream>
#include <cassert>
#include <stdexcept>

#include "../security/Alarm.h"

int main() {
    std::cout << "MY SWEET HOME (MSH)"
              << std::endl;

    std::cout << "Singleton Pattern Test\n"
              << std::endl;

    // TEST 1: Single instance

    Alarm& alarm1 = Alarm::getInstance();
    Alarm& alarm2 = Alarm::getInstance();

    assert(&alarm1 == &alarm2);

    std::cout << "Alarm 1 address: "
              << &alarm1 << std::endl;

    std::cout << "Alarm 2 address: "
              << &alarm2 << std::endl;

    std::cout << "[PASS] Single alarm instance."
              << std::endl;

    // TEST 2: Initial status

    assert(alarm1.isPoweredOn());
    assert(!alarm1.isRinging());

    std::cout << "[PASS] Initial alarm status."
              << std::endl;

    // TEST 3: Alarm activation

    alarm1.activate();

    assert(alarm1.isRinging());
    assert(alarm2.isRinging());

    std::cout << "[PASS] Shared alarm activation."
              << std::endl;

    // TEST 4: Alarm deactivation

    alarm2.deactivate();

    assert(!alarm1.isRinging());
    assert(alarm1.isPoweredOn());

    std::cout << "[PASS] Alarm deactivation."
              << std::endl;

    // TEST 5: Critical device protection

    alarm1.powerOff();

    assert(alarm1.isPoweredOn());

    std::cout << "[PASS] Critical alarm protection."
              << std::endl;

    // TEST 6: Clone prevention

    Device* device = &alarm1;
    bool clonePrevented = false;

    try {
        Device* copy = device->clone();
        delete copy;
    }
    catch (const std::logic_error&) {
        clonePrevented = true;
    }

    assert(clonePrevented);

    std::cout << "[PASS] Singleton clone prevented."
              << std::endl;

    std::cout << "\n--- FINAL ALARM STATUS ---"
              << std::endl;

    alarm1.showStatus();

    std::cout << "\nALL 6 SINGLETON TESTS PASSED."
              << std::endl;

    return 0;
}

