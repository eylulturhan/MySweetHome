
#include <iostream>
#include <cassert>

#include "../devices/DeviceManager.h"
#include "../devices/DeviceCreator.h"
#include "../configuration/DetectorFactory.h"
#include "../modes/HomeModes.h"
#include "../modes/ModeManager.h"

int main() {
    std::cout << "MY SWEET HOME (MSH)"
              << std::endl;

    std::cout << "Mode Management Test\n"
              << std::endl;

    DeviceManager manager;

    LightCreator lightCreator(
        "Chandelier", "White", 80);

    CameraCreator cameraCreator(
        "Security Camera", "1080p",
        24, true, true);

    TVCreator tvCreator("Samsung");
    SoundCreator soundCreator;

    StandardDetectorFactory detectorFactory;

    manager.addDevice(lightCreator.createDevice());
    manager.addDevice(cameraCreator.createDevice());
    manager.addDevice(tvCreator.createDevice());
    manager.addDevice(soundCreator.createDevice());

    manager.addDevice(
        detectorFactory.createSmokeDetector(
            "S&G Detector"));

    manager.addDevice(
        detectorFactory.createGasDetector(
            "S&G Detector"));

    Device* light = manager.findDevice(LIGHT, 1);
    Device* camera = manager.findDevice(CAMERA, 1);
    Device* tv = manager.findDevice(TV, 1);
    Device* music = manager.findDevice(SOUND_SYSTEM, 1);
    Device* smoke = manager.findDevice(SMOKE_DETECTOR, 1);
    Device* gas = manager.findDevice(GAS_DETECTOR, 1);

    ModeManager modeManager(manager);

    // TEST 1: Default Normal Mode

    assert(modeManager.getCurrentModeName() == "Normal");
    assert(light->isPoweredOn());
    assert(!tv->isPoweredOn());
    assert(!music->isPoweredOn());

    std::cout << "[PASS] Normal Mode"
              << std::endl;

    // TEST 2: Party Mode

    modeManager.setMode(new PartyMode());

    assert(modeManager.getCurrentModeName() == "Party");
    assert(light->isPoweredOn());
    assert(!tv->isPoweredOn());
    assert(music->isPoweredOn());

    std::cout << "[PASS] Party Mode"
              << std::endl;

    // TEST 3: Evening Mode

    modeManager.setMode(new EveningMode());

    assert(modeManager.getCurrentModeName() == "Evening");
    assert(!light->isPoweredOn());
    assert(!tv->isPoweredOn());
    assert(!music->isPoweredOn());

    std::cout << "[PASS] Evening Mode"
              << std::endl;

    // TEST 4: Cinema Mode

    modeManager.setMode(new CinemaMode());

    assert(modeManager.getCurrentModeName() == "Cinema");
    assert(!light->isPoweredOn());
    assert(tv->isPoweredOn());
    assert(!music->isPoweredOn());

    std::cout << "[PASS] Cinema Mode"
              << std::endl;

    // TEST 5: Camera and detector protection

    IMode* modes[] = {
        new NormalMode(),
        new EveningMode(),
        new PartyMode(),
        new CinemaMode()
    };

    for (int i = 0; i < 4; ++i) {
        modeManager.setMode(modes[i]);

        assert(camera->isPoweredOn());
        assert(smoke->isPoweredOn());
        assert(gas->isPoweredOn());
    }

    std::cout << "[PASS] Cameras and detectors "
              << "remain powered on in all modes."
              << std::endl;

    // TEST 6: Return to Normal Mode

    modeManager.setMode(new NormalMode());

    assert(light->isPoweredOn());
    assert(!tv->isPoweredOn());
    assert(!music->isPoweredOn());

    std::cout << "[PASS] Return to Normal Mode"
              << std::endl;

    std::cout << "\n--- FINAL HOME STATUS ---"
              << std::endl;

    std::cout << "Mode: "
              << modeManager.getCurrentModeName()
              << std::endl;

    manager.showAllDevices();

    std::cout << "\nALL 6 MODE TESTS PASSED."
              << std::endl;

    return 0;
}

