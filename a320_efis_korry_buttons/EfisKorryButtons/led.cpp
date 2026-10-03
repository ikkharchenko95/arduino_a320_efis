#include "EfisKorryButtons.h"

constexpr unsigned long debounceDelay = 500;

DigitalButton buttons[] = {
  {BUTTON_FD,   LED_FD,   LOW, false,   "FD",   0},
  {BUTTON_LS,   LED_LS,   LOW, false,   "LS",   0},
  {BUTTON_CSTR, LED_CSTR, LOW, false,   "CSTR", 0},
  {BUTTON_WPT,  LED_WPT,  LOW, false,   "WPT",  0},
  {BUTTON_VOR,  LED_VOR,  LOW, false,   "VOR",  0},
  {BUTTON_NDB,  LED_NDB,  LOW, false,   "NDB",  0},
  {BUTTON_ARPT, LED_ARPT, LOW, false,   "ARPT", 0}
};

constexpr uint8_t TOTAL_BUTTONS = sizeof(buttons) / sizeof(buttons[0]);

void setupPins() {
  pinMode(LED_FD, OUTPUT);
  pinMode(LED_LS, OUTPUT);
  pinMode(LED_CSTR, OUTPUT);
  pinMode(LED_WPT, OUTPUT);
  pinMode(LED_VOR, OUTPUT);
  pinMode(LED_NDB, OUTPUT);
  pinMode(LED_ARPT, OUTPUT);

  for (uint8_t i = 0; i < TOTAL_BUTTONS; i++) {
    pinMode(buttons[i].pin, INPUT_PULLUP);
  }
}

void updateAllLeds() {
  for (int i = 0; i < TOTAL_BUTTONS; i++) {
    updateLed(buttons[i].ledPin, buttons[i].stateTarget);
  }
}

void updateLed(uint8_t ledPin, bool lastPinState) {
  digitalWrite(ledPin, lastPinState ? HIGH : LOW);
}

bool checkButton(DigitalButton &btn) {
  int reading = digitalRead(btn.pin);
  bool stateChanged = false;

  // зафиксирован момент нажатия 
  // Если зафиксирован момент отжатия после нажатия (кнопка прижалась к земле: из HIGH в LOW)
  // 
  if ((reading == LOW && btn.lastState == HIGH) && ((millis() - btn.lastDebounce) > debounceDelay)) {
    const char *buttonState = btn.stateTarget ? "ON" : "OFF";

    Serial.print(" DEBUG: button name = ");
    Serial.print(btn.name);
    Serial.print(", digital read result = ");
    Serial.print(reading);
    Serial.print(", last state = ");
    Serial.print(btn.lastState == HIGH ? "HIGH" : "LOW"); 
    Serial.print("\r\n");

    btn.stateTarget = !btn.stateTarget; // Инвертируем связанный флаг (например, stateCSTR)
    btn.lastDebounce = millis();
    stateChanged = true;
  }

  if ((reading == HIGH && btn.lastState == LOW) && ((millis() - btn.lastDebounce) > debounceDelay)) {
    const char *buttonState = btn.stateTarget ? "ON" : "OFF";
    
    Serial.print(" DEBUG: button name = ");
    Serial.print(btn.name);
    Serial.print(", digital read result = ");
    Serial.print(reading);
    Serial.print(", last state = ");
    Serial.print(btn.lastState == HIGH ? "HIGH" : "LOW"); 
    Serial.print("\r\n");
  }

  btn.lastState = reading;
  return stateChanged;
}

void processAllButtons() {
  for (uint8_t i = 0; i < TOTAL_BUTTONS; i++) {
    if (checkButton(buttons[i])) {      
      updateLed(buttons[i].ledPin, buttons[i].stateTarget);

      char messageBuffer[128];
      const char *buttonState = buttons[i].stateTarget ? "ON" : "OFF";
      
      snprintf(messageBuffer, sizeof(messageBuffer), "%s:%s\n", buttons[i].name, buttonState);
      sendCommand(messageBuffer);
    }
  }
}
