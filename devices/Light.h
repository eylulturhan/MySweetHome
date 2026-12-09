#ifndef LIGHT_H
#define LIGHT_H

#include "Device.h"

class Light : public Device {
protected:
    std::string color;
    int illumination;

public:
    Light(const std::string& name,
          const std::string& color,
          int illumination);

    virtual ~Light();

    void setColor(const std::string& color);
    void setIllumination(int illumination);

    std::string getColor() const;
    int getIllumination() const;

    virtual void showStatus() const;
};

class StandardLight : public Light {
public:
    StandardLight(const std::string& name,
                  const std::string& color,
                  int illumination);

    virtual Device* clone() const;
};

class SmartLight : public Light {
public:
    SmartLight(const std::string& name,
               const std::string& color,
               int illumination);

    virtual Device* clone() const;
};

#endif
