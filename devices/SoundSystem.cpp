#include "SoundSystem.h"
#include <iostream>

SoundSystem::SoundSystem()
    : Device("Music System", SOUND_SYSTEM),
      volume(30) {
}

void SoundSystem::setVolume(int volume) {
    if (volume >= 0 && volume <= 100) {
        this->volume = volume;
    }
}

int SoundSystem::getVolume() const {
    return volume;
}

void SoundSystem::showStatus() const {
    std::cout << "Music System"
              << " | Power: "
              << (poweredOn ? "ON" : "OFF")
              << " | Status: "
              << (active ? "ACTIVE" : "INACTIVE")
              << " | Volume: " << volume
              << std::endl;
}

Device* SoundSystem::clone() const {
    return new SoundSystem(*this);
}
