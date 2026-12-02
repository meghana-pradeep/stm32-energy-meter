# STM32 Single-Phase Energy Meter

A bench prototype that calculates AC RMS voltage and current, real power, apparent power, signed power factor and net watt-hours from two low-voltage waveforms. Each window removes the measured DC offset independently on each channel.

Install PlatformIO Core, plug in the Nucleo ST-LINK USB port and run these commands from this repository.

```sh
pio run
pio run -t upload
pio device monitor
```

Use an isolated low-voltage two-channel signal source. Connect its reference to Nucleo GND, channel 1 to A0 and channel 2 to A1. Configure and verify both outputs at the connected inputs for about 1.65 V DC offset and 1.0 V peak-to-peak at 50 Hz or 60 Hz. Keep each ADC input within 0 to 3.3 V. Never connect this circuit directly to AC mains.

The default voltage and current scales are demonstration values. Adjust `voltsPerCount` and `ampsPerCount` against known references if you have calibrated input channels. With clean signals at 0°, 90° and 180°, expect power factor near +1, 0 and −1 respectively. The channels are read sequentially, so ADC acquisition skew affects phase accuracy. Reporting gaps and discarded windows are excluded from the accumulated energy, which resets on reboot.

Run the calculation tests with a C++ compiler.

```sh
g++ -std=c++11 -Iinclude tests/meter_test.cpp -o meter_test
./meter_test
```

