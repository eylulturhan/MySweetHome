#include "HomeModes.h"

namespace {

    void applyPower(
        Device& device,
        bool powerOn) {

        if (powerOn) {
            device.powerOn();
        }
        else {
            device.powerOff();
        }
    }

    void applyPowerByType(
        DeviceManager& manager,
        DeviceType type,
        bool powerOn) {

        if (powerOn) {
            manager.powerOnByType(type);
        }
        else {
            manager.powerOffByType(type);
        }
    }

    bool shouldPowerOn(
        DeviceType type,
        bool lights,
        bool television,
        bool music) {

        switch (type) {

            case LIGHT:
                return lights;

            case TV:
                return television;

            case SOUND_SYSTEM:
                return music;

            case CAMERA:
            case SMOKE_DETECTOR:
            case GAS_DETECTOR:
            case ALARM:
                return true;

            default:
                return false;
        }
    }

    void applyModeToAll(
        DeviceManager& manager,
        bool lights,
        bool television,
        bool music) {

        applyPowerByType(
            manager, LIGHT, lights);

        applyPowerByType(
            manager, TV, television);

        applyPowerByType(
            manager, SOUND_SYSTEM, music);

        manager.powerOnByType(CAMERA);
        manager.powerOnByType(SMOKE_DETECTOR);
        manager.powerOnByType(GAS_DETECTOR);
    }

    void applyModeToSingleDevice(
        Device& device,
        bool lights,
        bool television,
        bool music) {

        bool powerOn = shouldPowerOn(
            device.getType(),
            lights,
            television,
            music);

        applyPower(device, powerOn);
    }
}

// Normal Mode

void NormalMode::apply(
    DeviceManager& manager) {

    applyModeToAll(
        manager, true, false, false);
}

void NormalMode::applyToDevice(
    Device& device) {

    applyModeToSingleDevice(
        device, true, false, false);
}

std::string NormalMode::getName() const {
    return "Normal";
}

// Evening Mode

void EveningMode::apply(
    DeviceManager& manager) {

    applyModeToAll(
        manager, false, false, false);
}

void EveningMode::applyToDevice(
    Device& device) {

    applyModeToSingleDevice(
        device, false, false, false);
}

std::string EveningMode::getName() const {
    return "Evening";
}

// Party Mode

void PartyMode::apply(
    DeviceManager& manager) {

    applyModeToAll(
        manager, true, false, true);
}

void PartyMode::applyToDevice(
    Device& device) {

    applyModeToSingleDevice(
        device, true, false, true);
}

std::string PartyMode::getName() const {
    return "Party";
}

// Cinema Mode

void CinemaMode::apply(
    DeviceManager& manager) {

    applyModeToAll(
        manager, false, true, false);
}

void CinemaMode::applyToDevice(
    Device& device) {

    applyModeToSingleDevice(
        device, false, true, false);
}

std::string CinemaMode::getName() const {
    return "Cinema";
}
