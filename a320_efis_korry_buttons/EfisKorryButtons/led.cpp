#include "EfisKorryButtons.h"

// --- Текущие состояния режимов (false = выкл, true = вкл) ---
bool stateFD   = false; 
bool stateLS   = false;
bool stateCSTR = false; 
bool stateWPT  = false; 
bool stateVOR  = false;
bool stateNDB  = false; 
bool stateARPT = false;

// --- Флаги блокировки (true = можно нажимать, false = ждем отпускания до 1023) ---
bool readyForA0 = true;
bool readyForA1 = true;

// --- Переменные фильтрации дребезга ---
int lastBtnA0 = 0; 
int lastBtnA1 = 0;
unsigned long debounceA0 = 0;
unsigned long debounceA1 = 0;
const unsigned long debounceDelay = 60; 

void setupLedPins() {
  pinMode(LED_FD, OUTPUT);   
  pinMode(LED_LS, OUTPUT);
  pinMode(LED_CSTR, OUTPUT); 
  pinMode(LED_WPT, OUTPUT);  
  pinMode(LED_VOR, OUTPUT);  
  pinMode(LED_NDB, OUTPUT); 
  pinMode(LED_ARPT, OUTPUT);
}

void processFirstLedLine() {
  // =======================================================================
  // 1. ОБРАБОТКА ЛИНИИ А0 (FD и LS)
  // =======================================================================
  int valA0 = analogRead(LINE_1);
  int curBtnA0 = 0;

  // Если линия вернулась к покою (около 1023), снимаем блокировку кнопки
  if (valA0 > 980) {
    readyForA0 = true;
  }

  // Строгие безопасные диапазоны
  if (valA0 >= 0 && valA0 <= 80)        curBtnA0 = 2; // LS
  else if (valA0 >= 350 && valA0 <= 500) curBtnA0 = 21; // FD

  if (curBtnA0 != lastBtnA0) {
    // Нажатие засчитывается только если разрешено (readyForA0 == true)
    if (curBtnA0 != 0 && readyForA0 && (millis() - debounceA0) > debounceDelay) {
      
      if (curBtnA0 == 1) stateFD = !stateFD;
      if (curBtnA0 == 2) stateLS = !stateLS;
      updateAllLeds();
      
      readyForA0 = false; // Блокируем линию, пока кнопку не отпустят полностью
      debounceA0 = millis();
    }
    if (curBtnA0 == 0) debounceA0 = millis();
  }
  lastBtnA0 = curBtnA0;
}

void processSecondLedLine() {
  // =======================================================================
  // 2. ОБРАБОТКА ЛИНИИ А1 (CSTR, WPT, VOR, NDB, ARPT)
  // =======================================================================
  int valA1 = analogRead(LINE_2);
  int curBtnA1 = 0;

  // Если линия вернулась к покою (около 1023), снимаем блокировку кнопки
  if (valA1 > 980) {
    readyForA1 = true;
  }

  // Распределение диапазонов по логике КВС (безопасный верх для ARPT — 480)
  if (valA1 >= 0 && valA1 <= 28)        curBtnA1 = 1; // 1: CSTR (0 - 12)
  else if (valA1 >= 35 && valA1 <= 65)  curBtnA1 = 2; // 2: WPT  (46 - 47)
  else if (valA1 >= 80 && valA1 <= 120) curBtnA1 = 3; // 3: VOR  (95 - 96)
  else if (valA1 >= 150 && valA1 <= 230) curBtnA1 = 4; // 4: NDB  (187 - 189)
  else if (valA1 >= 350 && valA1 <= 480) curBtnA1 = 5; // 5: ARPT (420 - 423)

  if (curBtnA1 != lastBtnA1) {
    // Нажатие засчитывается только если разрешено (readyForA1 == true)
    if (curBtnA1 != 0 && readyForA1 && (millis() - debounceA1) > debounceDelay) {
      
      delay(10); // Фильтр смазанного нажатия для 1 и 2 кнопок
      int verifyVal = analogRead(LINE_2);
      int verifyBtn = 0;
      if (verifyVal >= 0 && verifyVal <= 28)       verifyBtn = 1;
      else if (verifyVal >= 35 && verifyVal <= 65) verifyBtn = 2;
      
      if ((curBtnA1 == 1 || curBtnA1 == 2) && verifyBtn != curBtnA1) {
        // Игнорируем дребезг
      } else {
        switch (curBtnA1) {
          case 1: stateCSTR = !stateCSTR; break;
          case 2: stateWPT  = !stateWPT;  break;
          case 3: stateVOR  = !stateVOR;  break;
          case 4: stateNDB  = !stateNDB;  break;
          case 5: stateARPT = !stateARPT; break;
        }
        updateAllLeds();
        readyForA1 = false; // Блокируем линию до полного отжатия кнопки
      }
      debounceA1 = millis();
    }
    if (curBtnA1 == 0) debounceA1 = millis();
  }
  lastBtnA1 = curBtnA1;
}

void updateAllLeds() {
  digitalWrite(LED_FD,   stateFD   ? HIGH : LOW);
  digitalWrite(LED_LS,   stateLS   ? HIGH : LOW);
  digitalWrite(LED_CSTR, stateCSTR ? HIGH : LOW);
  digitalWrite(LED_WPT,  stateWPT  ? HIGH : LOW);
  digitalWrite(LED_VOR,  stateVOR  ? LOW : HIGH); // Внимание: инверсия для VOR, если диод горит наоборот, поменяй обратно местами LOW и HIGH
  digitalWrite(LED_VOR,  stateVOR  ? HIGH : LOW);
  digitalWrite(LED_NDB,  stateNDB  ? HIGH : LOW);
  digitalWrite(LED_ARPT, stateARPT ? HIGH : LOW);
}

