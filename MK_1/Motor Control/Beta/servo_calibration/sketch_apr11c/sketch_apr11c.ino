#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>
Adafruit_PWMServoDriver pwmDriver = Adafruit_PWMServoDriver();
void setup() {
  pwmDriver.begin();
  pwmDriver.setPWMFreq(50);
  delay(10);
}

void loop() {
  moveServo(1,90);
  moveServo(2,90);
}

void moveServo(uint8_t ch, float angle){
  angle = clamp(angle, 0.0, 180.0);
  int pulse = map(angle, 0, 180, 100, 520);
  pwmDriver.setPWM(ch, 0, pulse);
}


float clamp(float val, float minVal, float maxVal) {
  if (val < minVal) return minVal;
  if (val > maxVal) return maxVal;
  return val;
}

