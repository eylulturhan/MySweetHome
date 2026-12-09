#include "Notification.h"
#include <iostream>

// SMS Notification

void SMSNotification::send(
    const std::string& message) {

    std::cout << "A SMS is sent ("
              << message << ")."
              << std::endl;
}

std::string SMSNotification::getName() const {
    return "SMS";
}

// Alarm Notification

void AlarmNotification::send(
    const std::string& message) {

    std::cout << "Alarm notification ("
              << message << ")."
              << std::endl;
}

std::string AlarmNotification::getName() const {
    return "Alarm";
}

// Log Notification

void LogNotification::send(
    const std::string& message) {

    std::cout << "Log notification ("
              << message << ")."
              << std::endl;
}

std::string LogNotification::getName() const {
    return "Log";
}

// Failure Observer

FailureObserver::FailureObserver(
    DeviceManager& manager)
    : deviceManager(manager),
      strategy(0) {
}

FailureObserver::~FailureObserver() {
    delete strategy;
}

void FailureObserver::setStrategy(
    INotificationStrategy* newStrategy) {

    if (strategy == newStrategy) {
        return;
    }

    delete strategy;

    strategy = newStrategy;
}

std::string FailureObserver::getStrategyName() const {
    if (strategy == 0) {
        return "None";
    }

    return strategy->getName();
}

void FailureObserver::update(
    const DeviceEvent& event) {

    if (event.type != DEVICE_FAILURE) {
        return;
    }

    Device* device = deviceManager.findDevice(
        event.deviceType,
        event.deviceId);

    if (device == 0) {
        return;
    }

    device->setActive(false);

    if (strategy != 0) {
        strategy->send(event.message);
    }
}
