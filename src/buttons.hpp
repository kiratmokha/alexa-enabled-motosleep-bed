#pragma once
#include <Arduino.h>

#define SELECT_BUTTON_PIN 25
#define UP_BUTTON_PIN     26
#define DOWN_BUTTON_PIN   27

#define READ_INTERVAL_MS   50
#define REPEAT_INTERVAL_MS 200

void setupButtons(void);
void buttonsLoop(void);
