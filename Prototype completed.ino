#include <Servo.h>

Servo myServo;

// 超音波センサー
#define TRIG_PIN 12
#define ECHO_PIN 13

// 赤外線センサー
#define IR_PIN A0

// TA7291P モータードライバ
#define MOTOR_IN1 5
#define MOTOR_IN2 6

// サーボモーター
#define SERVO_PIN 9

// 距離設定
const int DETECT_DISTANCE = 20;
const int RELEASE_DISTANCE = 25;

// 赤外線センサー：検知時LOW
const int IR_DETECTED = LOW;

bool processed = false;

// 距離測定
float getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration =
    pulseIn(ECHO_PIN, HIGH, 30000UL);

  if (duration == 0) {
    return -1;
  }

  return duration * 0.0343 / 2.0;
}

// 赤外線センサーの安定検知
bool infraredDetected() {
  if (digitalRead(IR_PIN) != IR_DETECTED) {
    return false;
  }

  delay(100);

  return digitalRead(IR_PIN) == IR_DETECTED;
}

// DCモーター正転
void motorForward() {
  digitalWrite(MOTOR_IN1, HIGH);
  digitalWrite(MOTOR_IN2, LOW);
}

// DCモーター停止
void motorStop() {
  digitalWrite(MOTOR_IN1, LOW);
  digitalWrite(MOTOR_IN2, LOW);
}

void setup() {
  Serial.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(IR_PIN, INPUT);

  pinMode(MOTOR_IN1, OUTPUT);
  pinMode(MOTOR_IN2, OUTPUT);

  myServo.attach(SERVO_PIN);
  myServo.write(110);

  motorStop();

  Serial.println("System Start");
}

void loop() {

  // 処理済みなら次の荷物を待つ
  if (processed) {
    float distance = getDistance();

    if (distance >= RELEASE_DISTANCE &&
        !infraredDetected()) {
      processed = false;
    }

    delay(100);
    return;
  }

  // 超音波センサーで荷物を検知
  float distance = getDistance();

  if (distance < 0) {
    motorStop();
    delay(100);
    return;
  }

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  if (distance <= DETECT_DISTANCE) {

    // コンベア始動
    motorForward();
    Serial.println("Conveyor ON");

    // 赤外線センサーが安定して検知するまで動かす
    while (!infraredDetected()) {
      delay(10);
    }

    // 荷物が到着したら停止
    motorStop();
    Serial.println("Conveyor STOP");

    // 荷物がある間アームを繰り返し動かす
    while (infraredDetected()) {

      myServo.write(180);
      delay(3000);

      myServo.write(110);
      delay(3000);
    }

    Serial.println("Arm Finished");

    processed = true;
  }

  delay(100);
}
