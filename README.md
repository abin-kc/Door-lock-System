# Door-lock-System
It’s an RFID-based smart door lock using an Arduino Uno. When you tap a card on the MFRC522 reader, it reads the card's unique ID over SPI and compares it to a stored authorized ID. If it matches, the Arduino sends a PWM signal to rotate the servo motor between 70° and 160° to lock or unlock the latch, while showing the status on an I2C LCD.

# RFID Door Lock System

An Arduino-based smart lock using an MFRC522 RFID reader, 16x2 I2C LCD, and a servo motor.

## Components
- Arduino Uno
- MFRC522 RFID Reader + Card/Tag
- 16x2 I2C LCD
- SG90 Servo Motor

## Wiring
- **RFID (SPI):** SDA -> D10, SCK -> D13, MOSI -> D11, MISO -> D12, RST -> D9, 3.3V -> 3.3V, GND -> GND
- **LCD (I2C):** SDA -> A4, SCL -> A5, VCC -> 5V, GND -> GND
- **Servo:** Signal -> D3, VCC -> 5V, GND -> GND

## Quick Setup
1. Install `MFRC522` and `LiquidCrystal_I2C` libraries in Arduino IDE.
2. Upload the code and open **Serial Monitor** (9600 baud).
3. Tap your RFID card to see its UID, paste it into `authorizedUID` in the code, and re-upload.
