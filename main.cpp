#include <Arduino.h>
#include "sampling.h"
#include "meter.h"

constexpr uint32_t periodUs = 500;
constexpr unsigned windowSamples = 2000;
constexpr float voltsPerCount = 0.01f;
constexpr float ampsPerCount = 0.001f;
double wattHours;

void setup() {
    Serial.begin(115200);
    analogReadResolution(12);
    Serial.println("uptime_ms,vrms,irms,watts,va,pf,net_wh");
}

void loop() {
    MeterWindow window;
    uint32_t deadline = micros() + periodUs;
    bool valid = true;
    for (unsigned index = 0; index < windowSamples; ++index) {
        if (!waitForSample(deadline, periodUs)) valid = false;
        uint16_t voltage = analogRead(A0);
        uint16_t current = analogRead(A1);
        window.add(voltage, current);
    }
    if (!valid || window.clipped) {
        Serial.println("# discarded window: timing or clipping");
        return;
    }
    auto result = window.reading(voltsPerCount, ampsPerCount);
    wattHours += result.watts * (windowSamples * periodUs / 3600000000.0);
    Serial.print(millis());
    Serial.print(','); Serial.print(result.vrms, 4);
    Serial.print(','); Serial.print(result.irms, 4);
    Serial.print(','); Serial.print(result.watts, 4);
    Serial.print(','); Serial.print(result.va, 4);
    Serial.print(','); Serial.print(result.pf, 4);
    Serial.print(','); Serial.println(wattHours, 6);
}

