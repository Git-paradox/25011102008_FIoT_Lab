# Smart Helmet Monitoring System

> **Reconstructed portfolio scaffold — not the original recovered source code.**
>
> The original device and project files are unavailable. This repository documents the project based on the features previously described by its author and provides a clean starting-point implementation. The firmware and example pin mapping have **not** been verified against the original hardware.

## Overview

An ESP32-based smart helmet prototype using an MPU6050 inertial measurement unit to monitor motion and flag possible fall/impact events. The described prototype also used Bluetooth communication and the Blynk IoT mobile application for status monitoring.

## Intended features

- Read accelerometer and gyroscope data from an MPU6050 over I2C.
- Calculate acceleration magnitude and apply a simple threshold-based event heuristic.
- Report normal / possible-impact status over Bluetooth serial.
- Provide a starting point for integrating the Blynk IoT dashboard.

**Safety note:** This is an educational prototype, not certified protective equipment or a safety-critical fall detector. Threshold-based detection can produce false positives and false negatives. Do not rely on it for emergency response or rider safety.

## Hardware (example configuration)

| Component | Example connection |
|---|---|
| ESP32 DevKit | Main controller |
| MPU6050 VCC | 3.3V (check your module specification) |
| MPU6050 GND | GND |
| MPU6050 SDA | GPIO 21 |
| MPU6050 SCL | GPIO 22 |

The pin mapping is a common ESP32 example, **not a confirmed record of the original wiring**. Check your board and sensor breakout before powering it.

## Firmware

The Arduino sketch is in [firmware/SmartHelmet.ino](firmware/SmartHelmet.ino).

### Build

1. Install Arduino IDE and the ESP32 board package.
2. Select the correct ESP32 board and serial port.
3. Connect the MPU6050 using the wiring appropriate for your board.
4. Open `firmware/SmartHelmet.ino` and upload.
5. Open Serial Monitor at 115200 baud.
6. Pair with the ESP32 Bluetooth device named `SmartHelmet` and inspect its status messages.

The sketch uses the Arduino `Wire` and ESP32 `BluetoothSerial` libraries. BluetoothSerial requires an ESP32 variant that supports Bluetooth Classic.

## Blynk integration

The original project was described as using Blynk IoT. The original Blynk template, datastream definitions, credentials and source files were not available, so they are **not recreated or claimed to work here**. To restore that integration, add your own Blynk template/device configuration and credentials, then publish the event and sensor values to matching datastreams. Never commit device auth tokens or Wi-Fi credentials.

## Limitations and next steps

- Calibrate the sensor and validate thresholds on the actual mounted device.
- Add a robust state machine, event cooldown and sensor-failure handling.
- Reintroduce Blynk using a newly configured template.
- Add battery monitoring and a reliable alert mechanism.
- Test false-positive and false-negative rates under controlled conditions.
- Record actual board revision, pinout, wiring photographs and measured results.

## Project status

This repository is a transparent reconstruction scaffold created because the original project files were lost. It should not be represented as the recovered original firmware or as a hardware-validated implementation until it has been rebuilt and tested.
