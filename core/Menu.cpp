#include "Menu.h"
#include "../devices/Light.h"
#include "../devices/Camera.h"
#include "../devices/DeviceCreator.h"
#include "../configuration/LightAdapter.h"
#include "../devices/TV.h"

#include <iostream>
#include <sstream>
#include <cctype>


namespace {
    std::string deviceLabel(DeviceType type, int id) {

        std::ostringstream text;

        switch (type) {
            case LIGHT:
                text << "Light";
                break;

            case CAMERA:
                text << "Camera";
                break;

            case TV:
                text << "TV";
                break;

            case SMOKE_DETECTOR:
            case GAS_DETECTOR:
                text << "Smoke and Gas Detector";
                break;

            case SOUND_SYSTEM:
                text << "Sound System";
                break;

            case ALARM:
                text << "Alarm";
                break;

            default:
                text << "Device";
                break;
        }

        text << " " << id;

        return text.str();
    }
}


// Constructor

Menu::Menu(SmartHome& smartHome)
    : home(smartHome) {
}

// Input helpers

std::string Menu::readString(
    const std::string& prompt) {

    std::string input;

    std::cout << prompt;

    if (!std::getline(std::cin, input)) {
        home.shutdown();
        return "";
    }

    return input;
}

int Menu::readInt(
    const std::string& prompt) {

    while (home.isRunning()) {

        std::string input = readString(prompt);

        std::istringstream stream(input);

        int value;
        char extra;

        if ((stream >> value) &&
            !(stream >> extra)) {

            return value;
        }

        if (home.isRunning()) {
            std::cout << "Invalid number."
                      << std::endl;
        }
    }

    return 0;
}

char Menu::readChoice(
    const std::string& prompt) {

    while (home.isRunning()) {

        std::string input = readString(prompt);

        std::istringstream stream(input);

        char choice;
        char extra;

        if ((stream >> choice) &&
            !(stream >> extra)) {

            return static_cast<char>(
                std::toupper(
                    static_cast<unsigned char>(
                        choice)));
        }

        if (home.isRunning()) {
            std::cout << "Invalid choice."
                      << std::endl;
        }
    }

    return '\0';
}

bool Menu::readYesNo(
    const std::string& prompt) {

    while (home.isRunning()) {

        char choice = readChoice(prompt);

        if (choice == 'Y') {
            return true;
        }

        if (choice == 'N') {
            return false;
        }

        if (home.isRunning()) {
            std::cout << "Please enter Y or N."
                      << std::endl;
        }
    }

    return false;
}

// Main menu

void Menu::showMainMenu() const {

    std::cout << "\n==================================="
              << std::endl;

    std::cout << "        MY SWEET HOME (MSH)"
              << std::endl;

    std::cout << "==================================="
              << std::endl;

    std::cout << "Current Mode  : "
              << home.getCurrentModeName()
              << std::endl;

    std::cout << "Current State : "
              << home.getCurrentStateName()
              << std::endl;

    std::cout << "Security      : "
              << (home.isSecurityEnabled()
                  ? "ENABLED" : "DISABLED")
              << std::endl;

    std::cout << "\n1. Get Home Status"
              << "\n2. Add Device"
              << "\n3. Remove Device"
              << "\n4. Power On Device"
              << "\n5. Power Off Device"
              << "\n6. Change Mode"
              << "\n7. Change State"
              << "\n8. Manual"
              << "\n9. About"
              << "\n10. Shutdown"
              << "\n11. Security Settings"
              << "\n12. Simulate Device Events"
              << std::endl;

    std::cout << "==================================="
              << std::endl;
}

// Main application loop

void Menu::run() {

    while (home.isRunning()) {

        showMainMenu();

        int choice =
            readInt("Enter your choice: ");

        if (!home.isRunning()) {
            break;
        }

        switch (choice) {

            case 1:
                home.showStatus();
                break;

            case 2:
                addDeviceMenu();
                break;

            case 3:
                removeDeviceMenu();
                break;

            case 4:
                powerOnMenu();
                break;

            case 5:
                powerOffMenu();
                break;

            case 6:
                modeMenu();
                break;

            case 7:
                stateMenu();
                break;

            case 8:
                showManual();
                break;

            case 9:
                showAbout();
                break;

            case 10:
                home.shutdown();
                break;

            case 11:
                securityMenu();
                break;

            case 12:
                simulationMenu();
                break;

            default:
                std::cout << "Invalid menu option."
                          << std::endl;
        }
    }
}

