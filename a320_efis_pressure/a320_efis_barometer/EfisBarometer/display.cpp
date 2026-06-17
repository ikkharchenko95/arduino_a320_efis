#include "EfisBarometer.h"

// Массив сегментов для слова "Std " (S, t, d, пробел)
const uint8_t SEG_STD[] = {
  SEG_A | SEG_C | SEG_D | SEG_F | SEG_G, // S
  SEG_D | SEG_E | SEG_F | SEG_G,         // t
  SEG_B | SEG_C | SEG_D | SEG_E | SEG_G, // d
  0x00                                   // Пробел
};

TM1637Display display(CLK_DISPLAY_PIN, DIO_DISPLAY_PIN);

void initDisplay() {
  display.setBrightness(0x0f); 
}

void updateDisplay() {
  outputBarometricValueToDisplay();
  lastDisplayUpdate = millis();
}

void updateDisplayPeriodically() {
  if (millis() - lastDisplayUpdate >= 10) {
    outputBarometricValueToDisplay();
    lastDisplayUpdate = millis();
  }
}

void outputBarometricValueToDisplay() {
  if (isStdModeActive) {
    display.setSegments(SEG_STD); // Выводим "Std "
  } else if (isInHgMode) {
    // Выводим inHg с точкой (например, 29.92)
    display.showNumberDec(pressureInHgX100);
  } else {
    // Выводим hPa (целое число, например 1013)
    display.showNumberDec(pressureHpa);
  }
}
