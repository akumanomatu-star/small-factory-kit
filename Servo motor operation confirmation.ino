
#include <Servo.h>

Servo myServo;

void setup() {
  myServo.attach(9);
}

void loop() {
  // 0度
  myServo.write(0);
  delay(1000);

  // 90度
  myServo.write(90);
  delay(1000);

  // 180度
  myServo.write(180);
  delay(1000);
}