// Add device menu

void Menu::addDeviceMenu() {

    std::cout << "\n--- ADD DEVICE ---"
              << "\nL. Light"
              << "\nD. Smoke and Gas Detectors"
              << "\nC. Camera"
              << "\nT. Television"
              << "\nB. Back"
              << std::endl;

    char choice =
        readChoice("Select device type: ");

    switch (choice) {

        case 'L':
            addLights();
            break;

        case 'D':
            addDetectors();
            break;

        case 'C':
            addCameras();
            break;

        case 'T':
            addTV();
            break;

        case 'B':
            return;

        default:
            if (home.isRunning()) {
                std::cout << "Invalid device type."
                          << std::endl;
            }
    }
}

// Add lights

void Menu::addLights() {

    int quantity =
        readInt("Number of lights: ");

    if (quantity <= 0) {
        std::cout << "Invalid quantity."
                  << std::endl;
        return;
    }

     for (int i = 0;
     i < quantity && home.isRunning();
     ++i) {

        std::cout << "\n--- LIGHT CONFIGURATION ---"
                  << std::endl;

        std::string name =
            readString("Light name: ");

        std::string color =
            readString("Light color: ");

        int illumination =
            readInt("Illumination (0-100): ");

        while (home.isRunning() &&
               (illumination < 0 ||
                illumination > 100)) {

            illumination = readInt(
                "Enter a value between 0 and 100: ");
        }

        char lightType =
            readChoice(
                "Standard (S), Smart (M), Chinese (C): ");

        while (home.isRunning() &&
               lightType != 'S' &&
               lightType != 'M' &&
               lightType != 'C') {

            lightType = readChoice(
                "Please enter S, M or C: ");
        }

        if (!home.isRunning()) {
            return;
        }
        bool copyConfiguration = false;

    if (i == 0 && quantity > 1) {
        copyConfiguration = readYesNo(
        "Copy configuration? (Y/N): ");
    }

    if (!home.isRunning()) {
       return;
    }


        Device* prototype = 0;

        if (lightType == 'C') {

            prototype = new LightAdapter(
                name, color, illumination);
        }
        else {

            LightCreator creator(
                name,
                color,
                illumination,
                lightType == 'M');

            prototype = creator.createDevice();
        }

        if (copyConfiguration) {

            std::vector<int> ids =
                home.cloneDevices(
                    *prototype, quantity);

            delete prototype;

            for (unsigned int j = 0; j < ids.size(); ++j) {
              std::cout << "Light " << ids[j]
              << " added." << std::endl;
            }

        return;
        }
        else {

            int id = home.addDevice(prototype);

            if (id > 0) {

                std::cout << "Light " << id
                          << " added."
                          << std::endl;
            }
        }
    }
}

// Add cameras

void Menu::addCameras() {

    int quantity =
        readInt("Number of cameras: ");

    if (quantity <= 0) {

        std::cout << "Invalid quantity."
                  << std::endl;

        return;
    }

    for (int i = 0;
     i < quantity && home.isRunning();
     ++i) {

        std::cout << "\n--- CAMERA CONFIGURATION ---"
                  << std::endl;

        std::string name =
            readString("Camera name: ");

        std::string resolution =
            readString("Resolution: ");

        int fps =
            readInt("FPS: ");

        while (home.isRunning() && fps <= 0) {

            fps = readInt(
                "Enter a positive FPS: ");
        }

        bool motionDetection =
            readYesNo(
                "Enable motion detection? (Y/N): ");

        bool nightVision =
            readYesNo(
                "Enable night vision? (Y/N): ");

        if (!home.isRunning()) {
            return;
        }
         bool copyConfiguration = false;

        if (i == 0 && quantity > 1) {
        copyConfiguration = readYesNo(
        "Copy configuration? (Y/N): ");
        }

        if (!home.isRunning()) {
        return;
        }

        CameraCreator creator(
            name,
            resolution,
            fps,
            motionDetection,
            nightVision);

        Device* prototype =
            creator.createDevice();

        if (copyConfiguration) {

            std::vector<int> ids =
                home.cloneDevices(
                    *prototype, quantity);

            delete prototype;

            for (unsigned int j = 0; j < ids.size(); ++j) {
                std::cout << "Camera " << ids[j]
              << " added." << std::endl;
            }

        return;
        }
        else {

            int id = home.addDevice(prototype);

            if (id > 0) {

                std::cout << "Camera " << id
                          << " added."
                          << std::endl;
            }
        }
    }
}

