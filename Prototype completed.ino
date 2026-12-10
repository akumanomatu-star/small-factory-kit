
#include <Servo.h>

Servo myServo;

// 超音波センサー①（搬送開始）
#define TRIG_PIN1 12
#define ECHO_PIN1 13

// 超音波センサー②（搬送停止・アーム動作）
#define TRIG_PIN2 7
#define ECHO_PIN2 8

// TA7291P モータードライバ
#define MOTOR_IN1 5
#define MOTOR_IN2 6

// サーボモーター
#define SERVO_PIN 9

// 距離設定
const int DETECT_DISTANCE = 20;
const int RELEASE_DISTANCE = 25;

// センサー②の検知距離
const int IR_REPLACEMENT_DISTANCE = 20;

// 距離測定
float getDistance(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  unsigned long duration =
    pulseIn(echoPin, HIGH, 30000UL);

  if (duration == 0) {
    return -1;
  }

  return duration * 0.0343 / 2.0;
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

// センサー②で荷物を検知
bool sensor2Detected() {
  float distance = getDistance(TRIG_PIN2, ECHO_PIN2);

  if (distance < 0) {
    return false;
  }

  return distance <= IR_REPLACEMENT_DISTANCE;
}

void setup() {
  Serial.begin(9600);

  pinMode(TRIG_PIN1, OUTPUT);
  pinMode(ECHO_PIN1, INPUT);

  pinMode(TRIG_PIN2, OUTPUT);
  pinMode(ECHO_PIN2, INPUT);

  pinMode(MOTOR_IN1, OUTPUT);
  pinMode(MOTOR_IN2, OUTPUT);

  myServo.attach(SERVO_PIN);
  myServo.write(110);

  motorStop();

  Serial.println("System Start");
}

void loop() {

  // センサー①で荷物を検知
  float distance1 = getDistance(TRIG_PIN1, ECHO_PIN1);

  if (distance1 < 0) {
    motorStop();
    delay(100);
    return;
  }

  Serial.print("Sensor 1: ");
  Serial.print(distance1);
  Serial.println(" cm");

  if (distance1 <= DETECT_DISTANCE) {

    // コンベア始動
    motorForward();
    Serial.println("Conveyor ON");

    // センサー②が荷物を検知するまで搬送
    while (!sensor2Detected()) {
      delay(50);
    }

    // 荷物到着・コンベア停止
    motorStop();
    Serial.println("Conveyor STOP");

    // 荷物がある間アームを繰り返し動かす
    while (sensor2Detected()) {

      myServo.write(180);
      delay(3000);

      myServo.write(110);
      delay(3000);
    }

    // 動作終了
    myServo.write(110);
    motorStop();

    Serial.println("Arm Finished");

    // 次の荷物を待つ
    while (getDistance(TRIG_PIN1, ECHO_PIN1) < RELEASE_DISTANCE) {
      delay(100);
    }
  }

  delay(100);
}
