#ifndef DEVICE_MANAGER_H
#define DEVICE_MANAGER_H

#include "Device.h"
#include <vector>
#include <map>

class DeviceManager {
private:
    std::vector<Device*> devices;
    std::map<DeviceType, int> nextIds;

    // Prevent accidental copying
    DeviceManager(const DeviceManager&);
    DeviceManager& operator=(const DeviceManager&);

public:
    DeviceManager();
    ~DeviceManager();

    int addDevice(Device* device);

    bool removeDevice(DeviceType type, int id);

    Device* findDevice(DeviceType type, int id);

    bool powerOnDevice(DeviceType type, int id);
    bool powerOffDevice(DeviceType type, int id);

    void powerOnByType(DeviceType type);
    void powerOffByType(DeviceType type);

    void showAllDevices() const;
    void showDevicesByType(DeviceType type) const;

    int getDeviceCount() const;
    int getDeviceCount(DeviceType type) const;
};

#endif
