#include "EfisMapTumblers.h"

RoseState roseState;

// Rose state code
RoseState getRoseState(int pinValue) {
  if (pinValue >= 1013) { return ROSE_LS; }
  if (pinValue >= 842)  { return ROSE_VOR; }
  if (pinValue >= 615)  { return ROSE_NAV; }
  if (pinValue >= 412)  { return ROSE_ARC; }
  return ROSE_PLAN;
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
    case ROSE_PLAN: 
    default: {
      return "MAP_MODE:PLAN";
    }
  }
}

void initializeRoseValue() {
  int pinValue = analogRead(ROSE_POTENTIOMETER_PIN);
  roseState = getRoseState(pinValue);
  sendCommand(getHumanReadableRoseState(roseState));
}

void processRoseValue() {
  int pinValue = analogRead(ROSE_POTENTIOMETER_PIN);
  RoseState currentRoseState = getRoseState(pinValue);

  if (currentRoseState != roseState) {
    roseState = currentRoseState;
    sendCommand(getHumanReadableRoseState(roseState));
  }
}