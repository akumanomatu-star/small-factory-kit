
#include <Servo.h>

// 距離センサーのピン
const int TRIG_PIN = 12;
const int ECHO_PIN = 13;

// サーボモーターのピン
const int MS18_PIN = 9;
const int MG996R_PIN = 10;

// 距離の判定条件
const float NEAR_DISTANCE = 20.0;
const float FAR_DISTANCE = 25.0;

// MS18の角度
const int MS18_REST = 45;
const int MS18_ACTIVE = 120;

// MG996Rの角度
const int MG996R_REST = 90;
const int MG996R_ACTIVE = 120;

// サーボ制御用
Servo ms18;
Servo mg996r;

bool objectDetected = false;

// 距離測定関数
float measureDistance() {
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

// 2つのサーボを同時に制御する関数
void controlServos(bool active) {
  if (active) {
    ms18.write(MS18_ACTIVE);
    mg996r.write(MG996R_ACTIVE);
  } else {
    ms18.write(MS18_REST);
    mg996r.write(MG996R_REST);
  }
}

void setup() {
  // 距離センサー
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  // シリアル通信
  Serial.begin(9600);

  // サーボを接続
  ms18.attach(MS18_PIN);
  mg996r.attach(MG996R_PIN);

  // 初期位置に移動
  controlServos(false);

  delay(500);

  Serial.println("System Start");
}

void loop() {
  // 距離を測定
  float distance = measureDistance();

  if (distance < 0) {
    Serial.println("Measurement failed");
    delay(100);
    return;
  }

  // 20cm以内に入った場合
  if (!objectDetected && distance <= NEAR_DISTANCE) {
    objectDetected = true;
    controlServos(true);

    Serial.println("Object detected!");
  }

  // 25cm以上離れた場合
  else if (objectDetected && distance >= FAR_DISTANCE) {
    objectDetected = false;
    controlServos(false);

    Serial.println("Object left!");
  }

  // 測定結果を表示
  Serial.print("Distance: ");
  Serial.print(distance, 1);
  Serial.print(" cm");

  Serial.print(" / MS18: ");
  Serial.print(objectDetected ? MS18_ACTIVE : MS18_REST);

  Serial.print(" / MG996R: ");
  Serial.println(objectDetected ? MG996R_ACTIVE : MG996R_REST);

  delay(100);
}
