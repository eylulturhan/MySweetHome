#ifndef NOTIFICATION_H
#define NOTIFICATION_H

#include "Observer.h"
#include "../devices/DeviceManager.h"
#include <string>

class INotificationStrategy {
public:
    virtual ~INotificationStrategy() {}

    virtual void send(
        const std::string& message) = 0;

    virtual std::string getName() const = 0;
};

class SMSNotification : public INotificationStrategy {
public:
    virtual void send(
        const std::string& message);

    virtual std::string getName() const;
};

class AlarmNotification : public INotificationStrategy {
public:
    virtual void send(
        const std::string& message);

    virtual std::string getName() const;
};

class LogNotification : public INotificationStrategy {
public:
    virtual void send(
        const std::string& message);

    virtual std::string getName() const;
};

class FailureObserver : public IObserver {
private:
    DeviceManager& deviceManager;

    INotificationStrategy* strategy;

    FailureObserver(const FailureObserver&);
    FailureObserver& operator=(const FailureObserver&);

public:
    FailureObserver(DeviceManager& manager);
    virtual ~FailureObserver();

    void setStrategy(
        INotificationStrategy* newStrategy);

    std::string getStrategyName() const;

    virtual void update(
        const DeviceEvent& event);
};

#endif
