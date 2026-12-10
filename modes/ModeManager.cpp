#include "ModeManager.h"
#include "HomeModes.h"
#include <iostream>

ModeManager::ModeManager(
    DeviceManager& manager)
    : currentMode(new NormalMode()),
      deviceManager(manager) {

    applyCurrentMode();
}

ModeManager::~ModeManager() {
    delete currentMode;
}

void ModeManager::setMode(IMode* newMode) {

    if (newMode == 0 ||
        newMode == currentMode) {

        return;
    }

    delete currentMode;

    currentMode = newMode;

    applyCurrentMode();

    std::cout << "Mode changed to "
              << currentMode->getName()
              << std::endl;
}

void ModeManager::applyCurrentMode() {

    if (currentMode != 0) {

        currentMode->apply(deviceManager);
    }
}

void ModeManager::applyCurrentModeToDevice(
    Device& device) {

    if (currentMode != 0) {

        currentMode->applyToDevice(device);
    }
}

std::string ModeManager::getCurrentModeName() const {

    return currentMode->getName();
}
