
#include <iostream>

#include "core/SmartHome.h"
#include "core/Menu.h"

int main() {

    SmartHome home;

    if (!home.start()) {

        std::cerr << "System startup failed."
                  << std::endl;

        return 1;
    }

    Menu menu(home);

    menu.run();

    return 0;
}
