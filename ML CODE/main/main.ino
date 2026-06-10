#include "sensors.h"
#include "ml_model.h"
#include "tts.h"
#include "display.h"
#include "feedback.h"

void setup() {
  Serial.begin(115200);

  // Initialize modules
  initSensors();
  initMLModel();
  initTTS();
  initDisplay();
  initFeedback();

  Serial.println("Smart Glove Ready!");
}

void loop() {
  // 1. Read sensor data
  SensorData data = readSensors();

  // 2. Normalize / process data
  normalizeData(data);

  // 3. Predict gesture via TinyML model
  String gesture = predictGesture(data);

  // 4. Output: TTS, LCD, Vibration
  speakGesture(gesture);
  displayGesture(gesture);
  vibrateFeedback(gesture);

  delay(200); // small delay for stability
}
