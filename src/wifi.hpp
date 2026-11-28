#pragma once
#include <Arduino.h>
#include <WiFi.h>

#define CONNECT_TIMEOUT_MS 30000
#define MAX_DOWN_TIME_MS   (5 * 60 * 1000)

void connectToWifi(const char* wifiName, const char* wifiPassword);
void checkWifiConnection(void);
