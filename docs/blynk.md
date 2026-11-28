# Blynk dashboard

Create a Blynk template for an ESP32 using Wi-Fi, then create a device from that template. Use the template ID and name and the device's authentication token in the local firmware configuration.

Add five **Virtual Pin** datastreams. Select **Double** for each and set the allowed ranges to cover the readings from your prototype.

| Pin | Name | Unit | Suggested widget |
| --- | --- | --- | --- |
| V0 | Voltage | V | Gauge |
| V1 | Current | A | Gauge |
| V2 | Real power | W | Gauge |
| V3 | Energy | kWh | Value display |
| V4 | Estimated bill | ₹ | Value display |

Bind each widget to its matching stream. Allow enough decimal places on V3 and V4 to see changes during short demonstrations. The report's sketch uses the Bangalore server hostname `blr1.blynk.cloud`. If your device is assigned a different region, update the hostname in `Blynk.config()`.

If serial values update while the dashboard stays offline, check the device token, Wi-Fi settings and server hostname. The sketch sends current readings while connected and has no queue for missed updates.
