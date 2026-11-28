#include "secrets.h"
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <EmonLib.h>
#include <math.h>

EnergyMonitor emon;
#define VOLTAGE_PIN 35
#define CURRENT_PIN 34

float vCalibration = 162.7;
float currCalibration = 1.80;
float costPerUnit = 7.5;
float voltageCutoff = 50.0;
float currentCutoff = 0.30;
float powerCutoff = 5.0;
float totalKWh = 0.0, totalCost = 0.0;
unsigned long lastMillis = 0;
BlynkTimer timer;

void calculateAndSendData() {
  emon.calcVI(20, 2000);
  float voltage = emon.Vrms;
  float current = emon.Irms;
  float power = emon.realPower;
  if (power < 0) power = fabs(power);
  if (voltage < voltageCutoff) voltage = 0;
  if (voltage == 0) { current = 0; power = 0; }
  if (current < currentCutoff) current = 0;
  if (power < powerCutoff || voltage == 0 || current == 0)
    power = 0;
  // Demo source resets totals at zero measurement;
  // this behavior is unsuitable for utility billing.
  if (voltage == 0 && current == 0 && power == 0) {
    totalKWh = 0; totalCost = 0;
  }
  unsigned long now = millis();
  float hours = (now - lastMillis) / 3600000.0;
  lastMillis = now;
  if (power > powerCutoff) totalKWh += power * hours / 1000;
  totalCost = totalKWh * costPerUnit;
  Serial.print("Voltage: "); Serial.println(voltage);
  Serial.print("Current: "); Serial.println(current);
  Serial.print("Power: "); Serial.println(power);
  Serial.print("Energy: "); Serial.println(totalKWh, 6);
  Serial.print("Bill: "); Serial.println(totalCost, 4);
  if (Blynk.connected()) {
    Blynk.virtualWrite(V0, voltage);
    Blynk.virtualWrite(V1, current);
    Blynk.virtualWrite(V2, power);
    Blynk.virtualWrite(V3, String(totalKWh, 6));
    Blynk.virtualWrite(V4, String(totalCost, 4));
  }
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);
  emon.voltage(VOLTAGE_PIN, vCalibration, 1.7);
  emon.current(CURRENT_PIN, currCalibration);
  WiFi.begin(ssid, pass);
  Blynk.config(BLYNK_AUTH_TOKEN, "blr1.blynk.cloud", 80);
  Blynk.connect(10000);
  lastMillis = millis();
  timer.setInterval(2000L, calculateAndSendData);
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    Blynk.run();
    if (!Blynk.connected()) Blynk.connect(1000);
  }
  timer.run();
}
