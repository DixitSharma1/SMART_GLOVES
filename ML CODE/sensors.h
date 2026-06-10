/*************************************************
 * Project: Smart Glove – ESP32
 * File: main.ino
 * Purpose:
 *  - Read Flex Sensors
 *  - Read MPU6050
 *  - Basic gesture logic (dummy)
 *  - Trigger vibration feedback
 *  - Print everything on Serial
 *************************************************/

#include <Arduino.h>
#include <Wire.h>
#include <MPU6050.h>

/* ---------- PIN DEFINITIONS ---------- */
// Flex Sensors (ADC pins)
#define FLEX1_PIN 32
#define FLEX2_PIN 33
#define FLEX3_PIN 34

// Vibration Motor
#define VIBRATION_PIN 5

/* ---------- OBJECTS ---------- */
MPU6050 mpu;

/* ---------- VARIABLES ---------- */
// Flex values
int flex1 = 0;
int flex2 = 0;
int flex3 = 0;

// MPU values
int16_t ax, ay, az;
int16_t gx, gy, gz;

// Gesture label (future ML output)
String gestureLabel = "None";

/* ---------- SETUP ---------- */
void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("==== SMART GLOVE START ====");

  // Vibration pin
  pinMode(VIBRATION_PIN, OUTPUT);
  digitalWrite(VIBRATION_PIN, LOW);

  // I2C start
  Wire.begin(21, 22); // SDA, SCL

  // MPU6050 init
  Serial.println("Initializing MPU6050...");
  mpu.initialize();

  if (mpu.testConnection()) {
    Serial.println("MPU6050 Connected ✅");
  } else {
    Serial.println("MPU6050 NOT Connected ❌");
  }

  Serial.println("System Ready\n");
}

/* ---------- LOOP ---------- */
void loop() {

  /* ---- READ FLEX SENSORS ---- */
  flex1 = analogRead(FLEX1_PIN);
  flex2 = analogRead(FLEX2_PIN);
  flex3 = analogRead(FLEX3_PIN);

  /* ---- READ MPU6050 ---- */
  mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);

  /* ---- DUMMY GESTURE LOGIC (TEMP) ---- */
  if (flex1 > 2500 && flex2 > 2500 && flex3 > 2500) {
    gestureLabel = "HELLO";
    vibrateOnce();
  } 
  else if (flex1 > 2500 && flex2 < 1500) {
    gestureLabel = "WATER PLEASE";
    vibrateOnce();
  }
  else {
    gestureLabel = "NONE";
  }

  /* ---- SERIAL OUTPUT ---- */
  Serial.println("----- SENSOR DATA -----");
  Serial.print("Flex1: "); Serial.print(flex1);
  Serial.print(" | Flex2: "); Serial.print(flex2);
  Serial.print(" | Flex3: "); Serial.println(flex3);

  Serial.print("AX: "); Serial.print(ax);
  Serial.print(" AY: "); Serial.print(ay);
  Serial.print(" AZ: "); Serial.println(az);

  Serial.print("Gesture: ");
  Serial.println(gestureLabel);
  Serial.println("-----------------------\n");

  delay(500);
}

/* ---------- FUNCTIONS ---------- */
void vibrateOnce() {
  digitalWrite(VIBRATION_PIN, HIGH);
  delay(150);
  digitalWrite(VIBRATION_PIN, LOW);
}
i