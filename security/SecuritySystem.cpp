
#include "SecuritySystem.h"
#include "Alarm.h"
#include "TimedInput.h"
#include "../devices/Camera.h"
#include <iostream>

SecuritySystem::SecuritySystem(
    DeviceManager& manager)
    : deviceManager(manager),
      enabled(false),
      responseCount(0),
      logger(0) {
}

SecuritySystem::~SecuritySystem() {
}

void SecuritySystem::setLogger(
    ILogger* logger) {

    this->logger = logger;
}

void SecuritySystem::logEvent(
    const std::string& message) {

    if (logger != 0) {
        logger->log(message);
    }
}

void SecuritySystem::enable() {

    enabled = true;

    std::cout << "Security system enabled."
              << std::endl;
}

void SecuritySystem::disable() {

    enabled = false;

    std::cout << "Security system disabled."
              << std::endl;
}

bool SecuritySystem::isEnabled() const {

    return enabled;
}

int SecuritySystem::getResponseCount() const {

    return responseCount;
}

void SecuritySystem::update(
    const DeviceEvent& event) {

    if (event.type != MOTION_DETECTED) {
        return;
    }

    if (!enabled) {
        return;
    }

    if (event.deviceType != CAMERA) {
        return;
    }

    Device* device = deviceManager.findDevice(
        CAMERA, event.deviceId);

    Camera* camera =
        dynamic_cast<Camera*>(device);

    if (camera == 0) {
        return;
    }

    if (!camera->isActive() ||
        !camera->isPoweredOn() ||
        !camera->isMotionDetectionEnabled()) {

        return;
    }

    handleMotion(event);
}

void SecuritySystem::handleMotion(
    const DeviceEvent& event) {

    ++responseCount;

    std::cout << "\n--- SECURITY ALERT ---"
              << std::endl;

    std::cout << event.message
              << std::endl;

    Alarm& alarm = Alarm::getInstance();

    alarm.activate();

    logEvent("Security alarm activated.");

    TimedInput::waitSeconds(5);

    alarm.deactivate();

    logEvent("Security alarm deactivated.");

    std::cout
        << "Turning on security lights."
        << std::endl;

    deviceManager.powerOnByType(LIGHT);

    logEvent("Security lights turned on.");

    TimedInput::waitSeconds(5);

    deviceManager.powerOffByType(LIGHT);

    logEvent("Security lights turned off.");
    std::cout
        << "A call is placed to Police."
        << std::endl;

    logEvent("Police called (simulation).");

    std::cout
        << "--- SECURITY RESPONSE COMPLETED ---\n"
        << std::endl;
}
