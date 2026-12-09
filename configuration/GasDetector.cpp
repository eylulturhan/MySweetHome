#include "GasDetector.h"
#include <iostream>

GasDetector::GasDetector(const std::string& name)
    : Device(name, GAS_DETECTOR),
      gasDetected(false) {

    powerOn();
}

GasDetector::~GasDetector() {
}

void GasDetector::detectGas() {
    if (poweredOn && active) {
        gasDetected = true;
    }
}

void GasDetector::resetDetection() {
    gasDetected = false;
}

bool GasDetector::isGasDetected() const {
    return gasDetected;
}

void GasDetector::showStatus() const {
    std::cout << "Gas Detector " << id
              << " | Name: " << name
              << " | Power: "
              << (poweredOn ? "ON" : "OFF")
              << " | Status: "
              << (active ? "ACTIVE" : "INACTIVE")
              << " | Gas: "
              << (gasDetected ? "DETECTED" : "NORMAL")
              << std::endl;
}

StandardGasDetector::StandardGasDetector(
    const std::string& name)
    : GasDetector(name) {
}

Device* StandardGasDetector::clone() const {
    return new StandardGasDetector(*this);
}
