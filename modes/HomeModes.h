#ifndef HOME_MODES_H
#define HOME_MODES_H

#include "IMode.h"

class NormalMode : public IMode {
public:
    virtual void apply(DeviceManager& manager);
    virtual void applyToDevice(Device& device);
    virtual std::string getName() const;
};

class EveningMode : public IMode {
public:
    virtual void apply(DeviceManager& manager);
    virtual void applyToDevice(Device& device);
    virtual std::string getName() const;
};

class PartyMode : public IMode {
public:
    virtual void apply(DeviceManager& manager);
    virtual void applyToDevice(Device& device);
    virtual std::string getName() const;
};

class CinemaMode : public IMode {
public:
    virtual void apply(DeviceManager& manager);
    virtual void applyToDevice(Device& device);
    virtual std::string getName() const;
};

#endif
