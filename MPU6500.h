#ifndef MPU6500_h
#define MPU6500_h

#include <Arduino.h>
#include <Wire.h>

#define MPU6500_ADDR 0x68

#define MPU6500_RA_WHO_AM_I        0x75
#define MPU6500_RA_PWR_MGMT_1      0x6B
#define MPU6500_RA_PWR_MGMT_2      0x6C
#define MPU6500_RA_CONFIG          0x1A
#define MPU6500_RA_GYRO_CONFIG     0x1B
#define MPU6500_RA_ACCEL_CONFIG    0x1C
#define MPU6500_RA_ACCEL_XOUT_H    0x3B
#define MPU6500_RA_TEMP_OUT_H      0x41
#define MPU6500_RA_GYRO_XOUT_H     0x43

#define MPU6500_WHO_AM_I           0x70

class MPU6500 {
  public:
    MPU6500();

    bool initialize(uint8_t address = MPU6500_ADDR);
    bool testConnection();

    void setSleepEnabled(bool enabled);

    void setFullScaleGyroRange(uint8_t range);
    void setFullScaleAccelRange(uint8_t range);

    void getRawMotion6(int16_t* ax, int16_t* ay, int16_t* az,
                       int16_t* gx, int16_t* gy, int16_t* gz);

    void getMotion6(int16_t* ax, int16_t* ay, int16_t* az,
                    int16_t* gx, int16_t* gy, int16_t* gz);

    int16_t getAccelerationX();
    int16_t getAccelerationY();
    int16_t getAccelerationZ();

    int16_t getRotationX();
    int16_t getRotationY();
    int16_t getRotationZ();

    float getTemperature();

    void calibrate(uint16_t durationMs = 10000);
    void calibrateGyro(uint16_t durationMs = 10000);
    void calibrateAccel(uint16_t durationMs = 10000);

    void setGyroOffsets(int16_t x, int16_t y, int16_t z);
    void setAccelOffsets(int16_t x, int16_t y, int16_t z);
    void setOffsets(int16_t gx, int16_t gy, int16_t gz,
                    int16_t ax, int16_t ay, int16_t az);

    bool isCalibrated();

  private:
    uint8_t _addr;
    int16_t _gxOff, _gyOff, _gzOff;
    int16_t _axOff, _ayOff, _azOff;
    bool _calibrated;

    void writeByte(uint8_t reg, uint8_t data);
    uint8_t readByte(uint8_t reg);
    int16_t readWord(uint8_t reg);
    void readBytes(uint8_t reg, uint8_t length, uint8_t* data);
};

// MPU6050-compatible alias: allows MPU6050 mpu; when using this library
typedef MPU6500 MPU6050;

#endif