// Add television


void Menu::addTV() {

    int quantity = readInt("Number of TVs: ");

    if (!home.isRunning()) return;

    if (quantity <= 0) {
        std::cout << "Invalid quantity." << std::endl;
        return;
    }

    for (int i = 0; i < quantity && home.isRunning(); ++i) {

        std::cout << "\n--- TELEVISION CONFIGURATION ---"
                  << "\nS. Samsung"
                  << "\nL. LG"
                  << "\nB. Back"
                  << std::endl;

        char choice = readChoice("Select TV brand: ");

        if (!home.isRunning() || choice == 'B') {
            return;
        }

        while (home.isRunning() && choice != 'S' && choice != 'L') {
            choice = readChoice("Please enter S, L or B: ");

            if (choice == 'B') return;
        }

        if (!home.isRunning()) return;

        std::string brand = (choice == 'S') ? "Samsung" : "LG";

        TVCreator creator(brand);

        int id = home.addDevice(creator.createDevice());

        if (id > 0) {
            std::cout << brand << " Smart TV added."
                      << std::endl;
        }
    }
}


// Add detector family


void Menu::addDetectors() {

    int quantity = readInt("Number of detector families: ");

    if (!home.isRunning()) return;

    if (quantity <= 0) {
        std::cout << "Invalid quantity." << std::endl;
        return;
    }

    for (int i = 0; i < quantity && home.isRunning(); ++i) {

        std::string name =
            readString("Detector family name: ");

        if (!home.isRunning()) return;

        home.addDetectors(name);

        std::cout << "Smoke and Gas Detector added."
                  << std::endl;
    }
}


// Device type selection

bool Menu::selectDeviceType(
    DeviceType& type,
    bool includeSound) {

    std::cout << "\nL. Light"
              << "\nD. Smoke and Gas Detectors"
              << "\nC. Camera"
              << "\nT. Television";

    if (includeSound) {
        std::cout << "\nS. Sound System";
    }

    std::cout << "\nB. Back"
              << std::endl;

    char choice =
        readChoice("Select device type: ");

    switch (choice) {

        case 'L':
            type = LIGHT;
            return true;

        case 'D':
            type = SMOKE_DETECTOR;
            return true;

        case 'C':
            type = CAMERA;
            return true;

        case 'T':
            type = TV;
            return true;

        case 'S':
            if (includeSound) {
                type = SOUND_SYSTEM;
                return true;
            }
            break;

        case 'B':
            return false;
    }

    if (home.isRunning()) {

        std::cout << "Invalid device type."
                  << std::endl;
    }

    return false;
}

// Remove devices

void Menu::removeDeviceMenu() {

    std::cout << "\n--- REMOVE DEVICE ---"
              << std::endl;

    DeviceType type;

    if (!selectDeviceType(type, false)) {
        return;
    }

    home.showDevicesByType(type);

    // Display both members of the detector family

    if (type == SMOKE_DETECTOR) {
        home.showDevicesByType(GAS_DETECTOR);
    }

    int id =
        readInt("Enter device ID: ");

    if (!home.isRunning()) {
        return;
    }

    // SmartHome manages detector family removal

    std::string label = deviceLabel(type, id);

    if (type == TV) {

         Television* television =
        dynamic_cast<Television*>(
            home.findDevice(type, id));

        if (television != 0) {
        label = television->getBrand() + " TV";
         }
    }

    bool removed =
         home.removeDevice(type, id);

    if (removed) {

    std::cout << label
              << " removed."
              << std::endl;
    }
         else {

        std::cout << "Device could not be removed."
                  << std::endl;
        }
    }

// Power on

void Menu::powerOnMenu() {

    std::cout << "\n--- POWER ON DEVICE ---"
              << std::endl;

    DeviceType type;

    if (!selectDeviceType(type, true)) {
        return;
    }

    home.showDevicesByType(type);

    int id = (type == SOUND_SYSTEM)
        ? 1
        : readInt("Enter device ID: ");

    if (!home.isRunning()) {
        return;
    }

    bool result;

    if (type == SMOKE_DETECTOR) {

        bool smokeOn =
            home.powerOnDevice(SMOKE_DETECTOR, id);

        bool gasOn =
            home.powerOnDevice(GAS_DETECTOR, id);

        result = smokeOn && gasOn;
    }
    else {

        result =
            home.powerOnDevice(type, id);
    }

    if (result) {
    std::cout << deviceLabel(type, id)
              << " on" << std::endl;
    }
   else {
    std::cout << "Device could not be powered on."
              << std::endl;
    }
}

