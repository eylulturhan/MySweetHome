#include "Logger.h"
#include <iostream>
#include <ctime>

Logger::Logger(const std::string& fileName)
    : fileName(fileName) {
}

Logger::~Logger() {
    close();
}

bool Logger::open() {
    if (logFile.is_open()) {
        return true;
    }

    logFile.clear();

    logFile.open(
        fileName.c_str(),
        std::ios::out | std::ios::app);

    if (!logFile.is_open()) {

        std::cerr << "Unable to open log file."
                  << std::endl;

        return false;
    }

    return true;
}

void Logger::close() {
    if (logFile.is_open()) {

        logFile.flush();

        logFile.close();
    }
}

std::string Logger::getTimestamp() const {

    std::time_t currentTime = std::time(0);

    std::tm* localTime =
        std::localtime(&currentTime);

    if (localTime == 0) {
        return "Unknown time";
    }

    char buffer[80];

    if (std::strftime(
            buffer,
            sizeof(buffer),
            "%Y-%m-%d %H:%M:%S",
            localTime) == 0) {

        return "Unknown time";
    }

    return std::string(buffer);
}

void Logger::log(const std::string& message) {

    if (!logFile.is_open()) {
        return;
    }

    logFile << "[" << getTimestamp() << "] "
            << message
            << std::endl;
}

bool Logger::isOpen() const {
    return logFile.is_open();
}

std::string Logger::getFileName() const {
    return fileName;
}
