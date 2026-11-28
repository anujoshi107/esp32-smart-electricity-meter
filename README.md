# ESP32 Smart Electricity Meter

An embedded energy monitor that tracks how much electricity an AC load uses during a measurement session. The ESP32 samples voltage and current, calculates real power, and sends energy consumption and estimated cost to a Blynk dashboard.

[Firmware](firmware/smart_meter/smart_meter.ino) · [Dashboard setup](docs/blynk.md) · [Project report (PDF)](docs/project-report.pdf)

![Laptop showing live Blynk gauges beside the ESP32 metering prototype](docs/images/bench-demo.jpg)

*Bench demonstration with the current, voltage, and power gauges visible on the laptop.*

## Project objective

A laptop charger draws different amounts of power as the battery charges and the computer’s workload changes. Its rated wattage alone cannot tell you how much a particular session costs. This project measures the load over time and connects three quantities on one dashboard: watts at the current moment, kilowatt-hours accumulated during the session, and their value in rupees.

## System architecture

```mermaid
flowchart LR
    V["ZMPT101B voltage sensor"] -->|GPIO35| E["ESP32 + EmonLib"]
    I["Conditioned current transformer"] -->|GPIO34| E
    E -->|USB| S["Serial Monitor"]
    E -->|Wi-Fi| B["Blynk dashboard"]
```

EmonLib samples the two AC waveforms together to calculate RMS voltage, RMS current, and real power. The firmware schedules a measurement every two seconds and uses the actual elapsed time between readings to accumulate energy.

## Hardware build

![Close-up of the ESP32, breadboard, sensing modules, and switched socket used in the prototype](docs/images/meter-hardware.jpg)

*Hardware assembly used for the laboratory demonstration. The photograph documents the prototype; continuous operation would require a protected, enclosed AC section.*

| Component | Role in the prototype |
| --- | --- |
| ESP32 development board | Reads both analog channels, processes samples, and sends results over Wi-Fi. |
| ZMPT101B voltage module | Supplies the voltage waveform to GPIO35 on ADC1. |
| Conditioned current sensor | Supplies the current waveform to GPIO34 on ADC1. The conditioning stage adapts the sensor signal to the ADC input range. |
| Laptop charger | Provides a variable load for the demonstration. Its instantaneous draw can be observed as the computer’s operating conditions change. |

## How the firmware calculates consumption

1. **Sample the waveforms.** The sketch configures the ADC for 12-bit readings. Each call to `emon.calcVI(20, 2000)` requests 20 voltage zero crossings with a 2,000 ms timeout.
2. **Calculate real power.** EmonLib averages paired voltage and current samples. Their timing matters for a charger because the current waveform can differ in shape and phase from the voltage waveform. The sketch reports the magnitude of real power.
3. **Filter low readings.** Voltage below 50 V, current below 0.30 A, and power below 5 W are treated as zero for their respective readings. Energy accumulates only when the filtered power exceeds 5 W.
4. **Accumulate and publish.** The firmware converts the milliseconds since the last update to hours, adds the energy increment to the session total, and applies the flat tariff. It prints readings to Serial Monitor and sends them to Blynk when connected.

## Dashboard readings

| Blynk pin | Reading | What it shows |
| --- | --- | --- |
| `V0` | Voltage (V) | RMS voltage at the monitored load |
| `V1` | Current (A) | RMS current drawn by the load |
| `V2` | Real power (W) | Magnitude of the average of paired voltage × current samples |
| `V3` | Energy (kWh) | Running sum of real power × elapsed hours ÷ 1000 |
| `V4` | Estimated cost (₹) | Session energy × the configured tariff, initially ₹7.50/kWh |

## Laboratory results

During the laptop-charger test, the report recorded the following sample and confirmed that the ESP32 sent it to Blynk. The photograph above captures a different moment in the demonstration.

| RMS voltage | RMS current | Real power | Session energy | Estimated cost |
| ---: | ---: | ---: | ---: | ---: |
| 236.03 V | 0.772 A | 149.93 W | 0.000438 kWh | ₹0.0033 |

The energy reading corresponds to **0.438 Wh**. At ₹7.50 per kWh, the calculated cost is ₹0.003285, which rounds to the reported ₹0.0033. This checks the conversion from energy to cost. Establishing measurement accuracy would require comparison with a reference wattmeter across multiple loads.

*Source: Table 8.1, page 27 of the [project report](docs/project-report.pdf).*

## Run the project

1. **Prepare Arduino IDE.** Install the **esp32** board package by Espressif Systems and the **Blynk** and **EmonLib** libraries. Select **ESP32 Dev Module** and the board’s USB port.
2. **Configure Blynk.** Create an ESP32 Wi-Fi template and a device. Add five virtual-pin datastreams using the table above. The [dashboard guide](docs/blynk.md) covers data types, widgets, and the regional server setting.
3. **Set local credentials.** Copy [secrets.example.h](firmware/smart_meter/secrets.example.h) to `secrets.h` in the same folder. Enter the template ID, template name, device token, Wi-Fi name, and password. Git ignores this local file.
4. **Upload and check.** Open [smart_meter.ino](firmware/smart_meter/smart_meter.ino), verify the sketch, and upload it. Open Serial Monitor at **115200 baud**. On an assembled prototype, compare the serial readings with the corresponding dashboard values.

## Calibration and session behavior

| Condition | Meter behavior |
| --- | --- |
| Current falls below 0.30 A while voltage remains above its cutoff | Current and power read zero. The previous energy total is retained. |
| Voltage falls below 50 V | The firmware clears all three electrical readings and resets the energy and cost totals. |
| ESP32 restarts | A new session starts at zero because the totals are held in RAM. |
| Blynk disconnects during a session | Local calculations and serial output continue. Dashboard updates resume when the device reconnects. |

The calibration constants and noise cutoffs reflect the reported prototype. For the complete thresholds, phase adjustment, and reference-meter checks, see the [measurement notes](docs/measurement.md). The [35-page project report](docs/project-report.pdf) includes the hardware design, prototype observations, and original sketch.

## Proposed improvements

- **Validate measurement accuracy** against a reference wattmeter at several load levels, including a resistive load and a charger. Measure phase error and repeatability.
- **Retain energy across power loss** using wear-aware nonvolatile storage and restore the last recorded total at startup.
- **Support billing periods** with timestamped readings, monthly usage summaries, and configurable tariff slabs and fixed charges.
