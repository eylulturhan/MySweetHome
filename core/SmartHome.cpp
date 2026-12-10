#include "SmartHome.h"
#include "../modes/HomeModes.h"
#include "../devices/Camera.h"
#include "../devices/TV.h"
#include "../configuration/LightAdapter.h"

#include <iostream>
#include <sstream>

// Constructor

SmartHome::SmartHome(
    const std::string& logFile)
    : logger(logFile),
      modeManager(deviceManager),
      alarmHandler(10),
      blinkingHandler(deviceManager, 10),
      securitySystem(deviceManager),
      detectionSystem(deviceManager, alarmHandler),
      failureObserver(deviceManager),
      running(false) {

    alarmHandler.setNext(&blinkingHandler);
    blinkingHandler.setNext(&fireHandler);

    // Connect logging interface

    alarmHandler.setLogger(&logger);
    blinkingHandler.setLogger(&logger);
    fireHandler.setLogger(&logger);
    securitySystem.setLogger(&logger);

    // Register observers

    eventSubject.attach(&securitySystem);
    eventSubject.attach(&detectionSystem);
    eventSubject.attach(&failureObserver);

    // Add built-in sound system

    SoundCreator soundCreator;

    deviceManager.addDevice(
        soundCreator.createDevice());

    modeManager.applyCurrentMode();
}

// Destructor

SmartHome::~SmartHome() {

    shutdown();

    eventSubject.detach(&securitySystem);
    eventSubject.detach(&detectionSystem);
    eventSubject.detach(&failureObserver);
}

// System lifecycle

bool SmartHome::start() {

    if (running) {
        return true;
    }

    if (!logger.open()) {
        return false;
    }

    running = true;

    logger.log("System started.");

    std::cout << "System initialized successfully."
              << std::endl;

    return true;
}

void SmartHome::shutdown() {

    if (!running) {
        return;
    }

    logger.log("System shutdown.");

    logger.close();

    running = false;

    std::cout << "System shutdown completed."
              << std::endl;
}

bool SmartHome::isRunning() const {
    return running;
}

// System status

void SmartHome::showStatus() const {

    std::cout << "\n--- SYSTEM STATUS ---"
              << std::endl;

    std::cout << "Mode: "
              << getCurrentModeName()
              << std::endl;

    std::cout << "State: "
              << getCurrentStateName()
              << std::endl;

    std::cout << "Security: "
              << (securitySystem.isEnabled()
                  ? "ENABLED" : "DISABLED")
              << std::endl;

    std::cout << "Notification: "
              << failureObserver.getStrategyName()
              << std::endl;

    deviceManager.showAllDevices();

    Alarm::getInstance().showStatus();
}

// Device type names

std::string SmartHome::getDeviceTypeName(
    DeviceType type) const {

    switch (type) {

        case LIGHT:
            return "Light";

        case CAMERA:
            return "Camera";

        case TV:
            return "TV";

        case SMOKE_DETECTOR:
            return "Smoke Detector";

        case GAS_DETECTOR:
            return "Gas Detector";

        case SOUND_SYSTEM:
            return "Sound System";

        case ALARM:
            return "Alarm";

        default:
            return "Unknown Device";
    }
}

// Logging helper

void SmartHome::logDeviceOperation(
    const std::string& operation,
    DeviceType type,
    int id) {

    std::ostringstream message;

    message << getDeviceTypeName(type)
            << " " << id
            << " " << operation;

    logger.log(message.str());
}

// Add device

int SmartHome::addDevice(Device* device) {

    if (device == 0) {
        return -1;
    }

    DeviceType type = device->getType();

    // Reject the non-owned Singleton Alarm

    if (type == ALARM) {
        return -1;
    }

    // Built-in sound system cannot be added again

    if (type == SOUND_SYSTEM) {

        delete device;

        return -1;
    }

    int id = deviceManager.addDevice(device);

    if (id > 0) {

        // Apply the current mode only to the new device

        modeManager.applyCurrentModeToDevice(
            *device);

        Television* television =
            dynamic_cast<Television*>(device);

        LightAdapter* adapter =
            dynamic_cast<LightAdapter*>(device);

        if (television != 0) {

            std::ostringstream message;

            message << television->getBrand()
                    << " TV " << id
                    << " added.";

            logger.log(message.str());
        }
        else if (adapter != 0) {

            logDeviceOperation(
                "added via Chinese Light Adapter.",
                type,
                id);
        }
        else {

            logDeviceOperation(
                "added.", type, id);
        }
    }

    return id;
}

// Prototype integration

