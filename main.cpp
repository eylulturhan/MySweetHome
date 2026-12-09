#include <iostream>
#include "devices/Light.h"

int main() {
    std::cout << "MY SWEET HOME (MSH)" << std::endl;

    StandardLight light("Chandelier", "White", 80);

    light.setId(1);
    light.powerOn();
    light.showStatus();

    light.powerOff();
    light.showStatus();

    return 0;
}
