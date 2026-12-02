#pragma once
#include <Arduino.h>

inline bool waitForSample(uint32_t &deadline, uint32_t period) {
    int32_t remaining;
    do {
        remaining = static_cast<int32_t>(deadline - micros());
    } while (remaining > 0);
    deadline += period;
    return remaining > -static_cast<int32_t>(period);
}

