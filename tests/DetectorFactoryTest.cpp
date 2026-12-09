#include <iostream>
#include <cassert>

#include "../devices/DeviceManager.h"
#include "../configuration/DetectorFactory.h"

int main() {
    std::cout << "MY SWEET HOME (MSH)"
              << std::endl;

    std::cout << "Abstract Factory Test\n"
              << std::endl;

    DeviceManager manager;

    StandardDetectorFactory factory;

    DetectorFactory* detectorFactory = &factory;

    // Create related products
    SmokeDetector* smoke =
        detectorFactory->createSmokeDetector(
            "S&G Detector");

    GasDetector* gas =
        detectorFactory->createGasDetector(
            "S&G Detector");

    // Register both products
    manager.addDevice(smoke);
    manager.addDevice(gas);

    std::cout << "--- INITIAL STATUS ---"
              << std::endl;

    manager.showAllDevices();

    assert(manager.getDeviceCount() == 2);
    assert(smoke->isPoweredOn());
    assert(gas->isPoweredOn());

    // Test critical device protection
    std::cout << "\n--- POWER OFF TEST ---"
              << std::endl;

    bool smokeOff =
        manager.powerOffDevice(SMOKE_DETECTOR, 1);

    bool gasOff =
        manager.powerOffDevice(GAS_DETECTOR, 1);

    assert(!smokeOff);
    assert(!gasOff);

    assert(smoke->isPoweredOn());
    assert(gas->isPoweredOn());

    std::cout << "[PASS] Critical devices cannot "
              << "be powered off."
              << std::endl;

    // Simulate detection
    smoke->detectSmoke();
    gas->detectGas();

    std::cout << "\n--- DETECTION TEST ---"
              << std::endl;

    assert(smoke->isSmokeDetected());
    assert(gas->isGasDetected());

    manager.showAllDevices();

    // Reset detection
    smoke->resetDetection();
    gas->resetDetection();

    assert(!smoke->isSmokeDetected());
    assert(!gas->isGasDetected());

    std::cout << "\n--- RESET STATUS ---"
              << std::endl;

    manager.showAllDevices();

    std::cout << "\nALL DETECTOR TESTS PASSED."
              << std::endl;

    return 0;
}

