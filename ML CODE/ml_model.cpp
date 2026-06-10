#include "ml_model.h"

// Placeholder for TinyML model
void initMLModel() {
  // Load model from data/gesture_model.tflite
  Serial.println("ML Model Initialized");
}

String predictGesture(SensorData &data) {
  // Dummy prediction: replace with ArduTFLite inference
  if(data.flex[0]>70 && data.flex[1]>70 && data.flex[2]>70) return "Hello";
  if(data.flex[0]>70) return "Yes";
  return "None";
}
