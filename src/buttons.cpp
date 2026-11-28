#include "buttons.hpp"
#include "bed.hpp"

bool headrestSelected = true;
bool lastSelectPressed = false;
bool isMoving = false;
unsigned long lastSendTime = 0;

bool isPressed(int pin) {
  return digitalRead(pin) == LOW;
}

void setupButtons(void) {
  pinMode(SELECT_BUTTON_PIN, INPUT_PULLUP);
  pinMode(UP_BUTTON_PIN,     INPUT_PULLUP);
  pinMode(DOWN_BUTTON_PIN,   INPUT_PULLUP);
}

void buttonsLoop(void) {
  static unsigned long lastRead = 0;
  if (millis() - lastRead < READ_INTERVAL_MS) {
    return;
  }
  lastRead = millis();

  bool selectPressed = isPressed(SELECT_BUTTON_PIN);
  if (selectPressed && !lastSelectPressed) {
    headrestSelected = !headrestSelected;
    Serial.println(headrestSelected ? "Selected: headrest" : "Selected: footrest");
  }
  lastSelectPressed = selectPressed;

  bool upPressed   = isPressed(UP_BUTTON_PIN);
  bool downPressed = isPressed(DOWN_BUTTON_PIN);
  bool onlyOnePressed = (upPressed != downPressed);

  if (onlyOnePressed) {
    if (millis() - lastSendTime >= REPEAT_INTERVAL_MS) {
      if (headrestSelected) {
        moveHeadrest(upPressed);
      } else {
        moveFootrest(upPressed);
      }
      lastSendTime = millis();
      isMoving = true;
    }
  } else if (isMoving) {
    stopMotor();
    isMoving = false;
  }
}
