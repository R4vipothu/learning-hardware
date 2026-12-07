#include <Servo.h>

const int CLK_PIN = 2; // Needs to be an interrupt pin
const int DT_PIN = 3;  // Data pin

int lastClkState;


Servo s1;
const int SERVOPIN = 10;
int currentAngle;
bool ccw;

void setup() {
  Serial.begin(9600);
  // put your setup code here, to run once:
  s1.attach(SERVOPIN);
  currentAngle = 0;
  ccw = true;
  
  pinMode(CLK_PIN, INPUT_PULLUP);
  pinMode(DT_PIN, INPUT_PULLUP);
  lastClkState = digitalRead(CLK_PIN);
}

void loop() {
  int currentClk = digitalRead(CLK_PIN);
  Serial.println(lastClkState);
  Serial.println(currentClk);
  // if (currentClk != lastClkState) {
  //   Serial.println("CW");
  // }
  // else{
  //   Serial.println("CCW");
  // }
  // put your main code here, to run repeatedly:
  /* //Moves the servo smoothly left and right
  s1.write(currentAngle);
  if (currentAngle >= 180) {
    ccw = false;
  }
  if (currentAngle <= 0) {
    ccw = true;
  }
  if (ccw) {
    currentAngle+=5;
  }
  else{
    currentAngle-=5;
  }
  
  delay(100);
  */
}



