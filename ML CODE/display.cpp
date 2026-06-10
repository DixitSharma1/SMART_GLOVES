#include "display.h"
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27,16,2);

void initDisplay() {
  lcd.init();
  lcd.backlight();
  lcd.clear();
}

void displayGesture(String gesture) {
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Gesture:");
  lcd.setCursor(0,1);
  lcd.print(gesture);
}
