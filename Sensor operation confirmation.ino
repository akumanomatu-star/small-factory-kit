
// HY-SRF05 超音波距離センサー

const int TRIG_PIN = 12;
const int ECHO_PIN = 13;

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  Serial.begin(9600);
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
  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000UL);

  // 距離を計算
  if (duration == 0) {
    Serial.println("測定できません");
  } else {
    float distance = duration * 0.0343 / 2;

    Serial.print("距離：");
    Serial.print(distance);
    Serial.println(" cm");
  }

  delay(200);
}
