#ifndef MODE_MANAGER_H
#define MODE_MANAGER_H

#include "IMode.h"

class ModeManager {
private:
    IMode* currentMode;

    DeviceManager& deviceManager;

    ModeManager(const ModeManager&);
    ModeManager& operator=(const ModeManager&);

public:
    ModeManager(DeviceManager& manager);

    ~ModeManager();

    void setMode(IMode* newMode);

    void applyCurrentMode();

    void applyCurrentModeToDevice(
        Device& device);

    std::string getCurrentModeName() const;
};

#endif
