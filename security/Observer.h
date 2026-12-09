#ifndef OBSERVER_H
#define OBSERVER_H

#include "../devices/Device.h"
#include <vector>
#include <string>

enum EventType {
    MOTION_DETECTED,
    SMOKE_DETECTED,
    GAS_DETECTED,
    DEVICE_FAILURE
};

struct DeviceEvent {
    EventType type;
    DeviceType deviceType;
    int deviceId;
    std::string message;

    DeviceEvent(EventType type,
                DeviceType deviceType,
                int deviceId,
                const std::string& message)
        : type(type),
          deviceType(deviceType),
          deviceId(deviceId),
          message(message) {
    }
};

class IObserver {
public:
    virtual ~IObserver() {}

    virtual void update(
        const DeviceEvent& event) = 0;
};

class EventSubject {
private:
    std::vector<IObserver*> observers;

    EventSubject(const EventSubject&);
    EventSubject& operator=(const EventSubject&);

public:
    EventSubject();

    void attach(IObserver* observer);
    void detach(IObserver* observer);

    void notify(const DeviceEvent& event);

    int getObserverCount() const;
};

#endif
