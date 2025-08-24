#include <Wire.h>
#include <SPI.h>
#include <LoRa.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_ADXL345_U.h>

// LoRa pins for ESP32
#define LORA_CS   5
#define LORA_RST  14
#define LORA_IRQ  26

// Output pins
#define LED_PIN     2
#define BUZZER_PIN   4  // Add buzzer pin

// Vibration threshold for leakage detection
const float VIBRATION_THRESHOLD = 10.5;

// ADXL345 object
Adafruit_ADXL345_Unified accel = Adafruit_ADXL345_Unified(123);

void setup() {
  Serial.begin(115200);
  while (!Serial);  // Wait for Serial Monitor to connect
  delay(1000);

  Serial.println("🔧 Starting System Initialization...");

  // Setup LED and Buzzer pins
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  // Initialize ADXL345
  Serial.print("📦 Initializing ADXL345... ");
  if (!accel.begin()) {
    Serial.println("❌ Failed (Sensor not detected)");
    while (1);
  }
  accel.setRange(ADXL345_RANGE_2_G);
  accel.setDataRate(ADXL345_DATARATE_100_HZ);
  Serial.println("✅ Done");

  // Initialize LoRa
  Serial.print("📡 Initializing LoRa... ");
  LoRa.setPins(LORA_CS, LORA_RST, LORA_IRQ);
  if (!LoRa.begin(915E6)) {
    Serial.println("❌ Failed (Check wiring)");
    while (1);
  }
  Serial.println("✅ Done");

  Serial.println("🚀 System Ready. Monitoring for leakage...\n");
}

void loop() {
  sensors_event_t event;
  accel.getEvent(&event);

  float totalAccel = sqrt(
    pow(event.acceleration.x, 2) +
    pow(event.acceleration.y, 2) +
    pow(event.acceleration.z, 2)
  );

  Serial.print("📈 Acceleration: ");
  Serial.println(totalAccel);

  if (totalAccel > VIBRATION_THRESHOLD) {
    Serial.println("⚠ Water Leakage Detected!");

    // Send message via LoRa
    LoRa.beginPacket();
    LoRa.print("⚠ Water Leakage Detected!");
    LoRa.endPacket();
    Serial.println("📤 LoRa Message Sent: ⚠ Water Leakage Detected!");

    // Activate LED and buzzer
    digitalWrite(LED_PIN, HIGH);
    digitalWrite(BUZZER_PIN, HIGH);
    delay(500);
    digitalWrite(LED_PIN, LOW);
    digitalWrite(BUZZER_PIN, LOW);
  } else {
    Serial.println("✅ No Leakage");

    // Send normal message via LoRa
    LoRa.beginPacket();
    LoRa.print("✅ No Leakage");
    LoRa.endPacket();
    Serial.println("📤 LoRa Message Sent: ✅ No Leakage");
  }

  Serial.println("-----------------------------");
  delay(1000);
}
