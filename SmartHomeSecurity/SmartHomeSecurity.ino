#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD 16x2, dia chi I2C 0x27
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Chan ket noi
const int pirPin = 2;
const int trigPin = 3;
const int echoPin = 4;
const int alertPin = 8;  // Buzzer va LED dung chung

const int gasPin1 = A0;
const int gasPin2 = A1;
const int gasPin3 = A2;

const int gasThreshold = 400;

long getDistance();

void setup() {
  pinMode(pirPin, INPUT);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(alertPin, OUTPUT);

  pinMode(gasPin1, INPUT);
  pinMode(gasPin2, INPUT);
  pinMode(gasPin3, INPUT);

  Serial.begin(9600);
  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Smart Home Sec.");
  lcd.setCursor(0, 1);
  lcd.print("System Ready");
  delay(2000);
  lcd.clear();
}

void loop() {
  // Doc tat ca cam bien truoc khi xu ly canh bao
  int gasVal1 = analogRead(gasPin1);
  int gasVal2 = analogRead(gasPin2);
  int gasVal3 = analogRead(gasPin3);

  bool gasDanger = (gasVal1 > gasThreshold || gasVal2 > gasThreshold || gasVal3 > gasThreshold);

  int pirState = digitalRead(pirPin);
  long distanceCm = getDistance();
  bool distanceValid = (distanceCm >= 0);
  float distanceM = distanceValid ? distanceCm / 100.0 : -1.0;

  // 1. Serial cua 3 cam bien gas
  Serial.print(F("--- [GIAM SAT] --- | "));
  Serial.print(F("Gas1: "));
  Serial.print(gasVal1);
  Serial.print(F(" | Gas2: "));
  Serial.print(gasVal2);
  Serial.print(F(" | Gas3: "));
  Serial.print(gasVal3);

  if (gasDanger) {
    Serial.println(F(" ==> [CANH BAO GAS VUOT NGUONG!]"));
  } else {
    Serial.println(F(" ==> [Trang thai Gas: AN TOAN]"));
  }

  // 2. Serial cua cam bien chuyen dong PIR
  Serial.print(F("[PIR] Tin hieu: "));
  if (pirState == HIGH) {
    Serial.println(F(" PHAT HIEN CHUYEN DONG"));
  } else {
    Serial.println(F(" KHONG PHAT HIEN CHUYEN DONG"));
  }

  // 3. Serial cua cam bien khoang cach HC-SR04
  Serial.print(F("[HC-SR04] "));
  if (distanceValid) {
    Serial.print(F("Khoang cach: "));
    Serial.print(distanceCm);
    Serial.print(F(" cm | "));
    Serial.print(distanceM, 2);
    Serial.println(F(" m"));
  } else {
    Serial.println(F("KHONG NHAN DUOC ECHO | Chua xac dinh khoang cach"));
  }

  // 4. Suy ra trang thai chung; gas duoc uu tien
  Serial.print(F("[NHA THONG MINH] "));
  if (gasDanger) {
    Serial.print(F("CANH BAO GAS | Uu tien bao dong gas"));
    if (pirState == HIGH) {
      Serial.print(F(" | Dong thoi phat hien chuyen dong"));
    }
    Serial.println();
  } else if (pirState == HIGH) {
    Serial.println(F("PHAT HIEN CHUYEN DONG | Kich hoat thong bao"));
  } else if (!distanceValid) {
    Serial.println(F("CHUA CO BAO DONG | Khoang cach chua xac dinh"));
  } else {
    Serial.println(F("DANG GIAM SAT | Chua phat hien dieu kien canh bao"));
  }
  Serial.println();

  // 5. Dieu khien LCD, buzzer va LED theo logic hien co
  if (gasDanger) {
    tone(alertPin, 1000);

    lcd.setCursor(0, 0);
    lcd.print("CANH BAO GAS!   ");
    lcd.setCursor(0, 1);
    lcd.print("RO RI NGUY HIEM ");

    delay(500);
  } else {
    noTone(alertPin);

    if (pirState == HIGH) {
      tone(alertPin, 2000);
      delay(100);
      noTone(alertPin);

      lcd.setCursor(0, 0);
      lcd.print("NHA CO NGUOI VAO");
      lcd.setCursor(0, 1);
      lcd.print("KC:");
      if (distanceValid) {
        lcd.print(distanceM, 2);
        lcd.print("m");
      } else {
        lcd.print("N/A");
      }
      lcd.print("        ");

      delay(1500);
    } else {
      noTone(alertPin);

      lcd.setCursor(0, 0);
      lcd.print("Status: Normal  ");
      lcd.setCursor(0, 1);
      lcd.print("Dist: ");
      if (distanceValid) {
        lcd.print(distanceM, 2);
        lcd.print("m");
      } else {
        lcd.print("N/A");
      }
      lcd.print("     ");

      delay(500);
    }
  }
}

// Tra ve khoang cach (cm); -1 neu khong nhan duoc xung Echo
long getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  unsigned long duration = pulseIn(echoPin, HIGH, 30000UL);
  if (duration == 0) {
    return -1;
  }

  return duration * 0.034 / 2;
}
