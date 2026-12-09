#include "Camera.h"
#include <iostream>

Camera::Camera(const std::string& name,
               const std::string& resolution,
               int fps,
               bool motionDetection,
               bool nightVision)
    : Device(name, CAMERA),
      resolution(resolution),
      fps(24),
      motionDetection(motionDetection),
      nightVision(nightVision) {
    setFPS(fps);
}

Camera::~Camera() {
}

void Camera::setResolution(const std::string& resolution) {
    this->resolution = resolution;
}

void Camera::setFPS(int fps) {
    if (fps > 0) {
        this->fps = fps;
    }
}

void Camera::setMotionDetection(bool enabled) {
    motionDetection = enabled;
}

void Camera::setNightVision(bool enabled) {
    nightVision = enabled;
}

std::string Camera::getResolution() const {
    return resolution;
}

int Camera::getFPS() const {
    return fps;
}

bool Camera::isMotionDetectionEnabled() const {
    return motionDetection;
}

bool Camera::isNightVisionEnabled() const {
    return nightVision;
}

void Camera::showStatus() const {
    std::cout << "Camera " << id
              << " | Name: " << name
              << " | Power: " << (poweredOn ? "ON" : "OFF")
              << " | Status: " << (active ? "ACTIVE" : "INACTIVE")
              << " | Resolution: " << resolution
              << " | FPS: " << fps
              << " | Motion Detection: "
              << (motionDetection ? "ON" : "OFF")
              << " | Night Vision: "
              << (nightVision ? "YES" : "NO")
              << std::endl;
}

// StandardCamera

StandardCamera::StandardCamera(
    const std::string& name,
    const std::string& resolution,
    int fps,
    bool motionDetection)
    : Camera(name, resolution, fps,
             motionDetection, false) {
}

Device* StandardCamera::clone() const {
    return new StandardCamera(*this);
}

// NightVisionCamera

NightVisionCamera::NightVisionCamera(
    const std::string& name,
    const std::string& resolution,
    int fps,
    bool motionDetection)
    : Camera(name, resolution, fps,
             motionDetection, true) {
}

Device* NightVisionCamera::clone() const {
    return new NightVisionCamera(*this);
}
