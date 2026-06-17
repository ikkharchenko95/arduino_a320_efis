#include "EfisKorryButtons.h"

void setup() {
  initSerial();
  setupLedPins();

  updateAllLeds();
}

void loop() {
  processFirstLedLine();

  processSecondLedLine();
}

