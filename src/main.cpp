#include <Arduino.h>
#include "secrets.h"
#include "wifi.hpp"
#include "bed.hpp"
#include "alexa.hpp"
#include "buttons.hpp"

Espalexa espalexa;

void setup() {
  Serial.begin(115200);
  delay(1000);
  connectToWifi(WIFI_NAME, WIFI_PASSWORD);
  setupBed();
  addDevices(espalexa);
  setupButtons();
}

void loop() {
  alexaLoop(espalexa);
  bedLoop();
  buttonsLoop();
  checkWifiConnection();

  if (Serial.available() > 0) {
    char letter = Serial.read();
    if (letter != '\n' && letter != '\r') {
      sendCommand(letter);
    }
  }
}