// Power off

void Menu::powerOffMenu() {

    std::cout << "\n--- POWER OFF DEVICE ---"
              << std::endl;

    DeviceType type;

    if (!selectDeviceType(type, true)) {
        return;
    }

    if (type == SMOKE_DETECTOR) {

        std::cout << "Critical detectors cannot "
                  << "be powered off."
                  << std::endl;

        return;
    }

    home.showDevicesByType(type);

    int id = (type == SOUND_SYSTEM)
        ? 1
        : readInt("Enter device ID: ");

    if (!home.isRunning()) {
        return;
    }

    bool result =
        home.powerOffDevice(type, id);

     if (result) {
    std::cout << deviceLabel(type, id)
              << " off" << std::endl;
    }
    else {
    std::cout << "Device could not be powered off."
              << std::endl;
    }
}

// Change mode

void Menu::modeMenu() {

    std::cout << "\n--- CHANGE MODE ---"
              << "\nN. Normal"
              << "\nE. Evening"
              << "\nP. Party"
              << "\nC. Cinema"
              << "\nB. Back"
              << std::endl;

    char choice =
        readChoice("Select mode: ");

    if (!home.isRunning() || choice == 'B') {
        return;
    }

    if (!home.changeMode(choice)) {

        std::cout << "Invalid mode."
                  << std::endl;
    }
}

// Change state

void Menu::stateMenu() {

    std::cout << "\n--- CHANGE STATE ---"
              << "\nN. Normal"
              << "\nH. High Performance"
              << "\nL. Low Power"
              << "\nS. Sleep"
              << "\nP. Previous"
              << "\nF. Next"
              << "\nB. Back"
              << std::endl;

    char choice =
        readChoice("Select state: ");

    if (!home.isRunning()) {
        return;
    }

    switch (choice) {

        case 'N':
            home.changeState(NORMAL_STATE);
            break;

        case 'H':
            home.changeState(
                HIGH_PERFORMANCE_STATE);
            break;

        case 'L':
            home.changeState(LOW_POWER_STATE);
            break;

        case 'S':
            home.changeState(SLEEP_STATE);
            break;

        case 'P':
            home.previousState();
            break;

        case 'F':
            home.nextState();
            break;

        case 'B':
            return;

        default:
            std::cout << "Invalid state."
                      << std::endl;
    }
}

// Security settings

void Menu::securityMenu() {

    std::cout << "\n--- SECURITY SETTINGS ---"
              << "\n1. Enable Security"
              << "\n2. Disable Security"
              << "\n3. Notification Settings"
              << "\n4. Back"
              << std::endl;

    int choice =
        readInt("Enter your choice: ");

    if (!home.isRunning()) {
        return;
    }

    switch (choice) {

        case 1:
            home.enableSecurity();
            break;

        case 2:
            home.disableSecurity();
            break;

        case 3:
            notificationMenu();
            break;

        case 4:
            return;

        default:
            std::cout << "Invalid choice."
                      << std::endl;
    }
}

// Notification settings

bool Menu::notificationMenu() {

    std::cout << "\n--- NOTIFICATION SETTINGS ---"
              << "\nS. SMS Notification"
              << "\nA. Alarm Notification"
              << "\nL. Log Notification"
              << "\nN. No Notification"
              << "\nB. Back"
              << std::endl;

    while (home.isRunning()) {

        char choice = readChoice(
            "Select notification method: ");

        if (!home.isRunning() || choice == 'B') {
            return false;
        }

        if (home.setNotification(choice)) {

            std::cout << "Notification method updated."
                      << std::endl;

            return true;
        }

        std::cout << "Invalid notification method."
                  << std::endl;
    }

    return false;
}

// Device event simulation

