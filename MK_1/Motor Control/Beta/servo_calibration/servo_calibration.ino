#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver();

#define SERVO_CH 0  // Change to your servo's channel

int pulse = 150;    // Starting point
int step = 5;       // Change per button press (or serial command)

void setup() {
  Serial.begin(115200);
  pwm.begin();
  pwm.setPWMFreq(50);  // Standard servo frequency
  delay(500);
  
  Serial.println("🛠️ Servo Calibration Mode");
  Serial.println("Send + to increase, - to decrease pulse");
  Serial.println("Send s to save and print safe range");
}

void loop() {
  if (Serial.available()) {
    char input = Serial.read();

    if (input == '+') {
      pulse += step;
    } else if (input == '-') {
      pulse -= step;
    }

    pulse = constrain(pulse, 80, 600); // safe absolute bounds
    pwm.setPWM(SERVO_CH, 0, pulse);
    
    Serial.print("Pulse: ");
    Serial.println(pulse);
  }
}
