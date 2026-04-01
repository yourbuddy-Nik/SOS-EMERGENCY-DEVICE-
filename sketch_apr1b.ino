#include <SPI.h>
#include <LoRa.h>

// ---------------- LoRa Pins ----------------
#define LORA_SCK   18
#define LORA_MISO  19
#define LORA_MOSI  23
#define LORA_SS    5
#define LORA_RST   14
#define LORA_DIO0  21   // You connected DIO0 to GPIO 21

#define LORA_BAND 433E6

void setup() {
  Serial.begin(115200);

  SPI.begin(LORA_SCK, LORA_MISO, LORA_MOSI, LORA_SS);
  LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);

  if (!LoRa.begin(LORA_BAND)) {
    Serial.println("LoRa Receiver Failed!");
    while (1);
  }

  Serial.println("Receiver Ready");
}

void loop() {
  int packetSize = LoRa.parsePacket();

  if (packetSize) {
    Serial.println("\n📩 Message Received:");

    while (LoRa.available()) {
      Serial.print((char)LoRa.read());
    }

    Serial.print("\nRSSI: ");
    Serial.println(LoRa.packetRssi());
  }
}