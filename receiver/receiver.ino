#include <Wire.h>
#include <SPI.h>
#include <LoRa.h>
#include <LiquidCrystal_I2C.h>

#define LORA_CS   5
#define LORA_RST  14
#define LORA_IRQ  26

// Initialize the LCD (16x2 I2C LCD)
LiquidCrystal_I2C lcd(0x27, 16, 2);  // Change address if needed

void setup() {
  Serial.begin(115200);
  delay(1000);

  // Initialize LCD
  lcd.init();                  // Initialize LCD
  lcd.backlight();             // Turn on backlight
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Initializing...");
  delay(1000);

  // Initialize LoRa
  LoRa.setPins(LORA_CS, LORA_RST, LORA_IRQ);
  if (!LoRa.begin(915E6)) {    // Adjust the frequency (915E6 for US, 868E6 for EU, etc.)
    Serial.println("❌ LoRa init failed!");
    lcd.setCursor(0, 0);
    lcd.print("LoRa Init Failed");
    while (1);
  }

  Serial.println("✅ LoRa Receiver Ready");
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Receiver Ready");
  delay(1500);  // Delay for 1.5 seconds before clearing LCD
  lcd.clear();
}

void loop() {
  int packetSize = LoRa.parsePacket();  // Check if there's a received packet

  if (packetSize > 0) {
    String receivedMessage = "";

    // Read the incoming LoRa message byte by byte
    while (LoRa.available()) {
      receivedMessage += (char)LoRa.read();
    }

    // Print to Serial Monitor
    Serial.println("📥 Message Received:");
    Serial.println(receivedMessage);
    Serial.println("-----------------------------");

    // Display the received message on LCD
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Leak Status:");
    lcd.setCursor(0, 1);
    lcd.print(receivedMessage.substring(0, 16));  // Display up to 16 characters
    delay(3000);  // Display message for 3 seconds
    lcd.clear();  // Clear LCD for next message
  }

  delay(200);  // Delay to prevent constant polling
}

