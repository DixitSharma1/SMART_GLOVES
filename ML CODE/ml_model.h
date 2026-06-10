#ifndef ML_MODEL_H
#define ML_MODEL_H

#include "sensors.h"
#include <Arduino.h>

void initMLModel();
String predictGesture(SensorData &data);

#pragma endregion
