#ifndef SECURITY_SYSTEM_H
#define SECURITY_SYSTEM_H

#include "Observer.h"
#include "../devices/DeviceManager.h"

class SecuritySystem : public IObserver {
private:
    DeviceManager& deviceManager;

    bool enabled;

    int responseCount;

    void handleMotion(
        const DeviceEvent& event);

public:
    SecuritySystem(DeviceManager& manager);

    virtual ~SecuritySystem();

    void enable();
    void disable();

    bool isEnabled() const;

    int getResponseCount() const;

    virtual void update(
        const DeviceEvent& event);
};

#endif
