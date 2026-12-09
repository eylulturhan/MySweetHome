#include "Device.h"
#include <iostream>

Device::Device(const std::string& name, DeviceType type)
    : id(0),
      name(name),
      type(type),
      poweredOn(false),
      active(true) {
}

Device::~Device() {
}

void Device::powerOn() {
    if (!active) {
        std::cout << name
                  << " is inactive and cannot be powered on."
                  << std::endl;
        return;
    }

    poweredOn = true;
}

void Device::powerOff() {
    if (isCritical()) {
        std::cout << name
                  << " is a critical device and cannot be powered off."
                  << std::endl;
        return;
    }

    poweredOn = false;
}

int Device::getId() const {
    return id;
}

std::string Device::getName() const {
    return name;
}

DeviceType Device::getType() const {
    return type;
}

bool Device::isPoweredOn() const {
    return poweredOn;
}

bool Device::isActive() const {
    return active;
}

void Device::setId(int id) {
    this->id = id;
}

void Device::setActive(bool active) {
    this->active = active;
}

bool Device::isCritical() const {
    return type == SMOKE_DETECTOR ||
           type == GAS_DETECTOR ||
           type == ALARM;
}
