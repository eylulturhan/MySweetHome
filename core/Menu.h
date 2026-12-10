
#ifndef MENU_H
#define MENU_H

#include "SmartHome.h"
#include <string>

class Menu {
private:
    SmartHome& home;

    void showMainMenu() const;

    void addDeviceMenu();
    void removeDeviceMenu();
    void powerOnMenu();
    void powerOffMenu();

    void modeMenu();
    void stateMenu();

    void securityMenu();
    void simulationMenu();
    bool notificationMenu();
    void simulateFailureMenu();

    void addLights();
    void addCameras();
    void addTV();
    void addDetectors();

    void showManual() const;
    void showAbout() const;

    int readInt(const std::string& prompt);
    char readChoice(const std::string& prompt);
    std::string readString(const std::string& prompt);
    bool readYesNo(const std::string& prompt);

    bool selectDeviceType(
        DeviceType& type,
        bool includeSound);

public:
    Menu(SmartHome& smartHome);

    void run();
};

#endif
