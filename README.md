# MPU6500 / MPU6050 Arduino Library (Gyro + Accelerometer IMU, I2C)

[![Release](https://img.shields.io/github/v/release/Hasan-Ayub/MPU6500)](https://github.com/Hasan-Ayub/MPU6500/releases/latest)
[![License](https://img.shields.io/badge/license-MIT-green.svg)](https://github.com/Hasan-Ayub/MPU6500)
[![Arduino](https://img.shields.io/badge/Arduino-library-00979D.svg)](https://www.arduino.cc/)

A lightweight **MPU6050 library** / **MPU6500 library** for **Arduino** that reads 6-axis **gyro** and **accelerometer** data over **I2C** (IMU sensor). It keeps the familiar **MPU6050 command names** (drop-in style API) and adds built-in **drift calibration** so your motion readings stay stable.

If you are searching for an *Arduino MPU6050* or *Arduino MPU6500* gyro/accelerometer IMU sensor library with auto-calibration, this library is designed for that use case.

## MPU6050-compatible (works unchanged)

Both class names work:

```cpp
#include <Wire.h>
#include <MPU6500.h>

MPU6050 mpu;  // works (MPU6050-compatible alias)
```

```cpp
#include <Wire.h>
#include <MPU6500.h>

MPU6500 mpu;  // also works
```

## Features

- MPU6050-compatible API / command names (easy migration)
- 6-axis motion: accelerometer + gyroscope (gyro)
- I2C IMU sensor interface (`Wire`)
- Auto-calibration to remove gyro/accelerometer drift (`calibrate()`)
- Read raw or calibrated motion data
- Temperature reading
- Simple Arduino IDE install via ZIP

## Download (ZIP)

- Latest release ZIP: https://github.com/Hasan-Ayub/MPU6500/releases/latest
- Direct v1.3.0 ZIP: https://github.com/Hasan-Ayub/MPU6500/archive/refs/tags/v1.3.0.zip
- Releases: https://github.com/Hasan-Ayub/MPU6500/releases

## Install in Arduino IDE (3 steps)

1. Download the ZIP: https://github.com/Hasan-Ayub/MPU6500/archive/refs/tags/v1.3.0.zip
2. In Arduino IDE, go to **Sketch ? Include Library ? Add .ZIP Library...** and select the downloaded ZIP file.
3. Restart Arduino IDE, then open **File ? Examples ? MPU6500 ? MPU6500_basic** and compile/upload.

## Quick Start

```cpp
#include <Wire.h>
#include <MPU6500.h>

MPU6500 mpu; // or: MPU6050 mpu;

void setup() {
  Serial.begin(115200);
  Wire.begin();

  if (!mpu.initialize()) {
    Serial.println("Failed to find MPU6500/MPU6050 chip");
    while (1) delay(10);
  }

  mpu.setFullScaleGyroRange(3);   // ±2000 °/s
  mpu.setFullScaleAccelRange(2);  // ±8g
  mpu.setSleepEnabled(false);

  Serial.println("Keep sensor STILL for calibration...");
  delay(2000);
  mpu.calibrate(); // records for 10 seconds and removes drift
  Serial.println("Calibration done.");
}

void loop() {
  int16_t ax, ay, az, gx, gy, gz;
  mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);

  Serial.print("Accel: ");
  Serial.print(ax); Serial.print(", ");
  Serial.print(ay); Serial.print(", ");
  Serial.print(az);
  Serial.print(" | Gyro: ");
  Serial.print(gx); Serial.print(", ");
  Serial.print(gy); Serial.print(", ");
  Serial.print(gz);
  Serial.print(" | Temp: ");
  Serial.println(mpu.getTemperature());

  delay(100);
}
```

## API / Commands

- `initialize(address = 0x68)`
- `testConnection()`
- `setSleepEnabled(enabled)`
- `setFullScaleGyroRange(range)`
- `setFullScaleAccelRange(range)`
- `getRawMotion6(ax, ay, az, gx, gy, gz)`
- `getMotion6(ax, ay, az, gx, gy, gz)`
- `getAccelerationX()`, `getAccelerationY()`, `getAccelerationZ()`
- `getRotationX()`, `getRotationY()`, `getRotationZ()`
- `getTemperature()`
- `calibrate(durationMs = 10000)`
- `calibrateGyro(durationMs = 10000)`
- `calibrateAccel(durationMs = 10000)`
- `setGyroOffsets(x, y, z)`
- `setAccelOffsets(x, y, z)`
- `setOffsets(gx, gy, gz, ax, ay, az)`
- `isCalibrated()`

## Keywords (for search)

MPU6050 library, MPU6500 library, Arduino MPU6050, Arduino MPU6500, MPU6050 Arduino, MPU6500 Arduino, gyro, gyroscope, accelerometer, IMU, I2C, motion sensor, 6-axis sensor, drift calibration, auto calibration, Arduino sensor library.

## Repository

https://github.com/Hasan-Ayub/MPU6500