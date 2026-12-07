# arduino-learning

The sketches I wrote while learning Arduino and ESP32, from first blink to sensor projects. Kept as a record of the learning path.

## Sketches

| Sketch | What it does | What it taught me |
|---|---|---|
| `basicAnalogDelayLED` | Blinking an LED with timing delays | `setup()`/`loop()`, digital output |
| `ButtonPressForLED` | Button on pin 2 drives an LED on pin 8 | Digital input, reading pin state |
| `joyStickDemo` | Reads joystick X/Y on analog pins and prints to Serial | Analog input, Serial debugging |
| `joyStickGame` | 5-lane LED dodge game controlled by a joystick | Arrays, game state, timing with `millis()` |
| `servo_One` | Rotary encoder (interrupt pins) positions a servo | Interrupts, the Servo library |
| `LightAndMotionSensorLED` | Light sensor + ultrasonic sensor trigger an LED past a threshold | Analog thresholds, HC-SR04 distance reads |
| `UltrasonicDistanceBuzzer` | Buzzer pitch rises as an object gets closer than 20 cm | Mapping sensor values to tone frequency |
| `RadarScanner` | Servo sweeps an ultrasonic sensor like a radar | Coordinating servo motion with sensor sampling |
| `pomodoroTimer_MadeInTinkerCad` | Pomodoro timer on a 7-segment display (designed in Tinkercad) | I2C displays, Adafruit LED Backpack library |

## Notes

- Third-party libraries (Servo, Adafruit GFX / LED Backpack) are not included in this repo; install them through the Arduino Library Manager.
