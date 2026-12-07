const int trigPin = 9;
const int echoPin = 10;
const int lightPin = 12;
const int buzzPin = 13;
const float thresholdDistance = 20.0f;
const float maxHZ = 1500.0f;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(lightPin, OUTPUT);
  pinMode(buzzPin, OUTPUT);
  tone(buzzPin, 1000);
  Serial.begin(9600);
}

void loop() {
  // Send a 10-microsecond pulse to trigger the sensor
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Measure how long the echo pin stays HIGH (round-trip time in microseconds)
  long duration = pulseIn(echoPin, HIGH);

  // Speed of sound ~343 m/s = 0.0343 cm/microsecond
  // Divide by 2 because duration is there-and-back
  float distanceCm = (duration * 0.0343) / 2;

  

  if (distanceCm < thresholdDistance) { //turn on buzzer and light if within certain distance
    digitalWrite(lightPin, HIGH);
    int hz = (int)map(distanceCm, 2, thresholdDistance, 1500, 300);
    Serial.print("hertz: ");
    Serial.println(hz);
    tone(buzzPin, hz);
    Serial.println("ON");
  }
  else{
    digitalWrite(lightPin, LOW);
    noTone(buzzPin);
    Serial.println("OFF");
  }
  delay(10); // small pause so readings aren't overwhelming
}