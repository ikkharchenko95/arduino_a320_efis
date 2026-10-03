#include "EfisMapTumblers.h"

RoseState roseState;

// Rose state code
RoseState getRoseState() {
  byte enabledPin = 0;

  for (byte pin : (byte[])ROSE_PINS) {
    if (digitalRead(pin) == LOW) {
      enabledPin = pin;
      break;
    }
  }

  switch (enabledPin) {
    case ROSE_LS_PIN:
      return ROSE_LS;
    case ROSE_VOR_PIN:
      return ROSE_VOR;
    case ROSE_NAV_PIN:
      return ROSE_NAV;
    case ROSE_ARC_PIN:
      return ROSE_ARC; 
    case ROSE_PLAN_PIN:
      return ROSE_PLAN;
    case ROSE_ENG_PIN:
    default:
      return ROSE_ENG;
  }
}

String getHumanReadableRoseState(RoseState state) {
  switch (state) {
    case ROSE_LS: {
      return "MAP_MODE:LS";
    }
    case ROSE_VOR: {
      return "MAP_MODE:VOR";
    }
    case ROSE_NAV: {
      return "MAP_MODE:NAV";
    }
    case ROSE_ARC: {
      return "MAP_MODE:ARC";
    }
    case ROSE_PLAN: {
      return "MAP_MODE:PLAN";
    }
    case ROSE_ENG: {
      return "MAP_MODE:ENG";
    }
    default: {
      return "MAP_MODE:ENG";
    }
  }
}


void initializeRoseValue() {
  for (byte pin : (byte[])ROSE_PINS) {
    pinMode(pin, INPUT_PULLUP);
  }

  roseState = getRoseState();
  sendCommand(getHumanReadableRoseState(roseState));
}

void processRoseValue() {
  RoseState currentRoseState = getRoseState();

  if (currentRoseState != roseState) {
    roseState = currentRoseState;
    sendCommand(getHumanReadableRoseState(roseState));
  }
}