#ifndef I_MODE_H
#define I_MODE_H

#include "../devices/DeviceManager.h"
#include <string>

class IMode {
public:
    virtual ~IMode() {}

    virtual void apply(
        DeviceManager& manager) = 0;

    virtual void applyToDevice(
        Device& device) = 0;

    virtual std::string getName() const = 0;
};

#endif
