#ifndef CAMERA_H
#define CAMERA_H

#include "Device.h"

class Camera : public Device {
protected:
    std::string resolution;
    int fps;
    bool motionDetection;
    bool nightVision;

public:
    Camera(const std::string& name,
           const std::string& resolution,
           int fps,
           bool motionDetection,
           bool nightVision);

    virtual ~Camera();

    void setResolution(const std::string& resolution);
    void setFPS(int fps);
    void setMotionDetection(bool enabled);
    void setNightVision(bool enabled);

    std::string getResolution() const;
    int getFPS() const;
    bool isMotionDetectionEnabled() const;
    bool isNightVisionEnabled() const;

    virtual void showStatus() const;
};

class StandardCamera : public Camera {
public:
    StandardCamera(const std::string& name,
                   const std::string& resolution,
                   int fps,
                   bool motionDetection);

    virtual Device* clone() const;
};

class NightVisionCamera : public Camera {
public:
    NightVisionCamera(const std::string& name,
                      const std::string& resolution,
                      int fps,
                      bool motionDetection);

    virtual Device* clone() const;
};

#endif
