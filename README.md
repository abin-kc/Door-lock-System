# Door-lock-System
It’s an RFID-based smart door lock using an Arduino Uno. When you tap a card on the MFRC522 reader, it reads the card's unique ID over SPI and compares it to a stored authorized ID. If it matches, the Arduino sends a PWM signal to rotate the servo motor between 70° and 160° to lock or unlock the latch, while showing the status on an I2C LCD.
