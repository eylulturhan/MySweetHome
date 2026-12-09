#include "ChineseLight.h"
#include <iostream>

ChineseLight::ChineseLight()
    : switchedOn(false) {
}

void ChineseLight::switchOn() {
    switchedOn = true;

    std::cout << "Chinese light connector activated."
              << std::endl;
}

void ChineseLight::switchOff() {
    switchedOn = false;

    std::cout << "Chinese light connector deactivated."
              << std::endl;
}

bool ChineseLight::isSwitchedOn() const {
    return switchedOn;
}
