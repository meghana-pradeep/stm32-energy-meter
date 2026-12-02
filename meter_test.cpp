#include "meter.h"
#include <cassert>

int main() {
    MeterWindow inPhase;
    MeterWindow reversed;
    MeterWindow quadrature;
    MeterWindow idle;
    for (int sample = 0; sample < 2000; ++sample) {
        double phase = sample * 6.283185307179586 / 40;
        auto v = static_cast<uint16_t>(std::lround(2048 + 1000 * std::sin(phase)));
        auto i = static_cast<uint16_t>(std::lround(1800 + 500 * std::sin(phase)));
        auto q = static_cast<uint16_t>(std::lround(1800 + 500 * std::cos(phase)));
        inPhase.add(v, i);
        reversed.add(v, 3600 - i);
        quadrature.add(v, q);
        idle.add(2048, 1800);
    }
    auto result = inPhase.reading(0.01f, 0.001f);
    assert(std::abs(result.vrms - 7.071f) < 0.005f);
    assert(std::abs(result.irms - 0.3536f) < 0.001f);
    assert(std::abs(result.watts - 2.5f) < 0.005f);
    assert(std::abs(result.pf - 1.0f) < 0.001f);
    assert(std::abs(reversed.reading(0.01f, 0.001f).watts + 2.5f) < 0.005f);
    assert(std::abs(quadrature.reading(0.01f, 0.001f).watts) < 0.005f);
    assert(idle.reading(0.01f, 0.001f).watts == 0);
    assert(!inPhase.clipped);
    inPhase.add(4095, 2048);
    assert(inPhase.clipped);
}

