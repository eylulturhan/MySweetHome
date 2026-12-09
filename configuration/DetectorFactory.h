#ifndef DETECTOR_FACTORY_H
#define DETECTOR_FACTORY_H

#include "SmokeDetector.h"
#include "GasDetector.h"

class DetectorFactory {
public:
    virtual ~DetectorFactory() {}

    virtual SmokeDetector* createSmokeDetector(
        const std::string& name) const = 0;

    virtual GasDetector* createGasDetector(
        const std::string& name) const = 0;
};

class StandardDetectorFactory : public DetectorFactory {
public:
    virtual SmokeDetector* createSmokeDetector(
        const std::string& name) const;

    virtual GasDetector* createGasDetector(
        const std::string& name) const;
};

#endif
