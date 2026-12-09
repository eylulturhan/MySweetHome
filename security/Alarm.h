#ifndef ALARM_H
#define ALARM_H

#include "../devices/Device.h"

class Alarm : public Device {
private:
    bool ringing;

    // Private constructor
    Alarm();

    // Prevent copying
    Alarm(const Alarm&);
    Alarm& operator=(const Alarm&);

    virtual Device* clone() const;

    virtual ~Alarm();

public:
    static Alarm& getInstance();

    void activate();
    void deactivate();

    bool isRinging() const;

    virtual void showStatus() const;
};

#endif
