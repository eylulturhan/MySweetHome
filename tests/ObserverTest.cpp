
#include <iostream>
#include <cassert>

#include "../security/Observer.h"

class TestObserver : public IObserver {
private:
    std::string name;
    EventType interestedEvent;
    int receivedCount;

public:
    TestObserver(const std::string& name,
                 EventType interestedEvent)
        : name(name),
          interestedEvent(interestedEvent),
          receivedCount(0) {
    }

    virtual void update(
        const DeviceEvent& event) {

        if (event.type == interestedEvent) {
            ++receivedCount;

            std::cout << name
                      << " received: "
                      << event.message
                      << std::endl;
        }
    }

    int getReceivedCount() const {
        return receivedCount;
    }
};

int main() {
    std::cout << "MY SWEET HOME (MSH)"
              << std::endl;

    std::cout << "Observer Pattern Test\n"
              << std::endl;

    TestObserver securityObserver(
        "Security Observer", MOTION_DETECTED);

    TestObserver detectionObserver(
        "Detection Observer", SMOKE_DETECTED);

    TestObserver failureObserver(
        "Failure Observer", DEVICE_FAILURE);

    EventSubject subject;

    // TEST 1: Register observers

    subject.attach(&securityObserver);
    subject.attach(&detectionObserver);
    subject.attach(&failureObserver);

    assert(subject.getObserverCount() == 3);

    std::cout << "[PASS] Observers registered."
              << std::endl;

    // TEST 2: Duplicate prevention

    subject.attach(&securityObserver);

    assert(subject.getObserverCount() == 3);

    std::cout << "[PASS] Duplicate registration prevented."
              << std::endl;

    // TEST 3: Motion event

    DeviceEvent motionEvent(
        MOTION_DETECTED,
        CAMERA,
        1,
        "Camera 1 detected motion.");

    subject.notify(motionEvent);

    assert(securityObserver.getReceivedCount() == 1);
    assert(detectionObserver.getReceivedCount() == 0);
    assert(failureObserver.getReceivedCount() == 0);

    std::cout << "[PASS] Motion event delivered."
              << std::endl;

    // TEST 4: Smoke event

    DeviceEvent smokeEvent(
        SMOKE_DETECTED,
        SMOKE_DETECTOR,
        1,
        "Smoke detected.");

    subject.notify(smokeEvent);

    assert(detectionObserver.getReceivedCount() == 1);
    assert(securityObserver.getReceivedCount() == 1);

    std::cout << "[PASS] Smoke event delivered."
              << std::endl;

    // TEST 5: Device failure

    DeviceEvent failureEvent(
        DEVICE_FAILURE,
        LIGHT,
        2,
        "Light 2 failure.");

    subject.notify(failureEvent);

    assert(failureObserver.getReceivedCount() == 1);

    std::cout << "[PASS] Failure event delivered."
              << std::endl;

    // TEST 6: Unsubscribe observer

    subject.detach(&securityObserver);

    assert(subject.getObserverCount() == 2);

    subject.notify(motionEvent);

    assert(securityObserver.getReceivedCount() == 1);

    std::cout << "[PASS] Observer detached."
              << std::endl;

    // TEST 7: Null observer protection

    subject.attach(0);

    assert(subject.getObserverCount() == 2);

    std::cout << "[PASS] Null observer ignored."
              << std::endl;

    std::cout << "\nALL 7 OBSERVER TESTS PASSED."
              << std::endl;

    return 0;
}

