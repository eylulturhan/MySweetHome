
#include "EmergencyHandler.h"
#include "Alarm.h"
#include "TimedInput.h"
#include <iostream>

// Base Handler

EmergencyHandler::EmergencyHandler()
    : nextHandler(0),
      logger(0) {
}

EmergencyHandler::~EmergencyHandler() {
}

void EmergencyHandler::setNext(
    EmergencyHandler* handler) {

    nextHandler = handler;
}

void EmergencyHandler::setLogger(
    ILogger* logger) {

    this->logger = logger;
}

void EmergencyHandler::logEvent(
    const std::string& message) {

    if (logger != 0) {
        logger->log(message);
    }
}

void EmergencyHandler::forwardRequest() {

    if (nextHandler != 0) {
        nextHandler->handle();
    }
}

// Alarm Handler

AlarmHandler::AlarmHandler(
    unsigned int duration)
    : duration(duration) {
}

void AlarmHandler::handle() {

    std::cout << "\n--- EMERGENCY ALARM ---"
              << std::endl;

    Alarm& alarm = Alarm::getInstance();

    alarm.activate();

    logEvent("Emergency alarm activated.");

    bool acknowledged =
        TimedInput::waitForAcknowledgement(
            duration);

    alarm.deactivate();

    if (acknowledged) {

        logEvent("Emergency alarm acknowledged.");

        logEvent("Emergency alarm deactivated.");

        std::cout
            << "Emergency acknowledged. "
            << "Response stopped."
            << std::endl;

        logEvent("Emergency response stopped.");

        return;
    }

    logEvent("Alarm acknowledgement timeout.");

    logEvent("Emergency alarm deactivated.");

    forwardRequest();
}

// Blinking Light Handler

BlinkingLightHandler::BlinkingLightHandler(
    DeviceManager& manager,
    unsigned int duration)
    : deviceManager(manager),
      duration(duration) {
}

void BlinkingLightHandler::handle() {

    std::cout << "\n--- EMERGENCY LIGHTS ---"
              << std::endl;

    std::cout
        << "Press Y to stop emergency blinking."
        << std::endl;

    logEvent("Emergency blinking started.");

    for (unsigned int i = 0;
         i < duration; ++i) {

        if (i % 2 == 0) {

            deviceManager.powerOnByType(LIGHT);

            std::cout << "Emergency lights ON"
                      << std::endl;

            logEvent("Emergency lights ON.");
        }
        else {

            deviceManager.powerOffByType(LIGHT);

            std::cout << "Emergency lights OFF"
                      << std::endl;

            logEvent("Emergency lights OFF.");
        }

        bool acknowledged =
            TimedInput::waitForAcknowledgement(
                1, false, false);

        if (acknowledged) {

            deviceManager.powerOffByType(LIGHT);

            std::cout
                << "Emergency acknowledged. "
                << "Blinking stopped."
                << std::endl;

            logEvent(
                "Emergency blinking acknowledged.");

            logEvent(
                "Emergency blinking stopped.");

            return;
        }
    }

    deviceManager.powerOffByType(LIGHT);

    std::cout
        << "Emergency light acknowledgement timeout."
        << std::endl;

    logEvent("Emergency blinking timeout.");

    forwardRequest();
}

// Fire Station Handler

FireStationHandler::FireStationHandler()
    : callCount(0) {
}

void FireStationHandler::handle() {

    ++callCount;

    std::cout
        << "\nFire station is called "
        << "(simulation)."
        << std::endl;

    logEvent(
        "Fire station called (simulation).");
}

int FireStationHandler::getCallCount() const {

    return callCount;
}
