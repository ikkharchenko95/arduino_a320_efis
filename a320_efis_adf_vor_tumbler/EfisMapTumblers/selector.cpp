#include "EfisMapTumblers.h"

SelectorState selectorStates[2]; 

// Selector code
void initializeSelector(int selectorNumber, int pinUp, int pinDown) {
  pinMode(pinUp, INPUT_PULLUP);
  pinMode(pinDown, INPUT_PULLUP);

  SelectorState currentSelectorState = getSelectorState(pinUp, pinDown);
  selectorStates[selectorNumber - 1] = currentSelectorState;

  printSelectorState(selectorNumber, currentSelectorState);
}

void processSelectorState(int selectorNumber, int pinUp, int pinDown) {
  SelectorState currentSelectorState = getSelectorState(pinUp, pinDown);
  int selectorNum = selectorNumber - 1;

  if (currentSelectorState != selectorStates[selectorNum]) {
    selectorStates[selectorNum] = currentSelectorState;
    printSelectorState(selectorNumber, currentSelectorState);
  }
}

void printSelectorState(int selectorNumber, SelectorState state) {
  String stateDescription = getHumanReadableSelectorState(selectorNumber, state);
  sendCommand(stateDescription);
}

String getHumanReadableSelectorState(int selectorNumber, SelectorState state) {
  char buffer[32]; // ИСПРАВЛЕНО: Безопасный размер буфера, плата больше не зависнет

  switch (state) {
    case STATE_ADF: {
      snprintf(buffer, sizeof(buffer), "BEACON_%d:ADF", selectorNumber);
      break;
    }
    case STATE_VOR: {
      snprintf(buffer, sizeof(buffer), "BEACON_%d:VOR", selectorNumber);
      break;
    }
    case STATE_OFF:
    default: {
      snprintf(buffer, sizeof(buffer), "BEACON_%d:OFF", selectorNumber);
      break;
    }
  }

  return String(buffer);
}

SelectorState getSelectorState(int pinUp, int pinDown) {
  if (digitalRead(pinUp) == LOW) {
    return STATE_ADF;
  } else if (digitalRead(pinDown) == LOW) {
    return STATE_VOR;
  } else {
    return STATE_OFF;
  }
}