#ifndef SOUND_SYSTEM_H
#define SOUND_SYSTEM_H

#include "Device.h"

class SoundSystem : public Device {
private:
    int volume;

public:
    SoundSystem();

    void setVolume(int volume);
    int getVolume() const;

    virtual void showStatus() const;
    virtual Device* clone() const;
};

#endif
