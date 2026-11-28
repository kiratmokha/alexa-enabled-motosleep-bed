#pragma once
#include <Arduino.h>
#include <Espalexa.h>

void addDevices(Espalexa& espalexa);
void alexaLoop(Espalexa& espalexa);
void onFlat(uint8_t brightness);
void onZeroGravity(uint8_t brightness);
void onTvMode(uint8_t brightness);
void onAntiSnore(uint8_t brightness);
