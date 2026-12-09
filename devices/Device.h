#ifndef DEVICE_H
#define DEVICE_H

#include <string>

enum DeviceType {
    LIGHT,
    CAMERA,
    TV,
    SMOKE_DETECTOR,
    GAS_DETECTOR,
    SOUND_SYSTEM,
    ALARM
};

class Device {
protected:
    int id;
    std::string name;
    DeviceType type;
    bool poweredOn;
    bool active;

public:
    Device(const std::string& name, DeviceType type);
    virtual ~Device();

    virtual void powerOn();
    virtual void powerOff();

    virtual void showStatus() const = 0;
    virtual Device* clone() const = 0;

    int getId() const;
    std::string getName() const;
    DeviceType getType() const;

    bool isPoweredOn() const;
    bool isActive() const;

    void setId(int id);
    void setActive(bool active);

    virtual bool isCritical() const;
};

#endif
