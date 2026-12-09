
#include <iostream>
#include <cassert>

#include "../devices/Light.h"
#include "../devices/DeviceManager.h"
#include "../configuration/DeviceCloner.h"
#include "../configuration/LightAdapter.h"

int main() {
    std::cout << "MY SWEET HOME (MSH)"
              << std::endl;

    std::cout << "Adapter Pattern Test\n"
              << std::endl;

    DeviceManager manager;

    // Create 10 standard lights
    StandardLight prototype(
        "Chandelier", "White", 80);

    DeviceCloner::cloneDevices(
        prototype, 10, manager);

    assert(manager.getDeviceCount(LIGHT) == 10);

    std::cout << "[PASS] 10 standard lights created."
              << std::endl;

    // Remove Light 6 and Light 2
    bool removed6 = manager.removeDevice(LIGHT, 6);
    bool removed2 = manager.removeDevice(LIGHT, 2);

    assert(removed6);
    assert(removed2);
    assert(manager.getDeviceCount(LIGHT) == 8);

    std::cout << "[PASS] Light 6 and Light 2 removed."
              << std::endl;

    // Add incompatible Chinese light using Adapter
    LightAdapter* adapter = new LightAdapter(
        "Chinese Light", "Warm White", 70);

    int newId = manager.addDevice(adapter);

    assert(newId == 11);

    std::cout << "[PASS] Chinese Light added as Light "
              << newId << std::endl;

    // Power on through the existing DeviceManager
    bool poweredOn =
        manager.powerOnDevice(LIGHT, 11);

    assert(poweredOn);
    assert(adapter->isPoweredOn());
    assert(adapter->isConnectorActive());

    std::cout << "[PASS] Adapter power on."
              << std::endl;

    // Power off through the existing DeviceManager
    bool poweredOff =
        manager.powerOffDevice(LIGHT, 11);

    assert(poweredOff);
    assert(!adapter->isPoweredOn());
    assert(!adapter->isConnectorActive());

    std::cout << "[PASS] Adapter power off."
              << std::endl;

    // Test failed device
    adapter->setActive(false);

    bool failedPowerOn =
        manager.powerOnDevice(LIGHT, 11);

    assert(!failedPowerOn);
    assert(!adapter->isConnectorActive());

    std::cout << "[PASS] Inactive adapter protection."
              << std::endl;

    // Restore device for final display
    adapter->setActive(true);
    manager.powerOnDevice(LIGHT, 11);

    std::cout << "\n--- ALL DEVICES ---"
              << std::endl;

    manager.showAllDevices();

    assert(manager.getDeviceCount() == 9);

    std::cout << "\nTotal devices: "
              << manager.getDeviceCount()
              << std::endl;

    std::cout << "\nALL 6 ADAPTER TESTS PASSED."
              << std::endl;

    return 0;
}

