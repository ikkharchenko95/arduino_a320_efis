#include "EfisBarometer.h"

// Глобальные переменные
bool isInHgMode = false;
bool isStdModeActive = false;
int pressureHpa = 1013;
int pressureInHgX100 = 2992;
bool isGotCommandFromSerial = false;

void setup() {
  initSerial();
  initDisplay();
  initPins();
  initPressure();
}

void loop() {
  processSerialCommands();
  processStdButton();
  processBaroTypeButton();
  
  if (isGotCommandFromSerial) {
    updateDisplay();
    isGotCommandFromSerial = false;
  } else {
    if (!isStdModeActive) {
      readEncoder();
    }
    updateDisplayPeriodically();
  }

  doSendHeartbeat();
}
