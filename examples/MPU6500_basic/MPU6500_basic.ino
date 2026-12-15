#include <Wire.h>
#include <MPU6500.h>

MPU6500 mpu;

void setup() {
  Serial.begin(115200);
  Wire.begin();

  Serial.println(F("Initializing MPU6500..."));
  if (!mpu.initialize()) {
    Serial.println(F("Failed to find MPU6500 chip"));
    while (1) delay(10);
  }
  Serial.println(F("MPU6500 found!"));

  mpu.setFullScaleGyroRange(3);     // ±2000 °/s
  mpu.setFullScaleAccelRange(2);    // ±8g
  mpu.setSleepEnabled(false);

  Serial.println(F("Keep sensor STILL for calibration..."));
  delay(2000);

  mpu.calibrate();   // default duration = 10000 ms (10 seconds)
  Serial.println(F("Calibration done. Drift removed."));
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