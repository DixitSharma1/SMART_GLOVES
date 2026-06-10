#include "feedback.h"

const int VIB_PIN = 5;

void initFeedback() {
  pinMode(VIB_PIN, OUTPUT);
  pinMode()
  digitalWrite(VIB_PIN, LOW);
}

void vibrateFeedback(String gesture) {
  if(gesture!="None") {
    digitalWrite(VIB_PIN,HIGH);
    delay(100);
    digitalWrite(VIB_PIN,LOW);
  }
}
