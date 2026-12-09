#include "HomeModes.h"

// Normal Mode

void NormalMode::apply(DeviceManager& manager) {
    manager.powerOnByType(LIGHT);
    manager.powerOffByType(TV);
    manager.powerOffByType(SOUND_SYSTEM);

    manager.powerOnByType(CAMERA);
    manager.powerOnByType(SMOKE_DETECTOR);
    manager.powerOnByType(GAS_DETECTOR);
}

std::string NormalMode::getName() const {
    return "Normal";
}

// Evening Mode

void EveningMode::apply(DeviceManager& manager) {
    manager.powerOffByType(LIGHT);
    manager.powerOffByType(TV);
    manager.powerOffByType(SOUND_SYSTEM);

    manager.powerOnByType(CAMERA);
    manager.powerOnByType(SMOKE_DETECTOR);
    manager.powerOnByType(GAS_DETECTOR);
}

std::string EveningMode::getName() const {
    return "Evening";
}

// Party Mode

void PartyMode::apply(DeviceManager& manager) {
    manager.powerOnByType(LIGHT);
    manager.powerOffByType(TV);
    manager.powerOnByType(SOUND_SYSTEM);

    manager.powerOnByType(CAMERA);
    manager.powerOnByType(SMOKE_DETECTOR);
    manager.powerOnByType(GAS_DETECTOR);
}

std::string PartyMode::getName() const {
    return "Party";
}

// Cinema Mode

void CinemaMode::apply(DeviceManager& manager) {
    manager.powerOffByType(LIGHT);
    manager.powerOnByType(TV);
    manager.powerOffByType(SOUND_SYSTEM);

    manager.powerOnByType(CAMERA);
    manager.powerOnByType(SMOKE_DETECTOR);
    manager.powerOnByType(GAS_DETECTOR);
}

std::string CinemaMode::getName() const {
    return "Cinema";
}
