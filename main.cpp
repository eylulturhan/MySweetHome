#include <iostream>

#include "devices/Light.h"
#include "devices/Camera.h"
#include "devices/TV.h"

int main() {
    std::cout << "MY SWEET HOME (MSH)" << std::endl;
    std::cout << "Device Management Test" << std::endl;
    std::cout << std::endl;

    Device* light =
        new StandardLight("Chandelier", "White", 80);

    Device* camera =
        new NightVisionCamera("Security Camera",
                              "1080p", 24, true);

    Device* samsung = new SamsungTV();
    Device* lg = new LGTV();

    light->setId(1);
    camera->setId(1);
    samsung->setId(1);
    lg->setId(2);

    light->powerOn();
    camera->powerOn();
    samsung->powerOn();
    lg->powerOff();

    light->showStatus();
    camera->showStatus();
    samsung->showStatus();
    lg->showStatus();

    delete light;
    delete camera;
    delete samsung;
    delete lg;

    return 0;
}
