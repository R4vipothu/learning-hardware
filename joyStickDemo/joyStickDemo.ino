int const xPin = A0;
int const yPin = A1;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
}

void loop() {
  // put your main code here, to run repeatedly:
  int X = analogRead(xPin);
  int Y = analogRead(yPin);
  Serial.print("X:");
  Serial.print(X);
  Serial.print(",");
  Serial.print(" Y:");
  Serial.println(Y);
}
