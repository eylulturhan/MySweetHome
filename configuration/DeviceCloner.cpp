#include "DeviceCloner.h"

std::vector<int> DeviceCloner::cloneDevices(
    const Device& prototype,
    int quantity,
    DeviceManager& manager) {

    std::vector<int> createdIds;

    if (quantity <= 0) {
        return createdIds;
    }

    for (int i = 0; i < quantity; ++i) {
        Device* clonedDevice = prototype.clone();

        if (clonedDevice == 0) {
            continue;
        }

        // Reset runtime information
        clonedDevice->setId(0);
        clonedDevice->setActive(true);
        clonedDevice->powerOff();

        // Register the new device
        int newId = manager.addDevice(clonedDevice);

        createdIds.push_back(newId);
    }

    return createdIds;
}
