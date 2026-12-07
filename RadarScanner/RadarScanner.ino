#include <Servo.h>

const int SERVOPIN = 10;
const int TRIGPIN = 8;
const int ECHOPIN = 9;

Servo s1;
int currentAngle;
bool ccw;


void setup() {
  Serial.begin(115200);
  //Ultrasonic setup1 
  Serial.println("hello");
  pinMode(TRIGPIN, OUTPUT);
  pinMode(ECHOPIN, INPUT);

  //servo setup
  s1.attach(SERVOPIN);
  currentAngle = 0;
  ccw = true;
  s1.write(currentAngle);
}

void loop() {
  digitalWrite(TRIGPIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIGPIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIGPIN, LOW);

  long duration = pulseInLong(ECHOPIN, HIGH);
  long distance = microsecondsToCentimeters(duration);

  Serial.println("hello");
  // Serial.print(currentAngle);
  // Serial.print(",");
  // Serial.println(distance);//cm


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
  
  delay(50);
}



long microsecondsToInches(long microseconds) {
   return microseconds / 74 / 2;
}

long microsecondsToCentimeters(long microseconds) {
   return microseconds / 29 / 2;
}