#include "alexa.hpp"
#include "bed.hpp"

void addDevices(Espalexa& espalexa) {
  espalexa.addDevice("Bed Flat",     onFlat);
  espalexa.addDevice("Zero Gravity", onZeroGravity);
  espalexa.addDevice("TV Mode",      onTvMode);
  espalexa.addDevice("Anti Snore",   onAntiSnore);
  espalexa.begin();

  Serial.println("Alexa devices added.");
}

void alexaLoop(Espalexa& espalexa) {
  espalexa.loop();
}

void onFlat(uint8_t brightness)        { if (brightness > 0) queueCommand(BED__FLAT); }
void onZeroGravity(uint8_t brightness) { if (brightness > 0) queueCommand(BED__ZERO_GRAVITY); }
void onTvMode(uint8_t brightness)      { if (brightness > 0) queueCommand(BED__TV_MODE); }
void onAntiSnore(uint8_t brightness)   { if (brightness > 0) queueCommand(BED__ANTI_SNORE); }
