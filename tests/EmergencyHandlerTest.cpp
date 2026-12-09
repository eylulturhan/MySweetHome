
#include <iostream>
#include <cassert>

#include "../devices/DeviceManager.h"
#include "../devices/DeviceCreator.h"

#include "../security/Alarm.h"
#include "../security/EmergencyHandler.h"

int main() {

    std::cout << "MY SWEET HOME (MSH)"
              << std::endl;

    std::cout << "Chain of Responsibility Test\n"
              << std::endl;

    DeviceManager manager;

    LightCreator creator(
        "Chandelier", "White", 80);

    manager.addDevice(creator.createDevice());
    manager.addDevice(creator.createDevice());

    AlarmHandler alarmHandler(10);

    BlinkingLightHandler lightHandler(
        manager, 10);

    FireStationHandler fireHandler;

    alarmHandler.setNext(&lightHandler);

    lightHandler.setNext(&fireHandler);

    // TEST 1: Acknowledgement during alarm

    std::cout << "\n--- TEST 1 ---"
              << std::endl;

    std::cout << "Press Y during the alarm."
              << std::endl;

    alarmHandler.handle();

    assert(fireHandler.getCallCount() == 0);

    assert(!Alarm::getInstance().isRinging());

    assert(Alarm::getInstance().isPoweredOn());

    std::cout << "[PASS] Alarm acknowledged."
              << std::endl;

    // TEST 2: Acknowledgement during blinking

    std::cout << "\n--- TEST 2 ---"
              << std::endl;

    std::cout << "Do not press Y during the alarm."
              << std::endl;

    std::cout << "Press Y when the lights start blinking."
              << std::endl;

    alarmHandler.handle();

    assert(fireHandler.getCallCount() == 0);

    assert(!manager.findDevice(LIGHT, 1)
            ->isPoweredOn());

    assert(!manager.findDevice(LIGHT, 2)
            ->isPoweredOn());

    std::cout << "[PASS] Blinking acknowledgement."
              << std::endl;

    // TEST 3: Complete emergency chain

    std::cout << "\n--- TEST 3 ---"
              << std::endl;

    std::cout << "Do not press any key."
              << std::endl;

    alarmHandler.handle();

    assert(fireHandler.getCallCount() == 1);

    std::cout << "[PASS] Emergency chain completed."
              << std::endl;

    // TEST 4: Final alarm status

    assert(Alarm::getInstance().isPoweredOn());

    assert(!Alarm::getInstance().isRinging());

    std::cout << "[PASS] Final alarm status."
              << std::endl;

    std::cout << "\n--- FINAL DEVICE STATUS ---"
              << std::endl;

    manager.showAllDevices();

    Alarm::getInstance().showStatus();

    std::cout << "\nALL 4 EMERGENCY CHAIN TESTS PASSED."
              << std::endl;

    return 0;
}

