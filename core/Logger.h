#ifndef LOGGER_H
#define LOGGER_H

#include "ILogger.h"
#include <fstream>
#include <string>

class Logger : public ILogger {
private:
    std::ofstream logFile;

    std::string fileName;

    std::string getTimestamp() const;

    Logger(const Logger&);
    Logger& operator=(const Logger&);

public:
    Logger(
        const std::string& fileName =
            "MySweetHome.log");

    virtual ~Logger();

    bool open();

    void close();

    virtual void log(
        const std::string& message);

    bool isOpen() const;

    std::string getFileName() const;
};

#endif
