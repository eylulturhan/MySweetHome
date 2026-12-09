
#include <iostream>
#include <cassert>

#include "../devices/DeviceManager.h"
#include "../devices/DeviceCreator.h"
#include "../devices/Camera.h"

#include "../security/Observer.h"
#include "../security/Alarm.h"
#include "../security/SecuritySystem.h"

int main() {
    std::cout << "MY SWEET HOME (MSH)"
              << std::endl;

    std::cout << "Security System Test\n"
              << std::endl;

    DeviceManager manager;

    LightCreator lightCreator(
        "Chandelier", "White", 80);

    CameraCreator cameraCreator(
        "Security Camera",
        "1080p", 24, true, true);

    manager.addDevice(
        lightCreator.createDevice());

    manager.addDevice(
        lightCreator.createDevice());

    manager.addDevice(
        cameraCreator.createDevice());

    manager.powerOnByType(CAMERA);
    manager.powerOffByType(LIGHT);

    SecuritySystem security(manager);

    EventSubject subject;

    subject.attach(&security);

    DeviceEvent motionEvent(
        MOTION_DETECTED,
        CAMERA,
        1,
        "Camera 1 detected motion.");

    // TEST 1: Initial security status

    assert(!security.isEnabled());

    std::cout << "[PASS] Initial security status."
              << std::endl;

    // TEST 2: Disabled security system

    subject.notify(motionEvent);

    assert(security.getResponseCount() == 0);

    std::cout << "[PASS] Disabled security ignored motion."
              << std::endl;

    // TEST 3: Enable security

    security.enable();

    assert(security.isEnabled());

    std::cout << "[PASS] Security system enabled."
              << std::endl;

    // TEST 4: Invalid camera

    DeviceEvent invalidEvent(
        MOTION_DETECTED,
        CAMERA,
        999,
        "Invalid camera motion.");

    subject.notify(invalidEvent);

    assert(security.getResponseCount() == 0);

    std::cout << "[PASS] Invalid camera ignored."
              << std::endl;

    // TEST 5: Powered off camera

    manager.powerOffDevice(CAMERA, 1);

    subject.notify(motionEvent);

    assert(security.getResponseCount() == 0);

    manager.powerOnDevice(CAMERA, 1);

    std::cout << "[PASS] Powered off camera ignored."
              << std::endl;

    // TEST 6: Inactive camera

    Device* camera =
        manager.findDevice(CAMERA, 1);

    assert(camera != 0);

    camera->setActive(false);

    subject.notify(motionEvent);

    assert(security.getResponseCount() == 0);

    camera->setActive(true);

    std::cout << "[PASS] Inactive camera ignored."
              << std::endl;

    // TEST 7: Complete security response

    std::cout << "\n--- MOTION RESPONSE TEST ---"
              << std::endl;

    subject.notify(motionEvent);

    assert(security.getResponseCount() == 1);

    assert(!Alarm::getInstance().isRinging());
    assert(Alarm::getInstance().isPoweredOn());

    assert(manager.findDevice(LIGHT, 1)
           ->isPoweredOn());

    assert(manager.findDevice(LIGHT, 2)
           ->isPoweredOn());

    std::cout << "[PASS] Security response completed."
              << std::endl;

    // TEST 8: Disable security

    security.disable();

    subject.notify(motionEvent);

    assert(security.getResponseCount() == 1);

    std::cout << "[PASS] Security system disabled."
              << std::endl;

    subject.detach(&security);

    std::cout << "\n--- FINAL DEVICE STATUS ---"
              << std::endl;

    manager.showAllDevices();

    Alarm::getInstance().showStatus();

    std::cout << "\nALL 8 SECURITY TESTS PASSED."
              << std::endl;

    return 0;
}

