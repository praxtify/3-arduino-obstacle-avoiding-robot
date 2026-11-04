#include <Servo.h>                          // SG90 için standart servo kütüphanesi

// L298N motor sürücü
const int ENA = 5;                          // sol motor hızı (PWM)
const int IN1 = 7;                          // sol motor yönü
const int IN2 = 8;
const int ENB = 6;                          // sağ motor hızı (PWM)
const int IN3 = 12;                         // sağ motor yönü
const int IN4 = 13;

// HC-SR04 + SG90 (radarla aynı pinler)
const int TRIG = 9;
const int ECHO = 10;
const int SERVO_PIN = 11;

const int HIZ = 170;                        // ileri hız (0-255)
const int DONUS_HIZ = 180;                  // yerinde dönüş hızı
const int ESIK = 25;                        // bu mesafeden yakın engel varsa dur (cm)
const int GERI_MS = 300;                    // durunca biraz geri
const int DONUS_MS = 450;                   // ~90° dönüş süresi

Servo servo;

int mesafeOlc() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);                 // 10 µs darbe: 8 ultrasonik dalga gönder
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long sure = pulseIn(ECHO, HIGH, 30000);   // yankı süresi (µs), 30 ms'de vazgeç
  if (sure == 0) return 400;                // yankı yok: önü açık say
  return sure * 0.0343 / 2;                 // ses 0,0343 cm/µs; yol iki kat → cm
}

void motorlar(int sol, int sag) {           // -255 … 255: eksi = geri
  digitalWrite(IN1, sol > 0);  digitalWrite(IN2, sol < 0);
  digitalWrite(IN3, sag > 0);  digitalWrite(IN4, sag < 0);
  analogWrite(ENA, abs(sol));
  analogWrite(ENB, abs(sag));
}

int bak(int aci) {                          // sensörü çevir, otur, ölç
  servo.write(aci);
  delay(350);
  return mesafeOlc();
}

void setup() {
  pinMode(ENA, OUTPUT); pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT); pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  servo.attach(SERVO_PIN);
  servo.write(90);                          // sensör tam karşıya
  Serial.begin(115200);
  delay(1000);
}

void loop() {
  int on = mesafeOlc();
  Serial.print("on,"); Serial.println(on);

  if (on > ESIK) {                          // yol açık: ileri
    motorlar(HIZ, HIZ);
    delay(60);
    return;
  }

  motorlar(0, 0);                           // engel: dur
  delay(150);
  motorlar(-HIZ, -HIZ);                     // biraz geri
  delay(GERI_MS);
  motorlar(0, 0);

  int sag = bak(30);                        // sağa bak
  int sol = bak(150);                       // sola bak
  servo.write(90);
  Serial.print("sag,"); Serial.print(sag);
  Serial.print(",sol,"); Serial.println(sol);

  if (sol > sag) motorlar(-DONUS_HIZ, DONUS_HIZ);   // sola dön
  else           motorlar(DONUS_HIZ, -DONUS_HIZ);   // sağa dön
  delay(DONUS_MS);
  motorlar(0, 0);
  delay(100);
}
