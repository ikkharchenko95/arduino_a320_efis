#include "EfisBarometer.h"

static void applyValueChange(int direction);
static void enforcePressureLimits();
static void sendDataToSerial();

static int lastCLKState = 1; 
static unsigned long lastBaroDebounceTime = 0;

void readEncoder() {
  unsigned long currentTime = millis();
  
  // Чистое, мгновенное цифровое чтение изолированных пинов D6 и D7!
  int clkState = digitalRead(CLK_PIN);

  if (clkState != lastCLKState) {
    // Считаем шаг ТОЛЬКО когда CLK упал из 1 в 0 (спадающий фронт)
    if (clkState == 0) {
      if ((currentTime - lastBaroDebounceTime) > BARO_ENCODER_DEBOUNCE_DELAY) {
        
        int dtState = digitalRead(DT_PIN);
        
        // Определяем направление вращения
        int direction = (dtState != clkState) ? 1 : -1;
        
        applyValueChange(direction);
        enforcePressureLimits();
        sendDataToSerial();
        
        isGotCommandFromSerial = true; 
        lastBaroDebounceTime = currentTime;
      }
    }
    lastCLKState = clkState;
  }
}

// Изменение значений давления в зависимости от направления
static void applyValueChange(int direction) {
  if (isInHgMode) {
    pressureInHgX100 += direction;
    // Синхронный пересчет hPa с математическим округлением +0.5
    pressureHpa = (int)((pressureInHgX100 / 100.0) * 33.8639 + 0.5);
  } else {
    pressureHpa += direction;
    // Синхронный пересчет inHg с математическим округлением +0.5
    pressureInHgX100 = (int)((pressureHpa / 33.8639) * 100.0 + 0.5);
  }
}

// Проверка жестких авиационных лимитов Airbus
static void enforcePressureLimits() {
  if (pressureInHgX100 < 2634) {
    pressureInHgX100 = 2634;
  }
  if (pressureInHgX100 > 3204) {
    pressureInHgX100 = 3204;
  }
  
  if (pressureHpa < 892) {
    pressureHpa = 892;
  }
  if (pressureHpa > 1085) {
    pressureHpa = 1085;
  }
}

// Форматирование данных и вывод в Serial-порт
static void sendDataToSerial() {
  Serial.print(COMMAND_PREFIX);
  Serial.print("BARO:");
  
  if (isInHgMode) {
    float inHg = pressureInHgX100 / 100.0;
    Serial.println(inHg, 2); // Строго 2 знака после запятой
  } else {
    Serial.println(pressureHpa);
  }
}
