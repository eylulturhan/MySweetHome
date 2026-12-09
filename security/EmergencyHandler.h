#ifndef EMERGENCY_HANDLER_H
#define EMERGENCY_HANDLER_H

#include "../devices/DeviceManager.h"

class EmergencyHandler {
private:
    EmergencyHandler* nextHandler;

protected:
    void forwardRequest();

public:
    EmergencyHandler();

    virtual ~EmergencyHandler();

    void setNext(EmergencyHandler* handler);

    virtual void handle() = 0;
};

class AlarmHandler : public EmergencyHandler {
private:
    unsigned int duration;

public:
    AlarmHandler(unsigned int duration = 10);

    virtual void handle();
};

class BlinkingLightHandler : public EmergencyHandler {
private:
    DeviceManager& deviceManager;

    unsigned int duration;

public:
    BlinkingLightHandler(
        DeviceManager& manager,
        unsigned int duration = 10);

    virtual void handle();
};

class FireStationHandler : public EmergencyHandler {
private:
    int callCount;

public:
    FireStationHandler();

    virtual void handle();

    int getCallCount() const;
};

#endif
