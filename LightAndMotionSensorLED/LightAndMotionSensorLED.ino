const int sensorPin = A0;
const int lightPin = 13;
const int trigPin = 10;
const int echoPin = 9;

//const
const int lightThresholdValue = 800;
const float distThresholdValue = 30.0f;

void setup() {
  pinMode(lightPin, OUTPUT);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  Serial.begin(9600);
}

void loop() {
  //read light value
  int rawValue = analogRead(sensorPin);
  
  //read distance
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH);
  Serial.println(duration);
  float distanceCm = (duration * 0.0343) / 2;
  
  Serial.print("Light Level: ");
  Serial.println(rawValue);

  Serial.print("Distance: ");
  Serial.println(distanceCm);
  if (rawValue >= lightThresholdValue && distanceCm <= distThresholdValue) {
    digitalWrite(lightPin, HIGH);
    
  }else {
    digitalWrite(lightPin, LOW);
  }
  delay(200);
}