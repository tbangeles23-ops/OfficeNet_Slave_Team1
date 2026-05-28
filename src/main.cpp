#include <WiFi.h>
#include <esp_now.h>

// MAC address of HELTEC RX 1
uint8_t receiverMAC[] = {0x64, 0xE8, 0x33, 0x67, 0x95, 0x98};

// Message structure
typedef struct {
  char text[32];
} Message;

Message msg;

// ESP-NOW send callback
void onSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  Serial.print("Send Status: ");

  if (status == ESP_NOW_SEND_SUCCESS) {
    Serial.println("SUCCESS");
  } else {
    Serial.println("FAIL");
  }
}

void setup() {
  Serial.begin(115200);

  // Set device as WiFi Station
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();

  // Show this transmitter MAC
  Serial.print("TX MAC Address: ");
  Serial.println(WiFi.macAddress());

  // Initialize ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW Init Failed");
    return;
  }

  // Register callback
  esp_now_register_send_cb(onSent);

  // Add receiver peer
  esp_now_peer_info_t peerInfo = {};
  memcpy(peerInfo.peer_addr, receiverMAC, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Failed to add peer");
    return;
  }

  Serial.println("Heltec TX Ready");
}

void loop() {

  // Message to send
  strcpy(msg.text, "Helloo poo hihe");

  // Send message
  esp_now_send(receiverMAC, (uint8_t *)&msg, sizeof(msg));

  Serial.println("Message Sent");

  delay(2000);
}
