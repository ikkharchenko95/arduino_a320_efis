#include "SevSeg.h"
SevSeg sevseg;

// Пин для потенциометра
const int potPin = A0; 

int counter = 0;
int currentStateCLK;
int lastStateCLK;

// Переменные для защиты от дребезга кнопки
unsigned long lastButtonPress = 0;

void setup() {
  Serial.begin(9600); 
  byte numDigits = 4;
  byte digitPins[] = {10, 11, 12, 13};
  byte segmentPins[] = {9, 2, 3, 5, 6, 8, 7, 4};

  bool resistorsOnSegments = false;
  byte hardwareConfig = COMMON_ANODE;

  sevseg.begin(hardwareConfig, numDigits, digitPins, segmentPins, resistorsOnSegments);
  sevseg.setBrightness(90);

  // Настраиваем аналоговые пины на вход с подтяжкой
  pinMode(CLK_PIN, INPUT_PULLUP);
  pinMode(DT_PIN, INPUT_PULLUP);
  pinMode(SW_PIN, INPUT_PULLUP);

  // Считываем начальное состояние CLK
  lastStateCLK = digitalRead(CLK_PIN);
}

int getPressure(float percentValue) {
  float minPressure = 892;
  float maxPressure = 1085;

  float temp = (maxPressure - minPressure) * percentValue / (float)100;
  return minPressure + temp;
}

int getPotentiometerPercentValue(int rawValue) {
  int min = 0;
  int max = 1013;
  float temp = (float)rawValue / max;

  return temp * 100;
}

void loop() {
  // Считываем сырое значение (от 0 до 1023)
  int rawValue = analogRead(potPin);
  int percentValue = getPotentiometerPercentValue(rawValue);
  int pressure = getPressure(percentValue);
  
  sevseg.setNumber(pressure);
  sevseg.refreshDisplay();
}
