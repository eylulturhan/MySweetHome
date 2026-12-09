
#include <iostream>
#include <cassert>
#include <cstdio>

#include "core/SmartHome.h"
#include "devices/Light.h"
#include "devices/Camera.h"

int main() {

    std::cout << "MY SWEET HOME (MSH)"
              << std::endl;

    std::cout << "Facade Integration Test\n"
              << std::endl;

    std::remove("IntegrationTest.log");

    SmartHome home("IntegrationTest.log");

    // TEST 1: System startup

    bool started = home.start();

    assert(started);
    assert(home.isRunning());

    assert(home.getCurrentModeName() == "Normal");
    assert(home.getCurrentStateName() == "Normal");

    assert(home.getDeviceCount() == 2);

    std::cout << "[PASS] System startup."
              << std::endl;

    // TEST 2: Prototype integration

    StandardLight lightPrototype(
        "Chandelier", "White", 80);

    std::vector<int> lightIds =
        home.cloneDevices(lightPrototype, 10);

    assert(lightIds.size() == 10);

    assert(home.findDevice(LIGHT, 1)
           ->isPoweredOn());

    std::cout << "[PASS] Prototype integration."
              << std::endl;

    // TEST 3: Camera integration

    NightVisionCamera cameraPrototype(
        "Security Camera", "1080p", 24, true);

    std::vector<int> cameraIds =
        home.cloneDevices(cameraPrototype, 4);

    assert(cameraIds.size() == 4);

    assert(home.findDevice(CAMERA, 1)
           ->isPoweredOn());

    std::cout << "[PASS] Camera integration."
              << std::endl;

    // TEST 4: Abstract Factory integration

    home.addDetectors("S&G Detector");

    assert(home.findDevice(
        SMOKE_DETECTOR, 1) != 0);

    assert(home.findDevice(
        GAS_DETECTOR, 1) != 0);

    std::cout << "[PASS] Abstract Factory integration."
              << std::endl;

    // TEST 5: TV integration

    TVCreator tvCreator("Samsung");

    int tvId = home.addDevice(
        tvCreator.createDevice());

    assert(tvId == 1);

    assert(!home.findDevice(TV, 1)
            ->isPoweredOn());

    std::cout << "[PASS] TV integration."
              << std::endl;

    // TEST 6: Mode integration

    home.changeMode('P');

    assert(home.getCurrentModeName()
           == "Party");

    assert(home.findDevice(SOUND_SYSTEM, 1)
           ->isPoweredOn());

    home.changeMode('E');

    assert(!home.findDevice(LIGHT, 1)
            ->isPoweredOn());

    assert(!home.findDevice(SOUND_SYSTEM, 1)
            ->isPoweredOn());

    std::cout << "[PASS] Mode integration."
              << std::endl;

    // TEST 7: Memento integration

    home.changeState(SLEEP_STATE);

    home.changeState(HIGH_PERFORMANCE_STATE);

    bool previous = home.previousState();

    assert(previous);

    assert(home.getCurrentStateName()
           == "Sleep");

    assert(home.getCurrentModeName()
           == "Evening");

    std::cout << "[PASS] State integration."
              << std::endl;

    // TEST 8: Failure integration

    home.setNotification('S');

    bool failed =
        home.simulateFailure(LIGHT, 2);

    assert(failed);

    assert(!home.findDevice(LIGHT, 2)
            ->isActive());

    std::cout << "[PASS] Failure integration."
              << std::endl;

    // TEST 9: Device removal

    bool removed2 =
        home.removeDevice(LIGHT, 2);

    bool removed6 =
        home.removeDevice(LIGHT, 6);

    assert(removed2);
    assert(removed6);

    assert(home.findDevice(LIGHT, 2) == 0);

    std::cout << "[PASS] Device removal."
              << std::endl;

    // TEST 10: Adapter integration

    int adapterId = home.addDevice(
        new LightAdapter(
            "Chinese Light", "White", 80));

    assert(adapterId == 11);

    bool poweredOn =
        home.powerOnDevice(LIGHT, 11);

    assert(poweredOn);

    LightAdapter* adapter =
        dynamic_cast<LightAdapter*>(
            home.findDevice(LIGHT, 11));

    assert(adapter != 0);
    assert(adapter->isConnectorActive());

    std::cout << "[PASS] Adapter integration."
              << std::endl;

    // TEST 11: Security management

    home.enableSecurity();

    assert(home.isSecurityEnabled());

    home.disableSecurity();

    assert(!home.isSecurityEnabled());

    std::cout << "[PASS] Security management."
              << std::endl;

    // TEST 12: Critical device protection

    home.powerOffDevice(SMOKE_DETECTOR, 1);

    assert(home.findDevice(SMOKE_DETECTOR, 1)
           ->isPoweredOn());

    assert(Alarm::getInstance().isPoweredOn());

    std::cout << "[PASS] Critical device protection."
              << std::endl;

    home.showStatus();

    // TEST 13: System shutdown

    home.shutdown();

    assert(!home.isRunning());

    std::cout << "[PASS] System shutdown."
              << std::endl;

    std::cout << "\nALL 13 FACADE TESTS PASSED."
              << std::endl;

    return 0;
}
