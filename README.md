# ESP32 Smart Electricity Meter

An ESP32 prototype that measures AC voltage, current and real power, estimates the energy consumed by a load, and displays the running cost in Blynk.

## How it works

A ZMPT101B voltage sensor and a conditioned current transformer feed two analog inputs on the ESP32. EmonLib samples both waveforms and calculates RMS voltage, RMS current and real power. Every two seconds, the sketch filters low readings, integrates the power over the elapsed time and publishes five values to Blynk. The serial monitor also prints the measurements.

| Measurement | Input or calculation | Blynk pin |
| --- | --- | --- |
| Voltage (V) | Voltage waveform on GPIO35 | V0 |
| Current (A) | Current waveform on GPIO34 | V1 |
| Real power (W) | Mean of paired voltage and current samples, reported as a magnitude | V2 |
| Energy (kWh) | Accumulated power × elapsed hours / 1000 | V3 |
| Estimated bill (₹) | Energy × ₹7.50/kWh | V4 |

## Run the firmware

1. In Arduino IDE, install the **esp32** board package by Espressif Systems. Select **ESP32 Dev Module** and the board's USB port.
2. Install **Blynk** and **EmonLib** using Library Manager.
3. Set up the [Blynk dashboard](docs/blynk.md).
4. Copy [secrets.example.h](firmware/smart_meter/secrets.example.h) to `secrets.h` in the same directory. Fill in your template ID, template name, device token, Wi-Fi name and password. Git ignores this local file.
5. Open [smart_meter.ino](firmware/smart_meter/smart_meter.ino), verify and upload. Open Serial Monitor at **115200 baud**. With an assembled, calibrated prototype, compare the serial readings with the dashboard.

## Measurement limits

The sketch preserves the behavior of Appendix B. It holds the totals in RAM, so restarting the ESP32 clears them. A sample with zero voltage, current and power also clears them. With voltage present and current below the cutoff, the device retains the previous total. The tariff is a flat demonstration rate. See the [measurement notes](docs/measurement.md) for thresholds and a worked example.

The [35-page project report](docs/project-report.pdf) contains the hardware design, prototype observations and original source listing.
