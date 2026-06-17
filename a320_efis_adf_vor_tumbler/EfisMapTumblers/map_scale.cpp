#include "EfisMapTumblers.h"

MapScaleState mapScaleState;

// Map scale code
MapScaleState getMapScaleState(int pinValue) {
  if (pinValue >= 1013) { 
    return MAP_SCALE_TEN; 
  }
  if (pinValue >= 842)  { 
    return MAP_SCALE_TWENTY; 
  }
  if (pinValue >= 615)  { 
    return MAP_SCALE_FOURTY; 
  }
  if (pinValue >= 412)  { 
    return MAP_SCALE_EIGHTY; 
  }
  if (pinValue >= 280)  { 
    return MAP_SCALE_ONE_HUNDRED_AND_SIXTY; 
  }
  return MAP_SCALE_THREE_HUNDRED_AND_TWENTY;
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
  int pinValue = analogRead(MAP_SCALE_POTENTIOMETER_PIN);
  mapScaleState = getMapScaleState(pinValue);
  sendCommand(getHumanReadableMapScaleState(mapScaleState));
}

void processMapScaleValue() {
  int pinValue = analogRead(MAP_SCALE_POTENTIOMETER_PIN);
  MapScaleState currentMapScaleState = getMapScaleState(pinValue);
  
  if (currentMapScaleState != mapScaleState) {
    mapScaleState = currentMapScaleState;
    sendCommand(getHumanReadableMapScaleState(mapScaleState));
  }
}