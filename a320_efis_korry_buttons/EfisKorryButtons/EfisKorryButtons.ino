#include "EfisKorryButtons.h"

void setup() {
  initSerial();
  setupPins();

  updateAllLeds();
}

void loop() {
  processAllButtons();
}