std::vector<int> SmartHome::cloneDevices(
    const Device& prototype,
    int quantity) {

    std::vector<int> ids;

    if (prototype.getType() == ALARM ||
        prototype.getType() == SOUND_SYSTEM) {

        return ids;
    }

    ids = DeviceCloner::cloneDevices(
        prototype,
        quantity,
        deviceManager);

    for (unsigned int i = 0;
         i < ids.size(); ++i) {

        Device* device =
            deviceManager.findDevice(
                prototype.getType(),
                ids[i]);

        if (device != 0) {

            modeManager.applyCurrentModeToDevice(
                *device);

            Television* television =
                dynamic_cast<Television*>(device);

            LightAdapter* adapter =
                dynamic_cast<LightAdapter*>(device);

            if (television != 0) {

                std::ostringstream message;

                message << television->getBrand()
                        << " TV " << ids[i]
                        << " added using Prototype.";

                logger.log(message.str());
            }
            else if (adapter != 0) {

                logDeviceOperation(
                    "added using Prototype "
                    "and Chinese Light Adapter.",
                    prototype.getType(),
                    ids[i]);
            }
            else {

                logDeviceOperation(
                    "added using Prototype.",
                    prototype.getType(),
                    ids[i]);
            }
        }
    }

    return ids;
}

// Abstract Factory integration

void SmartHome::addDetectors(
    const std::string& name) {

    StandardDetectorFactory factory;

    addDevice(
        factory.createSmokeDetector(name));

    addDevice(
        factory.createGasDetector(name));

    logger.log(
        "Smoke and gas detector family added.");
}

// Remove device

bool SmartHome::removeDevice(
    DeviceType type,
    int id) {

    // Detector family must be removed together

    if (type == SMOKE_DETECTOR ||
        type == GAS_DETECTOR) {

        Device* smoke = deviceManager.findDevice(
            SMOKE_DETECTOR, id);

        Device* gas = deviceManager.findDevice(
            GAS_DETECTOR, id);

        if (smoke == 0 || gas == 0) {
            return false;
        }

        bool smokeRemoved =
            deviceManager.removeDevice(
                SMOKE_DETECTOR, id);

        bool gasRemoved =
            deviceManager.removeDevice(
                GAS_DETECTOR, id);

        if (smokeRemoved && gasRemoved) {

            logDeviceOperation(
                "removed.", SMOKE_DETECTOR, id);

            logDeviceOperation(
                "removed.", GAS_DETECTOR, id);

            logger.log(
                "Smoke and gas detector family removed.");

            return true;
        }

        return false;
    }

    // Save device information before deletion

    Device* device =
        deviceManager.findDevice(type, id);

    std::string televisionBrand;

    bool isAdapter = false;

    if (device != 0) {

        Television* television =
            dynamic_cast<Television*>(device);

        if (television != 0) {

            televisionBrand =
                television->getBrand();
        }

        isAdapter =
            dynamic_cast<LightAdapter*>(device)
            != 0;
    }

    bool removed =
        deviceManager.removeDevice(type, id);

    if (removed) {

        if (!televisionBrand.empty()) {

            std::ostringstream message;

            message << televisionBrand
                    << " TV " << id
                    << " removed.";

            logger.log(message.str());
        }
        else if (isAdapter) {

            logDeviceOperation(
                "(Chinese Light Adapter) removed.",
                type,
                id);
        }
        else {

            logDeviceOperation(
                "removed.", type, id);
        }
    }

    return removed;
}

// Power on device

bool SmartHome::powerOnDevice(
    DeviceType type,
    int id) {

    bool result =
        deviceManager.powerOnDevice(type, id);

    if (result) {

        logDeviceOperation(
            "powered on.", type, id);
    }

    return result;
}

// Power off device

bool SmartHome::powerOffDevice(
    DeviceType type,
    int id) {

    bool result =
        deviceManager.powerOffDevice(type, id);

    if (result) {

        logDeviceOperation(
            "powered off.", type, id);
    }

    return result;
}

int SmartHome::getDeviceCount() const {

    return deviceManager.getDeviceCount() + 1;
}

Device* SmartHome::findDevice(
    DeviceType type,
    int id) {

    if (type == ALARM) {

        if (id == 1) {
            return &Alarm::getInstance();
        }

        return 0;
    }

    return deviceManager.findDevice(type, id);
}

void SmartHome::showDevicesByType(
    DeviceType type) const {

    if (type == ALARM) {

        Alarm::getInstance().showStatus();

        return;
    }

    deviceManager.showDevicesByType(type);
}

// Mode management

bool SmartHome::changeMode(char choice) {

    switch (choice) {

        case 'N':
        case 'n':
            modeManager.setMode(
                new NormalMode());
            break;

        case 'E':
        case 'e':
            modeManager.setMode(
                new EveningMode());
            break;

        case 'P':
        case 'p':
            modeManager.setMode(
                new PartyMode());
            break;

        case 'C':
        case 'c':
            modeManager.setMode(
                new CinemaMode());
            break;

        default:
            return false;
    }

    logger.log(
        "Mode changed to " +
        getCurrentModeName() + ".");

    return true;
}

