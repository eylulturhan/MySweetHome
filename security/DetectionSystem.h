#ifndef DETECTION_SYSTEM_H
#define DETECTION_SYSTEM_H

#include "Observer.h"
#include "EmergencyHandler.h"
#include "../devices/DeviceManager.h"

class DetectionSystem : public IObserver {
private:
    DeviceManager& deviceManager;

    EmergencyHandler& emergencyHandler;

    int detectionCount;

    void handleDetection(
        const DeviceEvent& event);

public:
    DetectionSystem(
        DeviceManager& manager,
        EmergencyHandler& handler);

    virtual ~DetectionSystem();

    virtual void update(
        const DeviceEvent& event);

    int getDetectionCount() const;
};

#endif
