
// HY-SRF05 超音波距離センサー
const int TRIG_PIN = 12;
const int ECHO_PIN = 13;

// TA7291P モータードライバ
const int MOTOR_IN1 = 5;
const int MOTOR_IN2 = 6;

// 距離設定
const int DETECT_DISTANCE = 20;
const int RELEASE_DISTANCE = 25;

// モーターの動作状態
bool motorRunning = false;

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(MOTOR_IN1, OUTPUT);
  pinMode(MOTOR_IN2, OUTPUT);

  Serial.begin(9600);

  // 最初は停止
  motorStop();
}

void loop() {

  // 超音波を発射する準備
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  // 超音波を発射
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // 反射波が戻るまでの時間を測定
  unsigned long duration =
    pulseIn(ECHO_PIN, HIGH, 30000UL);

  // 距離を計算
  if (duration == 0) {
    Serial.println("測定できません");
    motorStop();
  }
  else {
    float distance = duration * 0.0343 / 2;

    Serial.print("距離：");
    Serial.print(distance);
    Serial.println(" cm");

    // 20cm以内ならモーター始動
    if (distance <= DETECT_DISTANCE) {
      motorForward();
    }

    // 25cm以上ならモーター停止
    else if (distance >= RELEASE_DISTANCE) {
      motorStop();
    }
  }

  delay(200);
}

// DCモーター正転
void motorForward() {
  digitalWrite(MOTOR_IN1, HIGH);
  digitalWrite(MOTOR_IN2, LOW);
  motorRunning = true;
}

// DCモーター停止
void motorStop() {
  digitalWrite(MOTOR_IN1, LOW);
  digitalWrite(MOTOR_IN2, LOW);
  motorRunning = false;
}
