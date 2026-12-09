#ifndef DEVICE_CREATOR_H
#define DEVICE_CREATOR_H

#include "Device.h"

class DeviceCreator {
public:
    virtual ~DeviceCreator() {}

    virtual Device* createDevice() const = 0;
};

class LightCreator : public DeviceCreator {
private:
    std::string name;
    std::string color;
    int illumination;
    bool smartLight;

public:
    LightCreator(const std::string& name,
                 const std::string& color,
                 int illumination,
                 bool smartLight = false);

    virtual Device* createDevice() const;
};

class CameraCreator : public DeviceCreator {
private:
    std::string name;
    std::string resolution;
    int fps;
    bool motionDetection;
    bool nightVision;

public:
    CameraCreator(const std::string& name,
                  const std::string& resolution,
                  int fps,
                  bool motionDetection,
                  bool nightVision);

    virtual Device* createDevice() const;
};

class TVCreator : public DeviceCreator {
private:
    std::string brand;

public:
    TVCreator(const std::string& brand);

    virtual Device* createDevice() const;
};

class SoundCreator : public DeviceCreator {
public:
    virtual Device* createDevice() const;
};

#endif
