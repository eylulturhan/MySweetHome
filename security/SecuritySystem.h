
#ifndef SECURITY_SYSTEM_H
#define SECURITY_SYSTEM_H

#include "Observer.h"
#include "../devices/DeviceManager.h"
#include "../core/ILogger.h"

class SecuritySystem : public IObserver {
private:
    DeviceManager& deviceManager;

    bool enabled;

    int responseCount;

    ILogger* logger;

    void handleMotion(
        const DeviceEvent& event);

    void logEvent(
        const std::string& message);

public:
    SecuritySystem(DeviceManager& manager);

    virtual ~SecuritySystem();

    void setLogger(ILogger* logger);

    void enable();

    void disable();

    bool isEnabled() const;

    int getResponseCount() const;

    virtual void update(
        const DeviceEvent& event);
};

#endif
