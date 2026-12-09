#include "DetectorFactory.h"

SmokeDetector*
StandardDetectorFactory::createSmokeDetector(
    const std::string& name) const {

    return new StandardSmokeDetector(name);
}

GasDetector*
StandardDetectorFactory::createGasDetector(
    const std::string& name) const {

    return new StandardGasDetector(name);
}
