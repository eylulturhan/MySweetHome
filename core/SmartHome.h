#ifndef SMART_HOME_H
#define SMART_HOME_H

#include "Logger.h"

#include "../devices/DeviceManager.h"
#include "../devices/DeviceCreator.h"

#include "../configuration/DetectorFactory.h"
#include "../configuration/DeviceCloner.h"
#include "../configuration/LightAdapter.h"

#include "../modes/ModeManager.h"
#include "../modes/StateManager.h"

#include "../security/Alarm.h"
#include "../security/Observer.h"
#include "../security/Notification.h"
#include "../security/SecuritySystem.h"
#include "../security/EmergencyHandler.h"
#include "../security/DetectionSystem.h"

#include <string>
#include <vector>

class SmartHome {
private:
    Logger logger;

    DeviceManager deviceManager;

    ModeManager modeManager;
    StateManager stateManager;

    AlarmHandler alarmHandler;
    BlinkingLightHandler blinkingHandler;
    FireStationHandler fireHandler;

    SecuritySystem securitySystem;
    DetectionSystem detectionSystem;
    FailureObserver failureObserver;

    EventSubject eventSubject;

    bool running;

    SmartHome(const SmartHome&);
    SmartHome& operator=(const SmartHome&);

    void logDeviceOperation(
        const std::string& operation,
        DeviceType type,
        int id);

    std::string getDeviceTypeName(
        DeviceType type) const;

public:
    SmartHome(
        const std::string& logFile =
            "MySweetHome.log");

    ~SmartHome();

    // System lifecycle

    bool start();
    void shutdown();
    bool isRunning() const;

    void showStatus() const;

    // Device management

    int addDevice(Device* device);

    std::vector<int> cloneDevices(
        const Device& prototype,
        int quantity);

    void addDetectors(
        const std::string& name);

    bool removeDevice(
        DeviceType type, int id);

    bool powerOnDevice(
        DeviceType type, int id);

    bool powerOffDevice(
        DeviceType type, int id);

    int getDeviceCount() const;

    Device* findDevice(
        DeviceType type, int id);

    void showDevicesByType(
        DeviceType type) const;

    // Mode management

    bool changeMode(char choice);

    std::string getCurrentModeName() const;

    // State management

    void changeState(SystemState state);

    bool previousState();
    bool nextState();

    std::string getCurrentStateName() const;

    // Security management

    void enableSecurity();
    void disableSecurity();

    bool isSecurityEnabled() const;

    // Notification management

    bool setNotification(char choice);

    // Event simulation

    bool simulateMotion(int cameraId);
    bool simulateSmoke(int detectorId);
    bool simulateGas(int detectorId);

    bool simulateFailure(
        DeviceType type, int id);
};

#endif
