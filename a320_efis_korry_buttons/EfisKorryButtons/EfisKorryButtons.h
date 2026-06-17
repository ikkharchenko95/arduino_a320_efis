#ifndef EFIS_KORRY_BUTTONS_H
#define EFIS_KORRY_BUTTONS_H

#include <Arduino.h>

#define LINE_1 A0
#define LINE_2 A1

#define LED_FD 3
#define LED_LS 4
#define LED_CSTR 5
#define LED_WPT 6
#define LED_VOR 7
#define LED_NDB 8
#define LED_ARPT 9

#define COMMAND_PREFIX "EFIS_KORRY_BUTTONS:1:"
#define PING_COMMAND "EFIS_KORRY_BUTTONS:1:PING:PONG"

// Обработка LED
void setupLedPins();
void updateAllLeds();
void processFirstLedLine();
void processSecondLedLine();

// Обработка Serial
void initSerial();
void doSendHeartbeat();
void sendCommand(String command);

#endif