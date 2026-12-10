#include "TimedInput.h"
#include <windows.h>
#include <conio.h>
#include <iostream>

void TimedInput::waitSeconds(
    unsigned int seconds) {

    for (unsigned int i = 0;
         i < seconds; ++i) {

        Sleep(1000);
    }
}

void TimedInput::clearPendingInput() {

    while (_kbhit()) {
        _getch();
    }
}

bool TimedInput::waitForAcknowledgement(
    unsigned int timeoutSeconds,
    bool clearInput,
    bool showMessages) {

    if (timeoutSeconds == 0) {
        return false;
    }

    if (clearInput) {
        clearPendingInput();
    }

    DWORD startTime = GetTickCount();

    DWORD timeout =
        static_cast<DWORD>(timeoutSeconds)
        * 1000UL;

    if (showMessages) {

        std::cout
            << "Press Y to acknowledge the alarm."
            << std::endl;
    }

    while (GetTickCount() - startTime < timeout) {

        if (_kbhit()) {

            int key = _getch();

            // Ignore special keys

            if (key == 0 || key == 224) {
                _getch();
                continue;
            }

            if (key == 'y' || key == 'Y') {

                std::cout
                    << "Alarm acknowledged."
                    << std::endl;

                return true;
            }
        }

        Sleep(20);
    }

    if (showMessages) {

        std::cout
            << "Acknowledgement timeout."
            << std::endl;
    }

    return false;
}
