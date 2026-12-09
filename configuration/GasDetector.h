#ifndef GAS_DETECTOR_H
#define GAS_DETECTOR_H

#include "../devices/Device.h"

class GasDetector : public Device {
protected:
    bool gasDetected;

public:
    GasDetector(const std::string& name);

    virtual ~GasDetector();

    void detectGas();
    void resetDetection();

    bool isGasDetected() const;

    virtual void showStatus() const;
};

class StandardGasDetector : public GasDetector {
public:
    StandardGasDetector(const std::string& name);

    virtual Device* clone() const;
};

#endif
