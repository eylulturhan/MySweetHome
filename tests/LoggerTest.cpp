
#include <iostream>
#include <fstream>
#include <cassert>
#include <cstdio>
#include <string>

#include "core/Logger.h"

int main() {

    std::cout << "MY SWEET HOME (MSH)"
              << std::endl;

    std::cout << "Logger Test\n"
              << std::endl;

    const std::string testFile = "LoggerTest.log";

    std::remove(testFile.c_str());

    Logger logger(testFile);

    // TEST 1: Initial status

    assert(!logger.isOpen());

    std::cout << "[PASS] Initial logger status."
              << std::endl;

    // TEST 2: Open log file

    bool opened = logger.open();

    assert(opened);
    assert(logger.isOpen());

    std::cout << "[PASS] Log file opened."
              << std::endl;

    // TEST 3: Write records

    logger.log("System started.");
    logger.log("Light 1 added.");
    logger.log("Mode changed to Party.");

    logger.close();

    std::ifstream input(testFile.c_str());

    assert(input.is_open());

    std::string line;
    int lineCount = 0;

    while (std::getline(input, line)) {
        ++lineCount;
    }

    input.close();

    assert(lineCount == 3);

    std::cout << "[PASS] Log records written."
              << std::endl;

    // TEST 4: Closed file status

    assert(!logger.isOpen());

    std::cout << "[PASS] Log file closed."
              << std::endl;

    // TEST 5: Persistent logging

    bool reopened = logger.open();

    assert(reopened);

    logger.log("System shutdown.");

    logger.close();

    input.clear();

    input.open(testFile.c_str());

    lineCount = 0;

    while (std::getline(input, line)) {
        ++lineCount;
    }

    input.close();

    assert(lineCount == 4);

    std::cout << "[PASS] Previous logs preserved."
              << std::endl;

    // TEST 6: Timestamp verification

    input.clear();

    input.open(testFile.c_str());

    std::getline(input, line);

    assert(!line.empty());
    assert(line[0] == '[');

    assert(line.find("System started.")
           != std::string::npos);

    input.close();

    std::cout << "[PASS] Timestamp and message verified."
              << std::endl;

    // TEST 7: Automatic file closure

    {
        Logger temporaryLogger(testFile);

        bool result = temporaryLogger.open();

        assert(result);

        temporaryLogger.log(
            "Automatic closure test.");
    }

    input.clear();

    input.open(testFile.c_str());

    lineCount = 0;

    while (std::getline(input, line)) {
        ++lineCount;
    }

    input.close();

    assert(lineCount == 5);

    std::cout << "[PASS] Automatic file closure."
              << std::endl;

    std::cout << "\n--- LOG FILE CONTENT ---"
              << std::endl;

    input.clear();

    input.open(testFile.c_str());

    while (std::getline(input, line)) {

        std::cout << line
                  << std::endl;
    }

    input.close();

    std::cout << "\nALL 7 LOGGER TESTS PASSED."
              << std::endl;

    return 0;
}
