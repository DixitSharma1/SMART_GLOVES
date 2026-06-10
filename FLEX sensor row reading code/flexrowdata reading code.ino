#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

// Flex sensor pin
const int F1 = A0;

void setup() {
  pinMode(F1, INPUT);
  Serial.begin(115200);
  lcd.init();
  lcd.backlight();
  lcd.clear();

  lcd.setCursor(0,0);
  lcd.print("Flex Live Data");
  delay(1000);
  lcd.clear();
}

void loop() {
  int flexValue = analogRead(F1);

  // Serial Monitor
  Serial.print("Flex Value: ");
  Serial.println(flexValue);

  // LCD Display
  lcd.setCursor(0,0);
  lcd.print("Flex Sensor:");
  lcd.setCursor(0,1);
  lcd.print(flexValue);
  lcd.print("     "); // Extra spaces to clear old digits

  delay(200); // small delay for readability
}
