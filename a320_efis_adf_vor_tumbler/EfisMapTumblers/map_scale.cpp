#include "EfisMapTumblers.h"

MapScaleState mapScaleState;

// Map scale code
MapScaleState getMapScaleState() {
  byte enabledPin = 0;

  for (byte pin : (byte[])MAP_SCALE_PINS) {
    if (digitalRead(pin) == LOW) {
      enabledPin = pin;
      break;
    }
  }

  switch (enabledPin) {
    case MAP_SCALE_10_PIN:
      return MAP_SCALE_TEN;
    case MAP_SCALE_20_PIN:
      return MAP_SCALE_TWENTY;
    case MAP_SCALE_40_PIN:
      return MAP_SCALE_FOURTY;
    case MAP_SCALE_80_PIN:
      return MAP_SCALE_EIGHTY; 
    case MAP_SCALE_160_PIN:
      return MAP_SCALE_ONE_HUNDRED_AND_SIXTY;
    case MAP_SCALE_320_PIN:
      return MAP_SCALE_THREE_HUNDRED_AND_TWENTY;
    default:
      return MAP_SCALE_ONE_HUNDRED_AND_SIXTY; 
  }
}

String getHumanReadableMapScaleState(MapScaleState state) {
  switch (state) {
    case MAP_SCALE_TEN: {
      return "MAP_SCALE:10";
    }
    case MAP_SCALE_TWENTY: {
      return "MAP_SCALE:20";
    }
    case MAP_SCALE_FOURTY: {
      return "MAP_SCALE:40";
    }
    case MAP_SCALE_EIGHTY: {
      return "MAP_SCALE:80";
    }
    case MAP_SCALE_ONE_HUNDRED_AND_SIXTY: {
      return "MAP_SCALE:160";
    }
    case MAP_SCALE_THREE_HUNDRED_AND_TWENTY:
    default: {
      return "MAP_SCALE:320";
    }
  }
}

void initializeMapScaleValue() {
  for (byte pin : (byte[])MAP_SCALE_PINS) {
    pinMode(pin, INPUT_PULLUP);
  }
  
  mapScaleState = getMapScaleState();
  sendCommand(getHumanReadableMapScaleState(mapScaleState));
}

void processMapScaleValue() {
  MapScaleState currentMapScaleState = getMapScaleState();
  
  if (currentMapScaleState != mapScaleState) {
    mapScaleState = currentMapScaleState;
    sendCommand(getHumanReadableMapScaleState(mapScaleState));
  }
}