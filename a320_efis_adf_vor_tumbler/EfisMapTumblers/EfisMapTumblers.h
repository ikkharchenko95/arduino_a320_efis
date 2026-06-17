#ifndef EFIS_MAP_TUMBLERS_H
#define EFIS_MAP_TUMBLERS_H

#include <Arduino.h>

#define COMMAND_PREFIX "EFIS_MAP_TUMBLERS:1:"
#define PING_COMMAND "EFIS_MAP_TUMBLERS:1:PING:PONG"

#define ADF_VOR_SELECTOR_1_PIN_UP 2
#define ADF_VOR_SELECTOR_1_PIN_DOWN 3
#define ADF_VOR_SELECTOR_2_PIN_UP 4
#define ADF_VOR_SELECTOR_2_PIN_DOWN 5

#define ROSE_POTENTIOMETER_PIN A0
#define MAP_SCALE_POTENTIOMETER_PIN A1

// Enums
enum RoseState {
  ROSE_LS,
  ROSE_VOR,
  ROSE_NAV,
  ROSE_ARC,
  ROSE_PLAN
};

enum MapScaleState {
  MAP_SCALE_TEN,
  MAP_SCALE_TWENTY,
  MAP_SCALE_FOURTY,
  MAP_SCALE_EIGHTY,
  MAP_SCALE_ONE_HUNDRED_AND_SIXTY,
  MAP_SCALE_THREE_HUNDRED_AND_TWENTY
};

enum SelectorState {
  STATE_OFF,
  STATE_ADF,
  STATE_VOR
};

// Обработка селекторов
void initializeSelector(int selectorNumber, int pinUp, int pinDown);
void processSelectorState(int selectorNumber, int pinUp, int pinDown);
void printSelectorState(int selectorNumber, SelectorState state);
String getHumanReadableSelectorState(int selectorNumber, SelectorState state);
SelectorState getSelectorState(int pinUp, int pinDown);

// Обработка энкодера Rose
RoseState getRoseState(int pinValue);
String getHumanReadableRoseState(RoseState state);
void initializeRoseValue();
void processRoseValue();

// Обработка энкодера Map Scale
MapScaleState getMapScaleState(int pinValue);
String getHumanReadableMapScaleState(MapScaleState state);
void initializeMapScaleValue();
void processMapScaleValue();

// Обработка Serial
void initSerial();
void doSendHeartbeat();
void sendCommand(String command);

#endif