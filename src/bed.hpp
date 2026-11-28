#pragma once
#include <Arduino.h>
#include <NimBLEDevice.h>

#define BED__FLAT          'O'
#define BED__ZERO_GRAVITY  'T'
#define BED__TV_MODE       'S'
#define BED__ANTI_SNORE    'R'
#define BED__HEADREST_UP   'K'
#define BED__HEADREST_DOWN 'L'
#define BED__FOOTREST_UP   'M'
#define BED__FOOTREST_DOWN 'N'
#define BED__STOP_MOTOR    'b'

#define BED_NAME_PREFIX "HHC"   // bed's Bluetooth name starts with this
#define SERVICE_UUID    "ffe0"  // the bed's "service"
#define COMMAND_UUID    "ffe1"  // the "characteristic" we write commands to

void setupBed(void);
bool connectToBed(void);
void sendCommand(char letter);

void queueCommand(char letter);
void bedLoop(void);

void moveHeadrest(bool directionUp);
void moveFootrest(bool directionUp);
void stopMotor(void);