std::string SmartHome::getCurrentModeName() const {

    return modeManager.getCurrentModeName();
}

// State management

void SmartHome::changeState(
    SystemState state) {

    // Save the current state before the operation

    std::string previousStateName =
        getCurrentStateName();

    stateManager.changeState(state);

    // Log only when the state actually changes

    if (previousStateName != getCurrentStateName()) {

        logger.log(
            "State changed to " +
            getCurrentStateName() + ".");
    }
}

bool SmartHome::previousState() {

    bool result =
        stateManager.previousState();

    if (result) {

        logger.log(
            "Previous state restored: " +
            getCurrentStateName() + ".");
    }

    return result;
}

bool SmartHome::nextState() {

    bool result =
        stateManager.nextState();

    if (result) {

        logger.log(
            "Next state restored: " +
            getCurrentStateName() + ".");
    }

    return result;
}

std::string SmartHome::getCurrentStateName() const {

    return stateManager.getCurrentStateName();
}

// Security management

void SmartHome::enableSecurity() {

    securitySystem.enable();

    logger.log("Security system enabled.");
}

void SmartHome::disableSecurity() {

    securitySystem.disable();

    logger.log("Security system disabled.");
}

bool SmartHome::isSecurityEnabled() const {

    return securitySystem.isEnabled();
}

// Notification management

bool SmartHome::setNotification(char choice) {

    switch (choice) {

        case 'S':
        case 's':
            failureObserver.setStrategy(
                new SMSNotification());
            break;

        case 'A':
        case 'a':
            failureObserver.setStrategy(
                new AlarmNotification());
            break;

        case 'L':
        case 'l':
            failureObserver.setStrategy(
                new LogNotification());
            break;

        case 'N':
        case 'n':
            failureObserver.setStrategy(0);
            break;

        default:
            return false;
    }

    logger.log(
        "Notification strategy changed to " +
        failureObserver.getStrategyName() + ".");

    return true;
}

// Motion simulation

bool SmartHome::simulateMotion(int cameraId) {

    Camera* camera = dynamic_cast<Camera*>(
        deviceManager.findDevice(
            CAMERA, cameraId));

    if (camera == 0 ||
        !camera->isActive() ||
        !camera->isPoweredOn() ||
        !camera->isMotionDetectionEnabled()) {

        return false;
    }

    std::ostringstream message;

    message << "Camera " << cameraId
            << " detected motion.";

    logger.log(message.str());

    int previousCount =
        securitySystem.getResponseCount();

    DeviceEvent event(
        MOTION_DETECTED,
        CAMERA,
        cameraId,
        message.str());

    eventSubject.notify(event);

    if (securitySystem.getResponseCount()
        > previousCount) {

        logger.log(
            "Motion security response completed.");
    }
    else {

        logger.log(
            "Motion ignored: security disabled.");
    }

    return true;
}

// Smoke simulation

bool SmartHome::simulateSmoke(int detectorId) {

    SmokeDetector* smoke =
        dynamic_cast<SmokeDetector*>(
            deviceManager.findDevice(
                SMOKE_DETECTOR,
                detectorId));

    if (smoke == 0 ||
        !smoke->isActive() ||
        !smoke->isPoweredOn()) {

        return false;
    }

    smoke->detectSmoke();

    logger.log("Smoke detected.");

    DeviceEvent event(
        SMOKE_DETECTED,
        SMOKE_DETECTOR,
        detectorId,
        "Smoke detected.");

    eventSubject.notify(event);

    logger.log(
        "Smoke emergency response completed.");

    return true;
}

// Gas simulation

bool SmartHome::simulateGas(int detectorId) {

    GasDetector* gas =
        dynamic_cast<GasDetector*>(
            deviceManager.findDevice(
                GAS_DETECTOR,
                detectorId));

    if (gas == 0 ||
        !gas->isActive() ||
        !gas->isPoweredOn()) {

        return false;
    }

    gas->detectGas();

    logger.log("Gas detected.");

    DeviceEvent event(
        GAS_DETECTED,
        GAS_DETECTOR,
        detectorId,
        "Gas detected.");

    eventSubject.notify(event);

    logger.log(
        "Gas emergency response completed.");

    return true;
}

// Failure simulation

bool SmartHome::simulateFailure(
    DeviceType type,
    int id) {

    Device* device =
        deviceManager.findDevice(type, id);

    if (device == 0) {
        return false;
    }

    // Create the notification text without punctuation

    std::ostringstream message;

    message << getDeviceTypeName(type)
            << " " << id
            << " failure";

    // Add punctuation only to the persistent log

    logger.log(message.str() + ".");

    DeviceEvent event(
        DEVICE_FAILURE,
        type,
        id,
        message.str());

    eventSubject.notify(event);

    logger.log(
        "Failure notification method: " +
        failureObserver.getStrategyName());

    return !device->isActive();
}
