
#include <iostream>
#include <cassert>

#include "../devices/Light.h"
#include "../devices/Camera.h"
#include "../devices/DeviceManager.h"
#include "../configuration/DeviceCloner.h"

int main() {
    std::cout << "MY SWEET HOME (MSH)"
              << std::endl;

    std::cout << "Prototype Pattern Test\n"
              << std::endl;

    DeviceManager manager;

    // TEST 1: Clone 10 lights
    StandardLight lightPrototype(
        "Chandelier", "White", 80);

    std::vector<int> lightIds =
        DeviceCloner::cloneDevices(
            lightPrototype, 10, manager);

    assert(lightIds.size() == 10);
    assert(manager.getDeviceCount(LIGHT) == 10);

    std::cout << "[PASS] 10 lights created."
              << std::endl;

    // TEST 2: Verify light configurations
    for (int i = 1; i <= 10; ++i) {

        Light* light = dynamic_cast<Light*>(
            manager.findDevice(LIGHT, i));

        assert(light != 0);
        assert(light->getColor() == "White");
        assert(light->getIllumination() == 80);
        assert(light->getId() == i);
    }

    std::cout << "[PASS] Light configurations copied."
              << std::endl;

    // TEST 3: Clone 4 cameras
    NightVisionCamera cameraPrototype(
        "Security Camera", "1080p", 24, true);

    std::vector<int> cameraIds =
        DeviceCloner::cloneDevices(
            cameraPrototype, 4, manager);

    assert(cameraIds.size() == 4);
    assert(manager.getDeviceCount(CAMERA) == 4);

    std::cout << "[PASS] 4 cameras created."
              << std::endl;

    // TEST 4: Verify camera configurations
    for (int i = 1; i <= 4; ++i) {

        Camera* camera = dynamic_cast<Camera*>(
            manager.findDevice(CAMERA, i));

        assert(camera != 0);
        assert(camera->getFPS() == 24);
        assert(camera->getResolution() == "1080p");
        assert(camera->isMotionDetectionEnabled());
        assert(camera->isNightVisionEnabled());
    }

    std::cout << "[PASS] Camera configurations copied."
              << std::endl;

    // TEST 5: Verify independent objects
    Light* firstLight = dynamic_cast<Light*>(
        manager.findDevice(LIGHT, 1));

    Light* secondLight = dynamic_cast<Light*>(
        manager.findDevice(LIGHT, 2));

    firstLight->setColor("Red");
    firstLight->setIllumination(50);

    assert(secondLight->getColor() == "White");
    assert(secondLight->getIllumination() == 80);

    std::cout << "[PASS] Cloned devices are independent."
              << std::endl;

    // TEST 6: Verify ID continuity
    manager.removeDevice(LIGHT, 6);

    std::vector<int> newIds =
        DeviceCloner::cloneDevices(
            lightPrototype, 1, manager);

    assert(newIds.size() == 1);
    assert(newIds[0] == 11);

    std::cout << "[PASS] New light ID is 11."
              << std::endl;

    // TEST 7: Invalid quantity
    std::vector<int> invalidIds =
        DeviceCloner::cloneDevices(
            lightPrototype, 0, manager);

    assert(invalidIds.empty());

    std::cout << "[PASS] Invalid quantity handled."
              << std::endl;

    // Apply initial power configuration
    manager.powerOnByType(LIGHT);
    manager.powerOnByType(CAMERA);

    std::cout << "\n--- ALL DEVICES ---"
              << std::endl;

    manager.showAllDevices();

    std::cout << "\nTotal devices: "
              << manager.getDeviceCount()
              << std::endl;

    std::cout << "\nALL 7 PROTOTYPE TESTS PASSED."
              << std::endl;

    return 0;
}

