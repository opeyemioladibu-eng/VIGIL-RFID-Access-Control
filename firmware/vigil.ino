#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <SPI.h>
#include <MFRC522.h>
#include <Servo.h>

// Pin definitions
const int PIN_TRIG   = 5;
const int PIN_ECHO   = 6;
const int PIN_SERVO  = 9;
const int PIN_LED_G  = 2;
const int PIN_LED_R  = 3;
const int PIN_BUZZER = 4;
const int PIN_RST    = 8;
const int PIN_SS     = 10;

const String VALID_TAG = "B1 C5 46 0A";
const unsigned long REMIND_INTERVAL_MS = 8000;
const int APPROACH_CM = 30;

LiquidCrystal_I2C lcd(0x27, 16, 2);
MFRC522 rfid(PIN_SS, PIN_RST);
Servo gateServo;

enum State { STATE_IDLE, STATE_AWAITING_TAG };
State currentState = STATE_IDLE;
unsigned long lastPromptMs = 0;
int failCount = 0;

void logEvent(const char* event, const String& details) {
  Serial.print("{\"event\":\"");
  Serial.print(event);
  Serial.print("\",\"details\":\"");
  Serial.print(details);
  Serial.println("\"}");
}

long readDistanceCm() {
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);
  long duration = pulseIn(PIN_ECHO, HIGH, 30000);
  if (duration == 0) return 999;
  return duration * 0.034 / 2;
}

void showPrompt() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("SCAN RFID TAG...");
  lcd.setCursor(0, 1);
  lcd.print("WAITING FOR CARD");
}

void chimeGrant() {
  tone(PIN_BUZZER, 1200, 120);
  delay(150);
  tone(PIN_BUZZER, 1600, 180);
  delay(200);
}

void buzzDeny() {
  tone(PIN_BUZZER, 300, 250);
  delay(280);
}

void chirpRemind() {
  tone(PIN_BUZZER, 800, 80);
  delay(100);
}

void alertLoiter() {
  logEvent("ALERT_LOITER", "Subject lingered without scanning valid tag");
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("TIMEOUT ALERT!");
  lcd.setCursor(0, 1);
  lcd.print("SUBJECT LINGERED");

  for (int i = 0; i < 4; i++) {
    digitalWrite(PIN_LED_R, HIGH);
    tone(PIN_BUZZER, 900, 150);
    delay(200);
    digitalWrite(PIN_LED_R, LOW);
    delay(150);
  }
}

String getCardUid() {
  String uid = "";
  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) uid += "0";
    uid += String(rfid.uid.uidByte[i], HEX);
    if (i < rfid.uid.size - 1) uid += " ";
  }
  uid.toUpperCase();
  return uid;
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
  pinMode(PIN_LED_G, OUTPUT);
  pinMode(PIN_LED_R, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);

  digitalWrite(PIN_LED_G, LOW);
  digitalWrite(PIN_LED_R, LOW);

  gateServo.attach(PIN_SERVO);
  gateServo.write(0);

  SPI.begin();
  rfid.PCD_Init();

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("SYSTEM READY");
  lcd.setCursor(0, 1);
  lcd.print("SECURE CHECKPOINT");

  logEvent("SYSTEM_BOOT", "Checkpoint Initialized");
}

void loop() {
  if (currentState == STATE_IDLE) {
    long dist = readDistanceCm();
    if (dist > 0 && dist < APPROACH_CM) {
      logEvent("APPROACH", "Subject within " + String(dist) + "cm");
      chirpRemind();
      showPrompt();
      lastPromptMs = millis();
      failCount = 0;
      currentState = STATE_AWAITING_TAG;
    }
    delay(120);
    return;
  }

  // STATE_AWAITING_TAG: loops until an authorized tag is presented
  if (millis() - lastPromptMs >= REMIND_INTERVAL_MS) {
    alertLoiter();
    showPrompt();            // Loop back to asking for the card
    lastPromptMs = millis(); // Reset 8-second timer for next alert
  }

  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) {
    return;
  }

  String uid = getCardUid();
  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();

  if (uid == VALID_TAG) {
    logEvent("ACCESS_GRANTED", "UID: " + uid);
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("ACCESS GRANTED");
    lcd.setCursor(0, 1);
    lcd.print("GATE OPEN");

    digitalWrite(PIN_LED_G, HIGH);
    gateServo.write(90);
    chimeGrant();
    delay(4000);

   gateServo.write(0);
    digitalWrite(PIN_LED_G, LOW);
    logEvent("GATE_CLOSED", "Gate returned to closed position");

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("GATE CLOSED");
    lcd.setCursor(0, 1);
    lcd.print("SYSTEM SECURE");
    delay(1500);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("SYSTEM READY");
    lcd.setCursor(0, 1);
    lcd.print("SECURE CHECKPOINT");
    currentState = STATE_IDLE;
  } else {
    failCount++;
    logEvent("ACCESS_DENIED", "UID: " + uid + " | Fail count: " + String(failCount));
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("ACCESS DENIED");
    lcd.setCursor(0, 1);
    lcd.print("TRY VALID CARD");

    digitalWrite(PIN_LED_R, HIGH);
    buzzDeny();
    delay(1500);
    digitalWrite(PIN_LED_R, LOW);

    // Stay in STATE_AWAITING_TAG and reset 8-second timer
    showPrompt();
    lastPromptMs = millis();
  }
}