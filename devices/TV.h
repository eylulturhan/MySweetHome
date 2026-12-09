#ifndef TV_H
#define TV_H

#include "Device.h"

class Television : public Device {
protected:
    std::string brand;
    int volume;
    int channel;

public:
    Television(const std::string& name,
               const std::string& brand);

    virtual ~Television();

    void setVolume(int volume);
    void setChannel(int channel);

    std::string getBrand() const;
    int getVolume() const;
    int getChannel() const;

    virtual void showStatus() const;
};

class SamsungTV : public Television {
public:
    SamsungTV();

    virtual Device* clone() const;
};

class LGTV : public Television {
public:
    LGTV();

    virtual Device* clone() const;
};

#endif
