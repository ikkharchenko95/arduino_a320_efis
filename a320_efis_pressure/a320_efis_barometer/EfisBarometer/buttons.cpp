#include "EfisBarometer.h"

unsigned long lastDisplayUpdate = 0;
int lastCLKState = 0;

unsigned long lastStdDebounceTime = 0;
bool lastStdReading = HIGH;
bool stdButtonState = HIGH;

bool lastBaroTypeReading = HIGH;
bool baroTypeButtonState = HIGH;
unsigned long lastBaroTypeDebounceTime = 0;


void initPins() {
  pinMode(CLK_PIN, INPUT_PULLUP);
  pinMode(DT_PIN, INPUT_PULLUP);
  pinMode(SW_PIN, INPUT_PULLUP);
  pinMode(BARO_TYPE_BUTTON_PIN, INPUT_PULLUP);
  
  lastCLKState = digitalRead(CLK_PIN);
  lastStdReading = HIGH;
  stdButtonState = HIGH;
}

bool readStdButtonPhysicalState() {
  return digitalRead(STD_BUTTON_PIN);
}

bool debounceStdButton(bool currentStdReading) {
  if (currentStdReading != lastStdReading) {
    lastStdDebounceTime = millis();
  }
  
  lastStdReading = currentStdReading;

  if ((millis() - lastStdDebounceTime) > STD_BUTTON_DEBOUNCE_TIME) {
    if (currentStdReading != stdButtonState) {
      stdButtonState = currentStdReading;
      return true;
    }
  }
  return false;
}

void processStdButton() {
  bool currentStdReading = readStdButtonPhysicalState();
  if (debounceStdButton(currentStdReading)) {
    handleStdButtonStateChange();
  }
}

void handleStdButtonStateChange() {
  if (stdButtonState == LOW) {
    isStdModeActive = !isStdModeActive;

    if (isStdModeActive) {
      pressureHpa = 1013;
      pressureInHgX100 = 2992;
      Serial.print(COMMAND_PREFIX);
      Serial.println("PULL_STD:ON");
    } else {
      pressureHpa = 1013;
      pressureInHgX100 = 2992;
      outputBarometricValueToDisplay();
      lastDisplayUpdate = millis();
      Serial.print(COMMAND_PREFIX);
      Serial.println("PULL_STD:OFF");
    }

    outputBarometricValueToDisplay();
    lastDisplayUpdate = millis();
  }
}

void processBaroTypeButton() {
  bool currentBaroTypeReading = readBaroTypeButtonPhysicalState();
  if (debounceBaroTypeButton(currentBaroTypeReading)) {
    handleBaroTypeButtonStateChange();
  }
}

bool readBaroTypeButtonPhysicalState() {
  int analogValue = digitalRead(BARO_TYPE_BUTTON_PIN);
  return analogValue == 0 ? LOW : HIGH;
}

bool debounceBaroTypeButton(bool currentBaroTypeReading) {
  if (currentBaroTypeReading != lastBaroTypeReading) {
    lastBaroTypeDebounceTime = millis();
  }
  
  lastBaroTypeReading = currentBaroTypeReading;

  if ((millis() - lastBaroTypeDebounceTime) > BARO_TYPE_BUTTON_DEBOUNCE_TIME) {
    if (currentBaroTypeReading != baroTypeButtonState) {
      baroTypeButtonState = currentBaroTypeReading;
      return true;
    }
  }
  return false;
}

void handleBaroTypeButtonStateChange() {
  if (baroTypeButtonState == HIGH) {
    return;
  }
  isInHgMode = !isInHgMode;

  Serial.print(COMMAND_PREFIX);
  Serial.print("BARO_TYPE:");
  if (isInHgMode) {
    Serial.println("IN_HG");
  } else {
    Serial.println("HPA");
  }

  if (!isStdModeActive) {
    outputBarometricValueToDisplay();
    lastDisplayUpdate = millis();
  }
}

