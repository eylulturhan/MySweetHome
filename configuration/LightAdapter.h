#ifndef LIGHT_ADAPTER_H
#define LIGHT_ADAPTER_H

#include "../devices/Light.h"
#include "ChineseLight.h"

class LightAdapter : public Light {
private:
    ChineseLight chineseLight;

public:
    LightAdapter(const std::string& name,
                 const std::string& color,
                 int illumination);

    virtual void powerOn();
    virtual void powerOff();

    virtual void showStatus() const;
    virtual Device* clone() const;

    bool isConnectorActive() const;
};

#endif
