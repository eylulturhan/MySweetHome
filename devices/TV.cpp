#include "TV.h"
#include <iostream>

Television::Television(const std::string& name,
                       const std::string& brand)
    : Device(name, TV),
      brand(brand),
      volume(20),
      channel(1) {
}

Television::~Television() {
}

void Television::setVolume(int volume) {
    if (volume >= 0 && volume <= 100) {
        this->volume = volume;
    }
}

void Television::setChannel(int channel) {
    if (channel > 0) {
        this->channel = channel;
    }
}

std::string Television::getBrand() const {
    return brand;
}

int Television::getVolume() const {
    return volume;
}

int Television::getChannel() const {
    return channel;
}

void Television::showStatus() const {
    std::cout << "TV " << id
              << " | Name: " << name
              << " | Brand: " << brand
              << " | Power: " << (poweredOn ? "ON" : "OFF")
              << " | Status: " << (active ? "ACTIVE" : "INACTIVE")
              << " | Volume: " << volume
              << " | Channel: " << channel
              << std::endl;
}

// SamsungTV

SamsungTV::SamsungTV()
    : Television("Samsung Smart TV", "Samsung") {
}

Device* SamsungTV::clone() const {
    return new SamsungTV(*this);
}

// LGTV

LGTV::LGTV()
    : Television("LG Smart TV", "LG") {
}

Device* LGTV::clone() const {
    return new LGTV(*this);
}
