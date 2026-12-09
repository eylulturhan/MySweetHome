#include "LightAdapter.h"
#include <iostream>

LightAdapter::LightAdapter(
    const std::string& name,
    const std::string& color,
    int illumination)
    : Light(name, color, illumination) {
}

void LightAdapter::powerOn() {
    if (!active) {
        std::cout << name
                  << " is inactive and cannot be powered on."
                  << std::endl;
        return;
    }

    chineseLight.switchOn();

    poweredOn = chineseLight.isSwitchedOn();
}

void LightAdapter::powerOff() {
    chineseLight.switchOff();

    poweredOn = chineseLight.isSwitchedOn();
}

void LightAdapter::showStatus() const {
    Light::showStatus();

    std::cout << "  Connector: Chinese Light Adapter"
              << std::endl;
}

Device* LightAdapter::clone() const {
    return new LightAdapter(*this);
}

bool LightAdapter::isConnectorActive() const {
    return chineseLight.isSwitchedOn();
}
