#include "sensors.h"
#include <Wire.h>
#include <MPU6050.h>

MPU6050 mpu;
const int FLEX_PINS[3] = {32, 33, 34};

void initSensors() {
  Wire.begin();
  mpu.initialize();
  for(int i=0;i<3;i++) pinMode(FLEX_PINS[i], INPUT);
}

SensorData readSensors() {
  SensorData data;
  for(int i=0;i<3;i++) data.flex[i] = analogRead(FLEX_PINS[i]);
  data.ax = mpu.getAccelerationX();
  data.ay = mpu.getAccelerationY();
  data.az = mpu.getAccelerationZ();
  return data;
}

void normalizeData(SensorData &data) {
  // Simple normalization (0-100)
  for(int i=0;i<3;i++){
    data.flex[i] = map(data.flex[i], 0, 4095, 0, 100); // ESP32 ADC 12-bit
    if(data.flex[i]<0) data.flex[i]=0;
    if(data.flex[i]>100) data.flex[i]=100;
  }
}
