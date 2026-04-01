#include <SPI.h>
#include <LoRa.h>
#include <TinyGPS++.h>
#include <HardwareSerial.h>

// ---------------- LoRa Pins ----------------
#define LORA_SCK   18
#define LORA_MISO  19
#define LORA_MOSI  23
#define LORA_SS    5
#define LORA_RST   14
#define LORA_DIO0  27

// ---------------- Button ----------------
#define BUTTON_PIN 13  // Active LOW

// ---------------- GPS ----------------
TinyGPSPlus gps;
HardwareSerial gpsSerial(1);

#define GPS_RX 16
#define GPS_TX 17

#define LORA_BAND 433E6

bool buttonLock = false;

void setup() {
  Serial.begin(115200);

  pinMode(BUTTON_PIN, INPUT_PULLUP);

  // GPS init
  gpsSerial.begin(9600, SERIAL_8N1, GPS_RX, GPS_TX);

  // LoRa init
  SPI.begin(LORA_SCK, LORA_MISO, LORA_MOSI, LORA_SS);
  LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);

  if (!LoRa.begin(LORA_BAND)) {
    Serial.println("LoRa Failed!");
    while (1);
  }

  Serial.println("Transmitter Ready");
}

void loop() {

  // Keep updating GPS
  while (gpsSerial.available()) {
    gps.encode(gpsSerial.read());
  }

  // Button pressed
  if (digitalRead(BUTTON_PIN) == LOW && !buttonLock) {
    buttonLock = true;

    Serial.println("Button Pressed → Waiting for GPS fix...");

    // Wait for valid GPS
    while (!gps.location.isValid()) {
      while (gpsSerial.available()) {
        gps.encode(gpsSerial.read());
      }
      delay(100);
    }

    float lat = gps.location.lat();
    float lon = gps.location.lng();

    Serial.println("GPS FIX ACQUIRED");
    Serial.print("LAT: "); Serial.println(lat, 6);
    Serial.print("LON: "); Serial.println(lon, 6);

    // Send LoRa message
    LoRa.beginPacket();
    LoRa.print("EMERGENCY !!!! ");
    LoRa.print("LAT:");
    LoRa.print(lat, 6);
    LoRa.print(" LONG:");
    LoRa.print(lon, 6);
    LoRa.endPacket();

    Serial.println("Message Sent");

    // Wait for release
    while (digitalRead(BUTTON_PIN) == LOW) delay(50);
    buttonLock = false;
  }
}