#include "wifi.hpp"

void connectToWifi(const char* wifiName, const char* wifiPassword) {
  WiFi.setAutoReconnect(true);
  WiFi.begin(wifiName, wifiPassword);
  Serial.print("Connecting to Wi-Fi");

  unsigned long startTime = millis();
  while (WiFi.status() != WL_CONNECTED) {
    if (millis() - startTime > CONNECT_TIMEOUT_MS) {
      Serial.println("\nWi-Fi failed, restarting...");
      ESP.restart();
    }
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("Connected to Wi-Fi");
}

void checkWifiConnection(void) {
  static unsigned long lastConnected = millis();

  if (WiFi.status() == WL_CONNECTED) {
    lastConnected = millis();
  } else if (millis() - lastConnected > MAX_DOWN_TIME_MS) {
    Serial.println("Wi-Fi down too long, restarting...");
    ESP.restart();
  }
}
