# Reconstruction notes

The author reported that the original Smart Helmet prototype used:
- ESP32
- MPU6050
- Bluetooth communication
- Blynk IoT mobile application
- Motion monitoring and fall-detection status

The original source code, exact ESP32 board, pin mapping, sensor calibration, Blynk template/datastream configuration and measured test results were lost with the device.

This repository therefore contains a newly authored starter sketch and documentation, not a recovery of the original implementation. The sample uses an example ESP32 I2C pin mapping and illustrative acceleration thresholds. It has not been compiled against the author's exact board or tested on physical hardware.

Before claiming a working implementation:
1. Confirm the board and pin mapping.
2. Verify MPU6050 address and raw readings.
3. Calibrate sensor orientation and thresholds.
4. Implement and test Blynk datastreams using a new template.
5. Validate event detection in controlled tests and document results.
