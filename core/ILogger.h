#ifndef I_LOGGER_H
#define I_LOGGER_H

#include <string>

class ILogger {
public:
    virtual ~ILogger() {}

    virtual void log(
        const std::string& message) = 0;
};

#endif
