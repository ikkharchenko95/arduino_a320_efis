#ifndef EFIS_MAP_TUMBLERS_H
#define EFIS_MAP_TUMBLERS_H

#include <Arduino.h>

#define COMMAND_PREFIX "EFIS_MAP_TUMBLERS:1:"
#define PING_COMMAND "EFIS_MAP_TUMBLERS:1:PING:PONG"

#define ADF_VOR_SELECTOR_1_PIN_UP A2
#define ADF_VOR_SELECTOR_1_PIN_DOWN A3
#define ADF_VOR_SELECTOR_2_PIN_UP A5
#define ADF_VOR_SELECTOR_2_PIN_DOWN A4

#define ROSE_LS_PIN 2
#define ROSE_VOR_PIN 3
#define ROSE_NAV_PIN 4
#define ROSE_ARC_PIN 5
#define ROSE_PLAN_PIN 6
#define ROSE_ENG_PIN 7

#define ROSE_PINS {ROSE_LS_PIN, ROSE_VOR_PIN, ROSE_NAV_PIN, ROSE_ARC_PIN, ROSE_PLAN_PIN, ROSE_ENG_PIN}

#define MAP_SCALE_10_PIN 8
#define MAP_SCALE_20_PIN 9
#define MAP_SCALE_40_PIN 10
#define MAP_SCALE_80_PIN 11
#define MAP_SCALE_160_PIN 12
#define MAP_SCALE_320_PIN 13

#define MAP_SCALE_PINS {MAP_SCALE_10_PIN, MAP_SCALE_20_PIN, MAP_SCALE_40_PIN, MAP_SCALE_80_PIN, MAP_SCALE_160_PIN, MAP_SCALE_320_PIN}

// Enums
enum RoseState {
  ROSE_LS,
  ROSE_VOR,
  ROSE_NAV,
  ROSE_ARC,
  ROSE_PLAN,
  ROSE_ENG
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
RoseState getRoseState();
String getHumanReadableRoseState(RoseState state);
void initializeRoseValue();
void processRoseValue();

// Обработка энкодера Map Scale
MapScaleState getMapScaleState();
String getHumanReadableMapScaleState(MapScaleState state);
void initializeMapScaleValue();
void processMapScaleValue();

// Обработка Serial
void initSerial();
void doSendHeartbeat();
void sendCommand(String command);

#endif