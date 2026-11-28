# Measurement and calibration

The firmware requests 20 voltage zero crossings per measurement with a 2000 ms timeout. EmonLib calculates real power from paired voltage and current samples. The sketch takes its absolute value, so the dashboard cannot distinguish imported and exported energy.

| Parameter in the sketch | Report value | Effect |
| --- | ---: | --- |
| Voltage calibration | 162.7 | Scales the voltage reading |
| Current calibration | 1.80 | Scales the current reading |
| Phase adjustment | 1.7 | Adjusts the alignment of voltage and current samples |
| Voltage cutoff | 50 V | Lower values zero all three electrical readings |
| Current cutoff | 0.30 A | Lower values zero current and power |
| Power cutoff | 5 W | Lower values display zero power. Integration requires more than 5 W. |

These constants describe the reported setup. Sensor conditioning and ADC scaling affect the result. Compare RMS voltage, current and real power against a reference meter on the assembled prototype before interpreting the cost estimate. Small standby loads can fall below the cutoffs.

## Worked example

For a steady measured load of 100 W over 30 minutes, the expected increment is 100 × 0.5 / 1000 = **0.05 kWh**, or **₹0.375** at the configured tariff. This is an arithmetic example. The sketch uses actual elapsed milliseconds between updates.

## Session behavior

- Voltage present, current below threshold → zero power, previous energy retained.
- All three filtered readings zero → energy and bill reset.
- ESP32 restarts → a new session begins at zero.
- Dashboard disconnected → serial output and local calculations continue after setup, subject to measurement and connection timeouts.
