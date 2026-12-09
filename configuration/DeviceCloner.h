#ifndef DEVICE_CLONER_H
#define DEVICE_CLONER_H

#include "../devices/Device.h"
#include "../devices/DeviceManager.h"
#include <vector>

class DeviceCloner {
public:
    static std::vector<int> cloneDevices(
        const Device& prototype,
        int quantity,
        DeviceManager& manager);
};

#endif
