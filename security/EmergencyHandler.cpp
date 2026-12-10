#include "EmergencyHandler.h"
#include "Alarm.h"
#include "TimedInput.h"
#include <iostream>

// Base Handler

EmergencyHandler::EmergencyHandler()
    : nextHandler(0) {
}

EmergencyHandler::~EmergencyHandler() {
}

void EmergencyHandler::setNext(
    EmergencyHandler* handler) {

    nextHandler = handler;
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

    bool acknowledged =
        TimedInput::waitForAcknowledgement(
            duration);

    alarm.deactivate();

    if (acknowledged) {

        std::cout
            << "Emergency acknowledged. "
            << "Response stopped."
            << std::endl;

        return;
    }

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

    for (unsigned int i = 0;
         i < duration; ++i) {

        if (i % 2 == 0) {

            deviceManager.powerOnByType(LIGHT);

            std::cout
                << "Emergency lights ON"
                << std::endl;
        }
        else {

            deviceManager.powerOffByType(LIGHT);

            std::cout
                << "Emergency lights OFF"
                << std::endl;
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

            return;
        }
    }

    deviceManager.powerOffByType(LIGHT);

    std::cout
        << "Emergency light acknowledgement timeout."
        << std::endl;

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
}

int FireStationHandler::getCallCount() const {

    return callCount;
}
