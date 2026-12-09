#ifndef SMOKE_DETECTOR_H
#define SMOKE_DETECTOR_H

#include "../devices/Device.h"

class SmokeDetector : public Device {
protected:
    bool smokeDetected;

public:
    SmokeDetector(const std::string& name);

    virtual ~SmokeDetector();

    void detectSmoke();
    void resetDetection();

    bool isSmokeDetected() const;

    virtual void showStatus() const;
};

class StandardSmokeDetector : public SmokeDetector {
public:
    StandardSmokeDetector(const std::string& name);

    virtual Device* clone() const;
};

#endif
