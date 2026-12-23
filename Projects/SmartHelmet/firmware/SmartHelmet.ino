/*
 * Smart Helmet - reconstructed ESP32 + MPU6050 starter firmware
 *
 * IMPORTANT:
 * This is newly written example firmware, NOT recovered original source.
 * Validate wiring, sensor calibration and event thresholds on your hardware.
 * This is not a certified safety device.
 */

#include <Arduino.h>
#include <Wire.h>
#include "BluetoothSerial.h"

BluetoothSerial SerialBT;

static constexpr uint8_t MPU6050_ADDR = 0x68;
static constexpr int I2C_SDA_PIN = 21;  // Example ESP32 DevKit mapping
static constexpr int I2C_SCL_PIN = 22;  // Example ESP32 DevKit mapping
static constexpr float GRAVITY = 9.80665f;

// Illustrative thresholds only. Calibrate and validate before use.
static constexpr float LOW_G_THRESHOLD = 0.45f;
static constexpr float IMPACT_G_THRESHOLD = 2.5f;
static constexpr uint32_t EVENT_COOLDOWN_MS = 3000;

uint32_t lastEventMs = 0;

bool writeRegister(uint8_t reg, uint8_t value) {
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(reg);
  Wire.write(value);
  return Wire.endTransmission() == 0;
}

bool readAcceleration(int16_t &ax, int16_t &ay, int16_t &az) {
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(0x3B); // ACCEL_XOUT_H
  if (Wire.endTransmission(false) != 0) return false;

  if (Wire.requestFrom(MPU6050_ADDR, (uint8_t)6, (uint8_t)true) != 6) {
    return false;
  }

  ax = (int16_t)((Wire.read() << 8) | Wire.read());
  ay = (int16_t)((Wire.read() << 8) | Wire.read());
  az = (int16_t)((Wire.read() << 8) | Wire.read());
  return true;
}

void reportStatus(const char *status, float magnitudeG) {
  String message = String(status) + ",accel_g=" + String(magnitudeG, 2);
  Serial.println(message);
  if (SerialBT.hasClient()) SerialBT.println(message);
}

void setup() {
  Serial.begin(115200);
  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);

  SerialBT.begin("SmartHelmet");

  // Wake MPU6050 from sleep mode.
  if (!writeRegister(0x6B, 0x00)) {
    Serial.println("ERROR: MPU6050 not responding. Check I2C wiring/address.");
    reportStatus("SENSOR_ERROR", 0.0f);
    return;
  }

  Serial.println("Smart Helmet reconstruction started.");
  Serial.println("Thresholds are illustrative; validate before any real use.");
}

void loop() {
  int16_t rawAx, rawAy, rawAz;

  if (!readAcceleration(rawAx, rawAy, rawAz)) {
    reportStatus("SENSOR_ERROR", 0.0f);
    delay(250);
    return;
  }

  // MPU6050 default +/-2g sensitivity: 16384 LSB/g.
  const float ax = rawAx / 16384.0f;
  const float ay = rawAy / 16384.0f;
  const float az = rawAz / 16384.0f;
  const float magnitudeG = sqrtf(ax * ax + ay * ay + az * az);

  const uint32_t now = millis();
  const bool possibleImpact = magnitudeG >= IMPACT_G_THRESHOLD;
  const bool possibleFreeFall = magnitudeG <= LOW_G_THRESHOLD;

  if ((possibleImpact || possibleFreeFall) &&
      (now - lastEventMs >= EVENT_COOLDOWN_MS)) {
    lastEventMs = now;
    reportStatus(possibleImpact ? "POSSIBLE_IMPACT" : "POSSIBLE_FREE_FALL",
                 magnitudeG);
  } else {
    reportStatus("NORMAL", magnitudeG);
  }

  delay(100);
}
