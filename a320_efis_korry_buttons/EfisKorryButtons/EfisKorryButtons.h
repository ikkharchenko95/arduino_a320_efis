#ifndef EFIS_KORRY_BUTTONS_H
#define EFIS_KORRY_BUTTONS_H

#include <Arduino.h>

#define LINE_2 A1

#define BUTTON_FD A5
#define BUTTON_LS A4
#define BUTTON_CSTR 11
#define BUTTON_WPT A1
#define BUTTON_VOR A0
#define BUTTON_NDB 12
#define BUTTON_ARPT 13

#define LED_FD 3
#define LED_LS 4
#define LED_CSTR 5
#define LED_WPT 6
#define LED_VOR 7
#define LED_NDB 8
#define LED_ARPT 9

#define COMMAND_PREFIX "EFIS_KORRY_BUTTONS:1:"
#define PING_COMMAND "EFIS_KORRY_BUTTONS:1:PING:PONG"

struct DigitalButton {
  const uint8_t pin;          // Номер пина (например, BUTTON_FD или цифровой пин 1, 2, 3...)
  const uint8_t ledPin;       // Номер пина для зелёного светодиода
  int lastState;              // Предыдущее состояние пина
  bool stateTarget;           // Ссылка на флаг режима (stateFD, stateCSTR и т.д.)
  const char *name;           // Наименование кнопки
  unsigned long lastDebounce; // Индивидуальный таймер для этой кнопки
};

// Обработка LED
void setupPins();
void updateAllLeds();
bool checkButton(DigitalButton &btn);
void processAllButtons();
void updateLed(uint8_t ledPin, bool lastPinState);
void updateAllLeds();

// Обработка Serial
void initSerial();
void doSendHeartbeat();
void sendCommand(String command);

#endif