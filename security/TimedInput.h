#ifndef TIMED_INPUT_H
#define TIMED_INPUT_H

class TimedInput {
public:
    static void waitSeconds(
        unsigned int seconds);

    static bool waitForAcknowledgement(
        unsigned int timeoutSeconds);

    static void clearPendingInput();
};

#endif
