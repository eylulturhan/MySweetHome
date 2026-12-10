
#ifndef EMERGENCY_HANDLER_H
#define EMERGENCY_HANDLER_H

#include "../devices/DeviceManager.h"
#include "../core/ILogger.h"

class EmergencyHandler {
private:
    EmergencyHandler* nextHandler;

    ILogger* logger;

protected:
    void forwardRequest();

    void logEvent(
        const std::string& message);

public:
    EmergencyHandler();

    virtual ~EmergencyHandler();

    void setNext(
        EmergencyHandler* handler);

    void setLogger(ILogger* logger);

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
