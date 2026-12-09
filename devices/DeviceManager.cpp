#include "DeviceManager.h"
#include <iostream>

DeviceManager::DeviceManager() {
}

DeviceManager::~DeviceManager() {
    for (unsigned int i = 0; i < devices.size(); ++i) {
        delete devices[i];
    }

    devices.clear();
}

int DeviceManager::addDevice(Device* device) {
    if (device == 0) {
        return -1;
    }

    DeviceType type = device->getType();

    int newId = ++nextIds[type];

    device->setId(newId);

    if (device->isCritical()) {
        device->powerOn();
    }

    devices.push_back(device);

    return newId;
}

Device* DeviceManager::findDevice(
    DeviceType type, int id) {

    for (unsigned int i = 0; i < devices.size(); ++i) {
        if (devices[i]->getType() == type &&
            devices[i]->getId() == id) {
            return devices[i];
        }
    }

    return 0;
}

bool DeviceManager::removeDevice(
    DeviceType type, int id) {

    for (std::vector<Device*>::iterator it =
             devices.begin();
         it != devices.end(); ++it) {

        if ((*it)->getType() == type &&
            (*it)->getId() == id) {

            if (type == ALARM ||
                type == SOUND_SYSTEM) {
                return false;
            }

            delete *it;
            devices.erase(it);

            return true;
        }
    }

    return false;
}

bool DeviceManager::powerOnDevice(
    DeviceType type, int id) {

    Device* device = findDevice(type, id);

    if (device == 0 || !device->isActive()) {
        return false;
    }

    device->powerOn();

    return device->isPoweredOn();
}

bool DeviceManager::powerOffDevice(
    DeviceType type, int id) {

    Device* device = findDevice(type, id);

    if (device == 0 || device->isCritical()) {
        return false;
    }

    device->powerOff();

    return !device->isPoweredOn();
}

void DeviceManager::powerOnByType(DeviceType type) {
    for (unsigned int i = 0; i < devices.size(); ++i) {

        if (devices[i]->getType() == type &&
            devices[i]->isActive()) {

            devices[i]->powerOn();
        }
    }
}

void DeviceManager::powerOffByType(DeviceType type) {
    for (unsigned int i = 0; i < devices.size(); ++i) {

        if (devices[i]->getType() == type &&
            !devices[i]->isCritical()) {

            devices[i]->powerOff();
        }
    }
}

void DeviceManager::showAllDevices() const {
    if (devices.empty()) {
        std::cout << "No devices found."
                  << std::endl;
        return;
    }

    for (unsigned int i = 0; i < devices.size(); ++i) {
        devices[i]->showStatus();
    }
}

void DeviceManager::showDevicesByType(
    DeviceType type) const {

    bool found = false;

    for (unsigned int i = 0; i < devices.size(); ++i) {

        if (devices[i]->getType() == type) {
            devices[i]->showStatus();
            found = true;
        }
    }

    if (!found) {
        std::cout << "No devices of this type found."
                  << std::endl;
    }
}

int DeviceManager::getDeviceCount() const {
    return static_cast<int>(devices.size());
}

int DeviceManager::getDeviceCount(
    DeviceType type) const {

    int count = 0;

    for (unsigned int i = 0; i < devices.size(); ++i) {

        if (devices[i]->getType() == type) {
            ++count;
        }
    }

    return count;
}
