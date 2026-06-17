#ifndef BAROMETER_H
#define BAROMETER_H

#include <TM1637Display.h>
#include <Arduino.h>

// Пины
#define CLK_DISPLAY_PIN 2
#define DIO_DISPLAY_PIN 3

#define CLK_PIN 7
#define DT_PIN 6
#define SW_PIN 5

#define BARO_TYPE_BUTTON_DEBOUNCE_TIME 15
#define BARO_TYPE_BUTTON_PIN 4

#define STD_BUTTON_PIN 5
#define STD_BUTTON_DEBOUNCE_TIME 50

// Кастомные значения
#define BARO_ENCODER_DEBOUNCE_DELAY 15
#define COMMAND_PREFIX "EFIS_BARO_CHANGE:1:"
#define PING_COMMAND "EFIS_BARO_CHANGE:1:PING:PONG"

// Глобальные переменные (объявление)
extern bool isInHgMode;
extern bool isStdModeActive;
extern int pressureHpa;
extern int pressureInHgX100;
extern bool isGotCommandFromSerial;
extern unsigned long lastDisplayUpdate;
extern bool lastBaroTypeReading;
extern bool baroTypeButtonState;
extern unsigned long lastBaroTypeDebounceTime;
extern TM1637Display display;

// Инициализация
void initSerial();
void initDisplay();
void initPins();
void initPressure();

// Обработка Serial
void processSerialCommands();
void parseCommand(String command);
void doSendHeartbeat();

// Энкодер
void readEncoder();

// Кнопки
void processStdButton();
bool readStdButtonPhysicalState();
bool debounceStdButton(bool currentStdReading);
void handleStdButtonStateChange();
void processBaroTypeButton();
bool readBaroTypeButtonPhysicalState();
bool debounceBaroTypeButton(bool currentBaroTypeReading);
void handleBaroTypeButtonStateChange();

// Дисплей
void updateDisplay();
void updateDisplayPeriodically();
void outputBarometricValueToDisplay();

#endif
