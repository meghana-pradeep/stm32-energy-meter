#pragma once
#include <cmath>
#include <cstdint>

struct Reading {
    float vrms;
    float irms;
    float watts;
    float va;
    float pf;
};

struct MeterWindow {
    unsigned count = 0;
    float meanV = 0;
    float meanI = 0;
    float sumV2 = 0;
    float sumI2 = 0;
    float sumVI = 0;
    bool clipped = false;

    void add(uint16_t v, uint16_t i) {
        clipped |= v == 0 || v == 4095 || i == 0 || i == 4095;
        ++count;
        float dv = v - meanV;
        float di = i - meanI;
        meanV += dv / count;
        meanI += di / count;
        sumV2 += dv * (v - meanV);
        sumI2 += di * (i - meanI);
        sumVI += dv * (i - meanI);
    }

    Reading reading(float voltsPerCount, float ampsPerCount) const {
        if (count == 0) return {};
        float vrms = std::sqrt(sumV2 / count) * voltsPerCount;
        float irms = std::sqrt(sumI2 / count) * ampsPerCount;
        float watts = sumVI / count * voltsPerCount * ampsPerCount;
        float va = vrms * irms;
        float pf = va > 0 ? watts / va : 0;
        return {vrms, irms, watts, va, pf};
    }
};

