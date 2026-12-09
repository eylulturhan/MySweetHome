#include "DeviceCreator.h"
#include "Light.h"
#include "Camera.h"
#include "TV.h"
#include "SoundSystem.h"
#include <stdexcept>

// Light Factory

LightCreator::LightCreator(
    const std::string& name,
    const std::string& color,
    int illumination,
    bool smartLight)
    : name(name),
      color(color),
      illumination(illumination),
      smartLight(smartLight) {
}

Device* LightCreator::createDevice() const {
    if (smartLight) {
        return new SmartLight(
            name, color, illumination);
    }

    return new StandardLight(
        name, color, illumination);
}

// Camera Factory

CameraCreator::CameraCreator(
    const std::string& name,
    const std::string& resolution,
    int fps,
    bool motionDetection,
    bool nightVision)
    : name(name),
      resolution(resolution),
      fps(fps),
      motionDetection(motionDetection),
      nightVision(nightVision) {
}

Device* CameraCreator::createDevice() const {
    if (nightVision) {
        return new NightVisionCamera(
            name, resolution, fps, motionDetection);
    }

    return new StandardCamera(
        name, resolution, fps, motionDetection);
}

// Television Factory

TVCreator::TVCreator(const std::string& brand)
    : brand(brand) {
}

Device* TVCreator::createDevice() const {
    if (brand == "Samsung") {
        return new SamsungTV();
    }

    if (brand == "LG") {
        return new LGTV();
    }

    throw std::invalid_argument("Unsupported TV brand.");
}

// Sound System Factory

Device* SoundCreator::createDevice() const {
    return new SoundSystem();
}
