#include <SPI.h>
#include <MFRC522.h>
#include <Servo.h>

#define SS_PIN 10   // SDA pin
#define RST_PIN 9   // RST pin
#define SERVO_PIN 3 // Servo signal pin

MFRC522 mfrc522(SS_PIN, RST_PIN); 
Servo myServo;

// ---- AUTHORIZED CARDS ----
// Format: {UID length, byte1, byte2, ...}
const byte AUTH_COUNT = 2;
byte authorizedUIDs[AUTH_COUNT][10] = {
  {4, 0x13, 0xFF, 0x59, 0x31},  // first card
  {4, 0x75, 0x4F, 0xB9, 0x03}   // second card
};

bool checkAuthorized(byte *uid, byte uidSize) {
  for (byte i = 0; i < AUTH_COUNT; i++) {
    byte storedSize = authorizedUIDs[i][0];
    if (storedSize != uidSize) continue; // size must match
    bool match = true;
    for (byte j = 0; j < uidSize; j++) {
      if (uid[j] != authorizedUIDs[i][j+1]) {
        match = false;
        break;
      }
    }
    if (match) return true;
  }
  return false;
}

void setup() {
  Serial.begin(9600);
  SPI.begin();
  mfrc522.PCD_Init();

  myServo.attach(SERVO_PIN);
  myServo.write(0); // locked

  Serial.println("RFID + Servo Lock Ready");
}

void loop() {
  if (!mfrc522.PICC_IsNewCardPresent()) return;
  if (!mfrc522.PICC_ReadCardSerial()) return;

  // Print UID
  Serial.print("Card UID:");
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    Serial.print(" ");
    Serial.print(mfrc522.uid.uidByte[i], HEX);
  }
  Serial.println();

  // Check if authorized
  if (checkAuthorized(mfrc522.uid.uidByte, mfrc522.uid.size)) {
    Serial.println("ACCESS GRANTED ✅ - Unlocking servo...");
    myServo.write(90);   // unlock
    delay(3000);         // keep unlocked
    myServo.write(0);    // lock again
    Serial.println("Door locked again.");
  } else {
    Serial.println("ACCESS DENIED ❌");
    // optional: wiggle servo as "deny"
    myServo.write(0);
    delay(200);
    myServo.write(20);
    delay(200);
    myServo.write(0);
  }

  mfrc522.PICC_HaltA();
}
