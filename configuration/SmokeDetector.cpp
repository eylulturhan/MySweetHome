#include "SmokeDetector.h"
#include <iostream>

SmokeDetector::SmokeDetector(const std::string& name)
    : Device(name, SMOKE_DETECTOR),
      smokeDetected(false) {

    powerOn();
}

SmokeDetector::~SmokeDetector() {
}

void SmokeDetector::detectSmoke() {
    if (poweredOn && active) {
        smokeDetected = true;
    }
}

void SmokeDetector::resetDetection() {
    smokeDetected = false;
}

bool SmokeDetector::isSmokeDetected() const {
    return smokeDetected;
}

void SmokeDetector::showStatus() const {
    std::cout << "Smoke Detector " << id
              << " | Name: " << name
              << " | Power: "
              << (poweredOn ? "ON" : "OFF")
              << " | Status: "
              << (active ? "ACTIVE" : "INACTIVE")
              << " | Smoke: "
              << (smokeDetected ? "DETECTED" : "NORMAL")
              << std::endl;
}

StandardSmokeDetector::StandardSmokeDetector(
    const std::string& name)
    : SmokeDetector(name) {
}

Device* StandardSmokeDetector::clone() const {
    return new StandardSmokeDetector(*this);
}
