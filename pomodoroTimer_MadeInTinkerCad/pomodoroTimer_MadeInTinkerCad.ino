#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_LEDBackpack.h>

Adafruit_7segment display = Adafruit_7segment();

unsigned long const STUDY_TIME = 5000;//1500000; //mins*60000
unsigned long const REST_TIME = 3000;//300000;
unsigned long const SWITCH_TO_SETTING = 300;

int const settingButtonPin = 13;
int const settingBackButtonPin = 9;
int const settingNextButtonPin = 6;

unsigned long startTime;
unsigned long buttonPressTime;

bool lastBackState = HIGH;
bool lastNextState = HIGH;
bool lastSettingState = HIGH;
bool handledLongPress = false;
bool wasLongPress = false;

int settingNum;
bool continouslyGoing;
bool isStudying;

void setup() {
  // put your setup code here, to run once:
  startTime = millis();
  continouslyGoing = true;
  isStudying = true;

  pinMode(settingButtonPin, INPUT_PULLUP);
  pinMode(settingBackButtonPin, INPUT_PULLUP);
  pinMode(settingNextButtonPin, INPUT_PULLUP);
  buttonPressTime = millis();
  settingNum = -1;

  Serial.begin(9600);
  display.begin(0x70);
}

void loop() {
  // put your main code here, to run repeatedly:

  bool settingPressed = (digitalRead(settingButtonPin) == 0);

  if (settingPressed) {
    unsigned long buttonPressLen = millis() - buttonPressTime;
    if (buttonPressLen >= SWITCH_TO_SETTING && !handledLongPress) {
      settingNum = (settingNum == -1) ? 1 : -1;
      handledLongPress = true;
      wasLongPress = true;
    }
  }

  if (settingNum != -1) {
    settingsChangePage();
    updateSetting(settingPressed);
  }
  else {
    unsigned long timeElapsed = millis() - startTime;
    unsigned long limit = isStudying ? STUDY_TIME : REST_TIME;
    if (timeElapsed >= limit) {
      display.print(0, DEC);
      delay(1000);
      if (continouslyGoing) isStudying = !isStudying;
      startTime = millis();
    }
    else {
      int timeLeftMins = (limit - timeElapsed) / 60000;
      int timeLeftSecs = ((limit - timeElapsed) % 60000) / 1000;
      display.print((timeLeftMins * 100) + timeLeftSecs, DEC);
    }
  }

  // Reset press-tracking AFTER updateSetting() has had a chance to use wasLongPress
  if (!settingPressed) {
    buttonPressTime = millis();
    handledLongPress = false;
    wasLongPress = false;
  }

  display.writeDisplay();
}

void settingsChangePage() {
  bool backState = digitalRead(settingBackButtonPin);
  if (settingNum > 1 && backState == LOW && lastBackState == HIGH) settingNum--;

  bool nextState = digitalRead(settingNextButtonPin);
  if (settingNum < 2 && nextState == LOW && lastNextState == HIGH) settingNum++;

  lastBackState = backState;
  lastNextState = nextState;
}

void updateSetting(bool settingState) {
  // Only toggle the value on a short press (release), never on the long press
  // that was used to enter/exit settings mode.
  if (settingState == LOW && lastSettingState == HIGH && !wasLongPress) {
    switch (settingNum) {
      case 1:
        isStudying = !isStudying;
        break;
      case 2:
        continouslyGoing = !continouslyGoing;
        break;
    }
  }

  switch (settingNum) {
    case 1:
      display.print(100 + (!isStudying ? 1 : 0), DEC);
      break;
    case 2:
      display.print(100 + (!continouslyGoing ? 1 : 0), DEC);
      break;
  }

  lastSettingState = settingState;
}