#ifndef LOGGER_H
#define LOGGER_H

#include <fstream>
#include <string>

class Logger {
private:
    std::ofstream logFile;

    std::string fileName;

    std::string getTimestamp() const;

    Logger(const Logger&);
    Logger& operator=(const Logger&);

public:
    Logger(
        const std::string& fileName = "MySweetHome.log");

    ~Logger();

    bool open();

    void close();

    void log(const std::string& message);

    bool isOpen() const;

    std::string getFileName() const;
};

#endif
