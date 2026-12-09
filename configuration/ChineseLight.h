#ifndef CHINESE_LIGHT_H
#define CHINESE_LIGHT_H

class ChineseLight {
private:
    bool switchedOn;

public:
    ChineseLight();

    void switchOn();
    void switchOff();

    bool isSwitchedOn() const;
};

#endif
