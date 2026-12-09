#include "Light.h"
#include <iostream>

Light::Light(const std::string& name,
             const std::string& color,
             int illumination)
    : Device(name, LIGHT),
      color(color),
      illumination(0) {
    setIllumination(illumination);
}

Light::~Light() {
}

void Light::setColor(const std::string& color) {
    this->color = color;
}

void Light::setIllumination(int illumination) {
    if (illumination >= 0 && illumination <= 100) {
        this->illumination = illumination;
    }
}

std::string Light::getColor() const {
    return color;
}

int Light::getIllumination() const {
    return illumination;
}

void Light::showStatus() const {
    std::cout << "Light " << id
              << " | Name: " << name
              << " | Power: " << (poweredOn ? "ON" : "OFF")
              << " | Status: " << (active ? "ACTIVE" : "INACTIVE")
              << " | Color: " << color
              << " | Illumination: " << illumination << "%"
              << std::endl;
}

// StandardLight

StandardLight::StandardLight(const std::string& name,
                             const std::string& color,
                             int illumination)
    : Light(name, color, illumination) {
}

Device* StandardLight::clone() const {
    return new StandardLight(*this);
}

// SmartLight

SmartLight::SmartLight(const std::string& name,
                       const std::string& color,
                       int illumination)
    : Light(name, color, illumination) {
}

Device* SmartLight::clone() const {
    return new SmartLight(*this);
}