void Menu::simulationMenu() {

    std::cout << "\n--- SIMULATE DEVICE EVENTS ---"
              << "\n1. Camera Motion Detection"
              << "\n2. Smoke Detection"
              << "\n3. Gas Detection"
              << "\n4. Device Failure"
              << "\n5. Back"
              << std::endl;

    int choice =
        readInt("Enter your choice: ");

    if (!home.isRunning()) {
        return;
    }

    int id;
    bool result = false;

    switch (choice) {

        case 1:

            home.showDevicesByType(CAMERA);

            id = readInt("Enter camera ID: ");

            if (!home.isRunning()) {
                return;
            }

            result = home.simulateMotion(id);
            break;

        case 2:

            home.showDevicesByType(SMOKE_DETECTOR);

            id = readInt("Enter smoke detector ID: ");

            if (!home.isRunning()) {
                return;
            }

            result = home.simulateSmoke(id);
            break;

        case 3:

            home.showDevicesByType(GAS_DETECTOR);

            id = readInt("Enter gas detector ID: ");

            if (!home.isRunning()) {
                return;
            }

            result = home.simulateGas(id);
            break;

        case 4:
            simulateFailureMenu();
            return;

        case 5:
            return;

        default:
            std::cout << "Invalid choice."
                      << std::endl;
            return;
    }

    if (result) {

        std::cout << "Event simulation completed."
                  << std::endl;
    }
    else {

        std::cout << "Event simulation failed. "
                  << "Check the device status and ID."
                  << std::endl;
    }
}

// Device failure simulation

void Menu::simulateFailureMenu() {

    std::cout << "\n--- SIMULATE DEVICE FAILURE ---"
              << "\nL. Light"
              << "\nC. Camera"
              << "\nT. Television"
              << "\nD. Smoke Detector"
              << "\nG. Gas Detector"
              << "\nS. Sound System"
              << "\nB. Back"
              << std::endl;

    char choice =
        readChoice("Select device type: ");

    if (!home.isRunning()) {
        return;
    }

    DeviceType type;

    switch (choice) {

        case 'L':
            type = LIGHT;
            break;

        case 'C':
            type = CAMERA;
            break;

        case 'T':
            type = TV;
            break;

        case 'D':
            type = SMOKE_DETECTOR;
            break;

        case 'G':
            type = GAS_DETECTOR;
            break;

        case 'S':
            type = SOUND_SYSTEM;
            break;

        case 'B':
            return;

        default:
            std::cout << "Invalid device type."
                      << std::endl;
            return;
    }

    home.showDevicesByType(type);

    int id =
        readInt("Enter device ID: ");

    if (!home.isRunning()) {
        return;
    }

    if (home.findDevice(type, id) == 0) {

        std::cout << "Device not found."
                  << std::endl;

        return;
    }

    if (!notificationMenu()) {

        if (home.isRunning()) {

            std::cout << "Failure simulation cancelled."
                      << std::endl;
        }

        return;
    }

    bool result =
        home.simulateFailure(type, id);

    if (result) {

        std::cout << "Device failure simulated."
                  << std::endl;

        std::cout << "Device status: INACTIVE"
                  << std::endl;
    }
    else {

        std::cout << "Device failure simulation failed."
                  << std::endl;
    }
}

// User manual

void Menu::showManual() const {

    std::cout << "\n--- USER MANUAL ---"

              << "\n1. View system and device status."

              << "\n2. Add lights, cameras, TVs "
              << "and detector families."

              << "\n3. Remove devices using their IDs."

              << "\n4. Power on selected devices."

              << "\n5. Power off selected devices."

              << "\n6. Select a home operating mode."

              << "\n7. Change or restore system states."
              << "\n   P: Restore the previous state."
              << "\n   F: Restore the next state, if available."

              << "\n8. Display this manual."

              << "\n9. Display project information."

              << "\n10. Safely shut down the system."

              << "\n11. Configure security and notifications."

              << "\n12. Simulate motion, smoke, gas "
              << "and device failure events."

              << "\n\nCritical devices cannot "
              << "be powered off."

              << "\nSmoke and gas detectors "
              << "are removed as a family."

              << "\nDevice IDs are assigned automatically."

              << "\nPress Y to acknowledge an emergency."

              << std::endl;
}

// About

void Menu::showAbout() const {

    std::cout << "\n--- ABOUT ---"

              << "\nProject: My Sweet Home (MSH)"

              << "\nVersion: 1.0"

              << "\nCourse: CENG 464"

              << "\nDesign Patterns with C++"

              << "\nLanguage: C++98"

              << "\nOSTIM Technical University"

              << "\nSmart Home Management Simulation"
              << "\n\nDevelopers:"
                << "\nEylul Turhan"
                << "\nMustafa Emre Basaran"
                << "\nBatuhan Atalay"
                << "\nOzgur Servan Tepe"
                << "\nMert Keleş"

              << std::endl;
}
