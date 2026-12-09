
#include <iostream>
#include <cassert>

#include "../devices/DeviceManager.h"
#include "../configuration/DetectorFactory.h"

#include "../security/Observer.h"
#include "../security/EmergencyHandler.h"
#include "../security/DetectionSystem.h"

class TestEmergencyHandler : public EmergencyHandler {
private:
    int callCount;

public:
    TestEmergencyHandler()
        : callCount(0) {
    }

    virtual void handle() {
        ++callCount;

        std::cout << "Emergency response triggered."
                  << std::endl;
    }

    int getCallCount() const {
        return callCount;
    }
};

int main() {

    std::cout << "MY SWEET HOME (MSH)"
              << std::endl;

    std::cout << "Detection System Test\n"
              << std::endl;

    DeviceManager manager;

    StandardDetectorFactory factory;

    SmokeDetector* smoke =
        factory.createSmokeDetector(
            "S&G Detector");

    GasDetector* gas =
        factory.createGasDetector(
            "S&G Detector");

    manager.addDevice(smoke);
    manager.addDevice(gas);

    TestEmergencyHandler handler;

    DetectionSystem detection(
        manager, handler);

    EventSubject subject;

    subject.attach(&detection);

    DeviceEvent smokeEvent(
        SMOKE_DETECTED,
        SMOKE_DETECTOR,
        1,
        "Smoke detected.");

    DeviceEvent gasEvent(
        GAS_DETECTED,
        GAS_DETECTOR,
        1,
        "Gas detected.");

    // TEST 1: Initial status

    assert(detection.getDetectionCount() == 0);

    assert(smoke->isPoweredOn());
    assert(gas->isPoweredOn());

    std::cout << "[PASS] Initial detector status."
              << std::endl;

    // TEST 2: Smoke detection

    smoke->detectSmoke();

    subject.notify(smokeEvent);

    assert(detection.getDetectionCount() == 1);
    assert(handler.getCallCount() == 1);

    assert(!smoke->isSmokeDetected());

    std::cout << "[PASS] Smoke detection handled."
              << std::endl;

    // TEST 3: Gas detection

    gas->detectGas();

    subject.notify(gasEvent);

    assert(detection.getDetectionCount() == 2);
    assert(handler.getCallCount() == 2);

    assert(!gas->isGasDetected());

    std::cout << "[PASS] Gas detection handled."
              << std::endl;

    // TEST 4: Unrelated event

    DeviceEvent motionEvent(
        MOTION_DETECTED,
        CAMERA,
        1,
        "Camera motion detected.");

    subject.notify(motionEvent);

    assert(handler.getCallCount() == 2);

    std::cout << "[PASS] Unrelated event ignored."
              << std::endl;

    // TEST 5: Invalid detector

    DeviceEvent invalidEvent(
        SMOKE_DETECTED,
        SMOKE_DETECTOR,
        999,
        "Invalid detector.");

    subject.notify(invalidEvent);

    assert(handler.getCallCount() == 2);

    std::cout << "[PASS] Invalid detector ignored."
              << std::endl;

    // TEST 6: Inactive detector

    smoke->setActive(false);

    smoke->detectSmoke();

    subject.notify(smokeEvent);

    assert(handler.getCallCount() == 2);

    smoke->setActive(true);

    std::cout << "[PASS] Inactive detector ignored."
              << std::endl;

    // TEST 7: No actual detection

    subject.notify(smokeEvent);

    assert(handler.getCallCount() == 2);

    std::cout << "[PASS] False detection ignored."
              << std::endl;

    // TEST 8: Mismatched event type

    DeviceEvent mismatchedEvent(
        SMOKE_DETECTED,
        GAS_DETECTOR,
        1,
        "Mismatched event.");

    gas->detectGas();

    subject.notify(mismatchedEvent);

    assert(handler.getCallCount() == 2);

    gas->resetDetection();

    std::cout << "[PASS] Mismatched event ignored."
              << std::endl;

    // TEST 9: Critical detector protection

    manager.powerOffDevice(SMOKE_DETECTOR, 1);
    manager.powerOffDevice(GAS_DETECTOR, 1);

    assert(smoke->isPoweredOn());
    assert(gas->isPoweredOn());

    std::cout << "[PASS] Critical detector protection."
              << std::endl;

    subject.detach(&detection);

    std::cout << "\n--- FINAL DETECTOR STATUS ---"
              << std::endl;

    manager.showAllDevices();

    std::cout << "\nTotal emergency responses: "
              << handler.getCallCount()
              << std::endl;

    std::cout << "\nALL 9 DETECTION TESTS PASSED."
              << std::endl;

    return 0;
}

