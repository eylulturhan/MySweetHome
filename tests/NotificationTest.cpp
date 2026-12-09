
#include <iostream>
#include <cassert>

#include "../devices/DeviceCreator.h"
#include "../devices/DeviceManager.h"
#include "../security/Observer.h"
#include "../security/Notification.h"

class TestNotification : public INotificationStrategy {
private:
    int count;
    std::string lastMessage;

public:
    TestNotification()
        : count(0) {
    }

    virtual void send(
        const std::string& message) {

        ++count;
        lastMessage = message;
    }

    virtual std::string getName() const {
        return "Test";
    }

    int getCount() const {
        return count;
    }

    std::string getLastMessage() const {
        return lastMessage;
    }
};

int main() {
    std::cout << "MY SWEET HOME (MSH)"
              << std::endl;

    std::cout << "Notification Strategy Test\n"
              << std::endl;

    DeviceManager manager;

    LightCreator creator(
        "Chandelier", "White", 80);

    manager.addDevice(creator.createDevice());
    manager.addDevice(creator.createDevice());

    manager.powerOnByType(LIGHT);

    FailureObserver failureObserver(manager);

    EventSubject subject;

    subject.attach(&failureObserver);

    Device* light = manager.findDevice(LIGHT, 2);

    assert(light != 0);

    DeviceEvent failureEvent(
        DEVICE_FAILURE,
        LIGHT,
        2,
        "Light 2 failure");

    // TEST 1: SMS Notification

    failureObserver.setStrategy(
        new SMSNotification());

    assert(failureObserver.getStrategyName()
           == "SMS");

    subject.notify(failureEvent);

    assert(!light->isActive());

    std::cout << "[PASS] SMS notification and "
              << "device failure status."
              << std::endl;

    // TEST 2: Alarm Notification

    light->setActive(true);

    failureObserver.setStrategy(
        new AlarmNotification());

    assert(failureObserver.getStrategyName()
           == "Alarm");

    subject.notify(failureEvent);

    assert(!light->isActive());

    std::cout << "[PASS] Alarm notification."
              << std::endl;

    // TEST 3: Log Notification

    light->setActive(true);

    failureObserver.setStrategy(
        new LogNotification());

    assert(failureObserver.getStrategyName()
           == "Log");

    subject.notify(failureEvent);

    assert(!light->isActive());

    std::cout << "[PASS] Log notification."
              << std::endl;

    // TEST 4: Verify actual strategy invocation

    TestNotification* testStrategy =
        new TestNotification();

    failureObserver.setStrategy(testStrategy);

    subject.notify(failureEvent);

    assert(testStrategy->getCount() == 1);

    assert(testStrategy->getLastMessage()
           == "Light 2 failure");

    std::cout << "[PASS] Strategy invocation verified."
              << std::endl;

    // TEST 5: Ignore unrelated events

    light->setActive(true);

    DeviceEvent motionEvent(
        MOTION_DETECTED,
        CAMERA,
        1,
        "Camera motion detected");

    subject.notify(motionEvent);

    assert(light->isActive());
    assert(testStrategy->getCount() == 1);

    std::cout << "[PASS] Unrelated event ignored."
              << std::endl;

    // TEST 6: Invalid device handling

    DeviceEvent invalidEvent(
        DEVICE_FAILURE,
        LIGHT,
        999,
        "Unknown device failure");

    subject.notify(invalidEvent);

    assert(testStrategy->getCount() == 1);

    std::cout << "[PASS] Invalid device ignored."
              << std::endl;

    // TEST 7: Optional notification

    failureObserver.setStrategy(0);

    assert(failureObserver.getStrategyName()
           == "None");

    subject.notify(failureEvent);

    assert(!light->isActive());

    std::cout << "[PASS] Optional notification."
              << std::endl;

    // TEST 8: Power off failed device

    bool poweredOff =
        manager.powerOffDevice(LIGHT, 2);

    assert(poweredOff);
    assert(!light->isPoweredOn());

    std::cout << "[PASS] Failed device powered off."
              << std::endl;

    std::cout << "\n--- FINAL DEVICE STATUS ---"
              << std::endl;

    manager.showAllDevices();

    subject.detach(&failureObserver);

    std::cout << "\nALL 8 NOTIFICATION TESTS PASSED."
              << std::endl;

    return 0;
}

