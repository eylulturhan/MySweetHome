#include "DetectionSystem.h"

#include "../configuration/SmokeDetector.h"
#include "../configuration/GasDetector.h"

#include <iostream>

DetectionSystem::DetectionSystem(
    DeviceManager& manager,
    EmergencyHandler& handler)
    : deviceManager(manager),
      emergencyHandler(handler),
      detectionCount(0) {
}

DetectionSystem::~DetectionSystem() {
}

int DetectionSystem::getDetectionCount() const {
    return detectionCount;
}

void DetectionSystem::update(
    const DeviceEvent& event) {

    if (event.type != SMOKE_DETECTED &&
        event.type != GAS_DETECTED) {

        return;
    }

    if (event.type == SMOKE_DETECTED &&
        event.deviceType != SMOKE_DETECTOR) {

        return;
    }

    if (event.type == GAS_DETECTED &&
        event.deviceType != GAS_DETECTOR) {

        return;
    }

    Device* device = deviceManager.findDevice(
        event.deviceType,
        event.deviceId);

    if (device == 0) {
        return;
    }

    if (!device->isActive() ||
        !device->isPoweredOn()) {

        return;
    }

    if (event.type == SMOKE_DETECTED) {

        SmokeDetector* smoke =
            dynamic_cast<SmokeDetector*>(device);

        if (smoke == 0 ||
            !smoke->isSmokeDetected()) {

            return;
        }

        handleDetection(event);

        smoke->resetDetection();
    }
    else {

        GasDetector* gas =
            dynamic_cast<GasDetector*>(device);

        if (gas == 0 ||
            !gas->isGasDetected()) {

            return;
        }

        handleDetection(event);

        gas->resetDetection();
    }
}

void DetectionSystem::handleDetection(
    const DeviceEvent& event) {

    ++detectionCount;

    std::cout << "\n--- DETECTION ALERT ---"
              << std::endl;

    std::cout << event.message
              << std::endl;

    emergencyHandler.handle();

    std::cout << "--- DETECTION RESPONSE COMPLETED ---"
              << std::endl;
}
