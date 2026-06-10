#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <SoftwareSerial.h>
#include <DFRobotDFPlayerMini.h>

// ======= HARDWARE PINS =======
LiquidCrystal_I2C lcd(0x27, 16, 2);
const int vibPin = 9;

// HC-05 Bluetooth
SoftwareSerial BT(8, 7);

// DFPlayer
SoftwareSerial mp3serial(2, 3);
DFRobotDFPlayerMini myDFPlayer;
bool dfPresent = false;

// MPU6050
const int MPU = 0x68;
int16_t ax, ay, az;
long offsetX = 0, offsetY = 0, offsetZ = 0;

// Flex sensors
const int FLEX_PINS[3] = {A0, A1, A2};
int flexMin[3], flexMax[3];

// ======= UTILITY =======
void vibrate(int ms=120){
  digitalWrite(vibPin,HIGH);
  delay(ms);
  digitalWrite(vibPin,LOW);
}

void sendGesture(const String &gesture, int dfTrack=0, bool doVibrate=true){
  Serial.print("Gesture: "); Serial.print(gesture);
  Serial.print(" | AX:"); Serial.print(ax-offsetX);
  Serial.print(" AY:"); Serial.print(ay-offsetY);
  Serial.print(" AZ:"); Serial.println(az-offsetZ);

  BT.listen(); 
  BT.println(gesture);

  lcd.clear(); 
  lcd.setCursor(0,0); lcd.print("Smart Glove:");
  lcd.setCursor(0,1); lcd.print(gesture);

  if(doVibrate){ vibrate(90); }

  if(dfPresent && dfTrack>0){
    mp3serial.listen();
    myDFPlayer.play(dfTrack);
  }
}

// ======= MPU FUNCTIONS =======
void readMPU(){
  Wire.beginTransmission(MPU);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU,6,true);
  ax = Wire.read()<<8 | Wire.read();
  ay = Wire.read()<<8 | Wire.read();
  az = Wire.read()<<8 | Wire.read();
}

void calibrateMPU(int samples=500,int delayMs=5){
  long sumX=0,sumY=0,sumZ=0;
  lcd.clear(); lcd.setCursor(0,0); lcd.print("Calibrating MPU");
  lcd.setCursor(0,1); lcd.print("Keep still...");
  delay(500);
  for(int i=0;i<samples;i++){
    readMPU();
    sumX += ax; sumY += ay; sumZ += az;
    delay(delayMs);
  }
  offsetX = sumX/samples;
  offsetY = sumY/samples;
  offsetZ = sumZ/samples;
  lcd.clear(); lcd.print("MPU Cal Done");
  delay(600); lcd.clear();
}

// ======= FLEX CALIBRATION =======
void calibrateFlex(){
  lcd.clear(); lcd.setCursor(0,0); lcd.print("Flex Calib Step1");
  lcd.setCursor(0,1); lcd.print("Keep hand straight");
  delay(2000);
  for(int i=0;i<3;i++){
    flexMin[i] = analogRead(FLEX_PINS[i]);
  }

  lcd.clear(); lcd.setCursor(0,0); lcd.print("Flex Calib Step2");
  lcd.setCursor(0,1); lcd.print("Bend fingers fully");
  delay(3000);
  for(int i=0;i<3;i++){
    flexMax[i] = analogRead(FLEX_PINS[i]);
  }

  lcd.clear(); lcd.setCursor(0,0); lcd.print("Flex Cal Done");
  delay(1000);
}

// ======= SETUP =======
void setup(){
  pinMode(vibPin,OUTPUT); 
  digitalWrite(vibPin,LOW);

  Serial.begin(115200);
  BT.begin(9600);
  mp3serial.begin(9600);
  Wire.begin();

  lcd.init(); 
  lcd.backlight(); 
  lcd.clear();

  Wire.beginTransmission(MPU); 
  Wire.write(0x6B); 
  Wire.write(0); 
  Wire.endTransmission(true); 
  delay(200);

  mp3serial.listen();
  if(myDFPlayer.begin(mp3serial)){ 
    dfPresent=true; 
    myDFPlayer.volume(24); 
  }
  else{ 
    dfPresent=false; 
  }

  calibrateMPU();
  calibrateFlex();

  lcd.setCursor(0,0); 
  lcd.print("Cal Done"); 
  delay(700); 
  lcd.clear();
}

// ======= MAIN LOOP =======
void loop(){

  readMPU();
  long rx = (long)ax - offsetX;
  long ry = (long)ay - offsetY;
  long rz = (long)az - offsetZ;

  String currentGesture = "None";
  bool doVibrate = false;
  int dfTrack = 0;

  // ==== MPU Gesture detection ====
  if(abs(rx)>15000 && abs(ry)>15000){ 
    currentGesture="Emeregency alert"; doVibrate=true; dfTrack=1;
  }
  else if(rx>14000){ 
    currentGesture="high five"; doVibrate=true; dfTrack=2;
  }
  else if(rx<-14000){ 
    currentGesture="Move Down"; doVibrate=true; dfTrack=3;
  }
  else if(ry>14000){ 
    currentGesture="Move Right"; doVibrate=true; dfTrack=4;
  }
  else if(ry<-14000){ 
    currentGesture="Move Left"; doVibrate=true; dfTrack=5;
  }
  else if(rz>16000){ 
    currentGesture="Get a side"; doVibrate=true; dfTrack=6;
  }
  else if(rz<500){ 
    currentGesture="Straight"; doVibrate=false; dfTrack=0;
  }

  if(currentGesture != "None"){
    sendGesture(currentGesture, dfTrack, doVibrate);
  }

  // ==== Flex Sensor Reading ====
  int v[3];
  for(int i=0;i<3;i++){
    v[i] = analogRead(FLEX_PINS[i]);
  }

  int norm[3];
  for(int i=0;i<3;i++){
    norm[i] = map(v[i], flexMin[i], flexMax[i], 0, 100);
    norm[i] = constrain(norm[i],0,100);
  }

  Serial.print("Flex1: "); Serial.print(norm[0]); Serial.print(" | ");
  Serial.print("Flex2: "); Serial.print(norm[1]); Serial.print(" | ");
  Serial.print("Flex3: "); Serial.println(norm[2]);

  // ==== Flex Gesture Logic ====
  if (norm[0]>70 && norm[1]>70 && norm[2]>70 ){
    sendGesture("Flex Order 1_2_3", 7, true);
  }
  else if (norm[0]>70 && norm[1]>70){
    sendGesture("Flex Order 1_2", 10, true);
  }
  else if (norm[0]>70 && norm[2]>70){
    sendGesture("How are you", 9, true);
  }
  else if (norm[1]>70 && norm[2]>70){
    sendGesture("Flex Order 2_3", 10, true);
  }
  else if (norm[0]>70){
    sendGesture("I am happy", 11, true);
  }
  else if (norm[1]>70){
    sendGesture("I am sad", 12, true);
  }
  else if (norm[2]>70){
    sendGesture("I am sad", 13, true);
  }

  delay(300);
}
