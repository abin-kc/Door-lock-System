#include <SPI.h>
#include <MFRC522.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

// Pin setup
#define SS_PIN 10
#define RST_PIN 9
#define SERVO_PIN 3

// Change this to your card's UID from Serial Monitor
String authorizedUID = "XX XX XX XX"; 
bool isLocked = true;

MFRC522 rfid(SS_PIN, RST_PIN);
LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo lockServo;

void setup() {
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();
  
  lcd.init();
  lcd.backlight();
  
  lockServo.attach(SERVO_PIN);
  lockServo.write(70); // Start in locked position
}

void loop() {
  lcd.setCursor(4, 0);
  lcd.print("Welcome!");
  lcd.setCursor(1, 1);
  lcd.print("Put your card");

  // Wait for a card
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) {
    return;
  }

  // Read and format card UID
  String scannedUID = "";
  for (byte i = 0; i < rfid.uid.size; i++) {
    scannedUID += (rfid.uid.uidByte[i] < 0x10 ? " 0" : " ");
    scannedUID += String(rfid.uid.uidByte[i], HEX);
  }
  scannedUID.toUpperCase();
  scannedUID = scannedUID.substring(1); // Remove leading space

  Serial.println("Card UID: " + scannedUID); // Prints UID for setup

  // Check if card matches
  lcd.clear();
  if (scannedUID == authorizedUID) {
    if (isLocked) {
      lockServo.write(160);
      lcd.print("Door is open");
      isLocked = false;
    } else {
      lockServo.write(70);
      lcd.print("Door is locked");
      isLocked = true;
    }
  } else {
    lcd.print("Wrong card!");
  }

  delay(1500);
  lcd.clear();
  rfid.PICC_HaltA(); // Stop reading the same card repeatedly
}
