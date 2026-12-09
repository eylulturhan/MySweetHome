#include "Alarm.h"
#include <iostream>
#include <stdexcept>

Alarm::Alarm()
    : Device("Central Alarm", ALARM),
      ringing(false) {

    setId(1);
    powerOn();
}

Alarm::~Alarm() {
}

Alarm& Alarm::getInstance() {
    static Alarm instance;

    return instance;
}

void Alarm::activate() {
    if (poweredOn && active) {
        ringing = true;

        std::cout << "Alarm activated!"
                  << std::endl;
    }
}

void Alarm::deactivate() {
    ringing = false;

    std::cout << "Alarm deactivated."
              << std::endl;
}

bool Alarm::isRinging() const {
    return ringing;
}

void Alarm::showStatus() const {
    std::cout << "Central Alarm"
              << " | Power: "
              << (poweredOn ? "ON" : "OFF")
              << " | Status: "
              << (active ? "ACTIVE" : "INACTIVE")
              << " | Alarm: "
              << (ringing ? "RINGING" : "STANDBY")
              << std::endl;
}

Device* Alarm::clone() const {
    throw std::logic_error(
        "Singleton Alarm cannot be cloned.");
}
