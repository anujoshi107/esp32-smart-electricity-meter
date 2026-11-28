# ESP32 Smart Electricity Meter

An embedded energy monitor that tracks how much electricity an AC load uses during a measurement session. The ESP32 samples voltage and current, calculates real power, and sends energy consumption and estimated cost to a Blynk dashboard.

[Firmware](firmware/smart_meter/smart_meter.ino) · [Dashboard setup](docs/blynk.md) · [Project report (PDF)](docs/project-report.pdf)

## System architecture

```mermaid
flowchart LR
    V["ZMPT101B voltage sensor"] -->|GPIO35| E["ESP32 + EmonLib"]
    I["Conditioned current transformer"] -->|GPIO34| E
    E -->|USB| S["Serial Monitor"]
    E -->|Wi-Fi| B["Blynk dashboard"]
```

EmonLib samples the two AC waveforms together to calculate RMS voltage, RMS current, and real power. The firmware schedules a measurement every two seconds and uses the actual elapsed time between readings to accumulate energy.

## Dashboard readings

| Blynk pin | Reading | What it shows |
| --- | --- | --- |
| `V0` | Voltage (V) | RMS voltage at the monitored load |
| `V1` | Current (A) | RMS current drawn by the load |
| `V2` | Real power (W) | Magnitude of the average of paired voltage × current samples |
| `V3` | Energy (kWh) | Running sum of real power × elapsed hours ÷ 1000 |
| `V4` | Estimated cost (₹) | Session energy × the configured tariff, initially ₹7.50/kWh |

For example, a steady **200 W** load running for **30 minutes** adds **0.10 kWh** to the session and **₹0.75** to the estimated cost at the default tariff.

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
