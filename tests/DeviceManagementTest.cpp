#include <iostream>
#include <cassert>

#include "../devices/DeviceCreator.h"
#include "../devices/DeviceManager.h"
#include "../devices/Light.h"

int main() {
    std::cout << "DEVICE MANAGEMENT TEST"
              << std::endl;

    DeviceManager manager;

    LightCreator lightCreator(
        "Chandelier", "White", 80);

    CameraCreator cameraCreator(
        "Security Camera", "1080p",
        24, true, true);

    TVCreator samsungCreator("Samsung");
    TVCreator lgCreator("LG");

    SoundCreator soundCreator;

    // TEST 1: Device creation
    manager.addDevice(lightCreator.createDevice());
    manager.addDevice(lightCreator.createDevice());
    manager.addDevice(cameraCreator.createDevice());
    manager.addDevice(samsungCreator.createDevice());
    manager.addDevice(lgCreator.createDevice());
    manager.addDevice(soundCreator.createDevice());

    assert(manager.getDeviceCount() == 6);

    std::cout << "[PASS] Device creation"
              << std::endl;

    // TEST 2: Device identification
    assert(manager.findDevice(LIGHT, 1) != 0);
    assert(manager.findDevice(CAMERA, 1) != 0);
    assert(manager.findDevice(TV, 1) != 0);

    std::cout << "[PASS] Device identification"
              << std::endl;

    // TEST 3: Power management
    bool poweredOn = manager.powerOnDevice(LIGHT, 1);
    assert(poweredOn);
    assert(manager.findDevice(LIGHT, 1)->isPoweredOn());

    bool poweredOff = manager.powerOffDevice(LIGHT, 1);
    assert(poweredOff);
    assert(!manager.findDevice(LIGHT, 1)->isPoweredOn());

    std::cout << "[PASS] Power management"
              << std::endl;

    // TEST 4: Device removal
    bool removed = manager.removeDevice(LIGHT, 1);
    assert(removed);
    assert(manager.findDevice(LIGHT, 1) == 0);
    assert(manager.getDeviceCount() == 5);

    std::cout << "[PASS] Device removal"
              << std::endl;

    // TEST 5: Unique device IDs
    int newId = manager.addDevice(
        lightCreator.createDevice());

    assert(newId == 3);
    assert(manager.getDeviceCount() == 6);

    std::cout << "[PASS] Unique device IDs"
              << std::endl;

    // TEST 6: Device failure
    Device* light = manager.findDevice(LIGHT, 2);

    assert(light != 0);

    light->setActive(false);

    assert(!light->isActive());

    bool failedPowerOn =
        manager.powerOnDevice(LIGHT, 2);

    assert(!failedPowerOn);

    std::cout << "[PASS] Device failure status"
              << std::endl;

    // TEST 7: Device configuration
    Light* configuredLight =
        dynamic_cast<Light*>(
            manager.findDevice(LIGHT, 3));

    assert(configuredLight != 0);
    assert(configuredLight->getColor() == "White");
    assert(configuredLight->getIllumination() == 80);

    std::cout << "[PASS] Device configuration"
              << std::endl;

    // TEST 8: Invalid device ID
    assert(manager.findDevice(LIGHT, 999) == 0);

    bool invalidRemoval =
        manager.removeDevice(LIGHT, 999);

    assert(!invalidRemoval);

    std::cout << "[PASS] Invalid device handling"
              << std::endl;

    std::cout << "\nALL 8 TESTS PASSED."
              << std::endl;

    return 0;
}
