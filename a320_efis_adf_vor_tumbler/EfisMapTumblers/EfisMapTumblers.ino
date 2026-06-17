#include "EfisMapTumblers.h"

// Setup
void setup() {
  initSerial();

  initializeSelector(1, ADF_VOR_SELECTOR_1_PIN_UP, ADF_VOR_SELECTOR_1_PIN_DOWN);
  initializeSelector(2, ADF_VOR_SELECTOR_2_PIN_UP, ADF_VOR_SELECTOR_2_PIN_DOWN);

  initializeRoseValue();
  initializeMapScaleValue();
}

// Loop
void loop() {
  doSendHeartbeat();
  processSelectorState(1, ADF_VOR_SELECTOR_1_PIN_UP, ADF_VOR_SELECTOR_1_PIN_DOWN);
  processSelectorState(2, ADF_VOR_SELECTOR_2_PIN_UP, ADF_VOR_SELECTOR_2_PIN_DOWN);

  processRoseValue();
  processMapScaleValue();

  delay(200);
}