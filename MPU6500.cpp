#include "MPU6500.h"

MPU6500::MPU6500() {
  _gxOff = 0; _gyOff = 0; _gzOff = 0;
  _axOff = 0; _ayOff = 0; _azOff = 0;
  _calibrated = false;
}

bool MPU6500::initialize(uint8_t address) {
  _addr = address;
  Wire.begin();

  writeByte(MPU6500_RA_PWR_MGMT_1, 0x00);
  delay(100);

  return testConnection();
}

bool MPU6500::testConnection() {
  return readByte(MPU6500_RA_WHO_AM_I) == MPU6500_WHO_AM_I;
}

void MPU6500::setSleepEnabled(bool enabled) {
  uint8_t reg = readByte(MPU6500_RA_PWR_MGMT_1);
  if (enabled) reg |= 0x40;
  else         reg &= 0xBF;
  writeByte(MPU6500_RA_PWR_MGMT_1, reg);
}

void MPU6500::setFullScaleGyroRange(uint8_t range) {
  writeByte(MPU6500_RA_GYRO_CONFIG, range << 3);
}

void MPU6500::setFullScaleAccelRange(uint8_t range) {
  writeByte(MPU6500_RA_ACCEL_CONFIG, range << 3);
}

void MPU6500::getRawMotion6(int16_t* ax, int16_t* ay, int16_t* az,
                            int16_t* gx, int16_t* gy, int16_t* gz) {
  uint8_t buf[14];
  readBytes(MPU6500_RA_ACCEL_XOUT_H, 14, buf);

  *ax = ((int16_t)buf[0] << 8) | buf[1];
  *ay = ((int16_t)buf[2] << 8) | buf[3];
  *az = ((int16_t)buf[4] << 8) | buf[5];
  *gx = ((int16_t)buf[8] << 8) | buf[9];
  *gy = ((int16_t)buf[10] << 8) | buf[11];
  *gz = ((int16_t)buf[12] << 8) | buf[13];
}

void MPU6500::getMotion6(int16_t* ax, int16_t* ay, int16_t* az,
                         int16_t* gx, int16_t* gy, int16_t* gz) {
  getRawMotion6(ax, ay, az, gx, gy, gz);

  if (_calibrated) {
    *ax -= _axOff;
    *ay -= _ayOff;
    *az -= _azOff;
    *gx -= _gxOff;
    *gy -= _gyOff;
    *gz -= _gzOff;
  }
}

int16_t MPU6500::getAccelerationX() {
  int16_t x;
  getMotion6(&x, nullptr, nullptr, nullptr, nullptr, nullptr);
  return x;
}
int16_t MPU6500::getAccelerationY() {
  int16_t y;
  getMotion6(nullptr, &y, nullptr, nullptr, nullptr, nullptr);
  return y;
}
int16_t MPU6500::getAccelerationZ() {
  int16_t z;
  getMotion6(nullptr, nullptr, &z, nullptr, nullptr, nullptr);
  return z;
}

int16_t MPU6500::getRotationX() {
  int16_t x;
  getMotion6(nullptr, nullptr, nullptr, &x, nullptr, nullptr);
  return x;
}
int16_t MPU6500::getRotationY() {
  int16_t y;
  getMotion6(nullptr, nullptr, nullptr, nullptr, &y, nullptr);
  return y;
}
int16_t MPU6500::getRotationZ() {
  int16_t z;
  getMotion6(nullptr, nullptr, nullptr, nullptr, nullptr, &z);
  return z;
}

float MPU6500::getTemperature() {
  int16_t raw = readWord(MPU6500_RA_TEMP_OUT_H);
  return (raw / 340.00) + 36.53;
}

void MPU6500::calibrate(uint16_t durationMs) {
  calibrateGyro(durationMs);
  calibrateAccel(durationMs);
  _calibrated = true;
}

void MPU6500::calibrateGyro(uint16_t durationMs) {
  int32_t gxSum = 0, gySum = 0, gzSum = 0;
  uint32_t count = 0;
  uint32_t start = millis();

  while (millis() - start < durationMs) {
    int16_t ax, ay, az, gx, gy, gz;
    getRawMotion6(&ax, &ay, &az, &gx, &gy, &gz);
    gxSum += gx;
    gySum += gy;
    gzSum += gz;
    count++;
    delay(4);
  }

  if (count > 0) {
    _gxOff = static_cast<int16_t>(gxSum / count);
    _gyOff = static_cast<int16_t>(gySum / count);
    _gzOff = static_cast<int16_t>(gzSum / count);
  }
}

void MPU6500::calibrateAccel(uint16_t durationMs) {
  int32_t axSum = 0, aySum = 0, azSum = 0;
  uint32_t count = 0;
  uint32_t start = millis();

  while (millis() - start < durationMs) {
    int16_t ax, ay, az, gx, gy, gz;
    getRawMotion6(&ax, &ay, &az, &gx, &gy, &gz);
    axSum += ax;
    aySum += ay;
    azSum += az;
    count++;
    delay(4);
  }

  if (count > 0) {
    _axOff = static_cast<int16_t>(axSum / count);
    _ayOff = static_cast<int16_t>(aySum / count);
    _azOff = static_cast<int16_t>(azSum / count);
  }
}

void MPU6500::setGyroOffsets(int16_t x, int16_t y, int16_t z) {
  _gxOff = x;
  _gyOff = y;
  _gzOff = z;
}

void MPU6500::setAccelOffsets(int16_t x, int16_t y, int16_t z) {
  _axOff = x;
  _ayOff = y;
  _azOff = z;
}

void MPU6500::setOffsets(int16_t gx, int16_t gy, int16_t gz,
                         int16_t ax, int16_t ay, int16_t az) {
  _gxOff = gx; _gyOff = gy; _gzOff = gz;
  _axOff = ax; _ayOff = ay; _azOff = az;
}

bool MPU6500::isCalibrated() {
  return _calibrated;
}

void MPU6500::writeByte(uint8_t reg, uint8_t data) {
  Wire.beginTransmission(_addr);
  Wire.write(reg);
  Wire.write(data);
  Wire.endTransmission();
}

uint8_t MPU6500::readByte(uint8_t reg) {
  Wire.beginTransmission(_addr);
  Wire.write(reg);
  Wire.endTransmission(false);
  Wire.requestFrom(_addr, (uint8_t)1);
  return Wire.read();
}

int16_t MPU6500::readWord(uint8_t reg) {
  Wire.beginTransmission(_addr);
  Wire.write(reg);
  Wire.endTransmission(false);
  Wire.requestFrom(_addr, (uint8_t)2);
  return (Wire.read() << 8) | Wire.read();
}

void MPU6500::readBytes(uint8_t reg, uint8_t length, uint8_t* data) {
  Wire.beginTransmission(_addr);
  Wire.write(reg);
  Wire.endTransmission(false);
  Wire.requestFrom(_addr, length);
  for (uint8_t i = 0; i < length; i++) data[i] = Wire.read();
}