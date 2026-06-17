#include <Arduino.h>
#include <TM1637Display.h>

// Контакты подключения дисплея (TM1637)
#define CLK 2
#define DIO 3

TM1637Display display(CLK, DIO);

#define CLK_PIN A0
#define DT_PIN  A1
#define SW_PIN  A2

#define STD_BUTTON_PIN A5     // Пин подключения стандартной кнопки
#define STD_BUTTON_DEBOUNCE_TIME 50  // Время антидребезга в мс

unsigned long lastStdDebounceTime = 0;
bool lastStdReading = HIGH;
bool stdButtonState = HIGH;

bool isStdModeActive = false; 

const int PRESSURE_MIN2 = 892 * 2;
const int PRESSURE_MAX2 = 1085 * 2;
const int PRESSURE_START2 = 1013 * 2; 

volatile int pressure2 = PRESSURE_START2;
volatile bool encoderChanged = false; // Флаг того, что энкодер крутили
unsigned long lastEncoderTime = 0;    // Таймер для отложенного обновления экрана
unsigned long lastButtonPress = 0;    // Переменная времени нажатия кнопки энкодера

// Возвращаем обратно массив сегментов для слова "Std " (S, t, d, пробел)
const uint8_t SEG_STD[] = {
  SEG_A | SEG_C | SEG_D | SEG_F | SEG_G, // S
  SEG_D | SEG_E | SEG_F | SEG_G,         // t
  SEG_B | SEG_C | SEG_D | SEG_E | SEG_G, // d
  0x00                                   // Пробел
};

// Обработчик прерывания для пинов A0-A5 (PCINT1)
ISR(PCINT1_vect) {
  static uint8_t lastValidState = 0;
  
  // Читаем состояние пинов A0 (CLK) и A1 (DT) напрямую из регистра для скорости
  uint8_t currentState = PINC & 0x03; // Маска для битов 0 и 1 (пины A0 и A1)
  
  if (!isStdModeActive && currentState != lastValidState) {
    // Логика обработки полношагового энкодера
    if ((lastValidState == 0x00 && currentState == 0x01) || 
        (lastValidState == 0x03 && currentState == 0x02)) {
      if (pressure2 < PRESSURE_MAX2) pressure2 += 1;
      encoderChanged = true;
    } 
    else if ((lastValidState == 0x00 && currentState == 0x02) || 
             (lastValidState == 0x03 && currentState == 0x01)) {
      if (pressure2 > PRESSURE_MIN2) pressure2 -= 1;
      encoderChanged = true;
    }
    lastValidState = currentState;
  }
}

void setup() {
  Serial.begin(9600);

  display.setBrightness(0x0f); 

  pinMode(CLK_PIN, INPUT_PULLUP);
  pinMode(DT_PIN, INPUT_PULLUP);
  pinMode(SW_PIN, INPUT_PULLUP);
  pinMode(STD_BUTTON_PIN, INPUT);

  // Настройка прерываний Pin Change Interrupt для пинов A0 и A1
  PCICR |= (1 << PCIE1);    // Включаем прерывания для порта C (пины A0-A5)
  PCMSK1 |= (1 << PCINT8) | (1 << PCINT9); // Разрешаем прерывания конкретно для A0 и A1

  lastStdReading = readStdButtonPhysicalState();
  stdButtonState = lastStdReading;

  updateDisplay();
}

void loop() {
  onEncoderStateChanged();

  // Обработка кнопки
  bool currentStdReading = readStdButtonPhysicalState();
  if (debounceStdButton(currentStdReading)) {
    handleStdButtonStateChange();
  }

  // Обновляем дисплей ТОЛЬКО если вращение прекратилось (пауза более 30 мс)
  if (encoderChanged && (millis() - lastEncoderTime > 30)) {
    encoderChanged = false;
    Serial.print("EFIS:1:BARO:");
    Serial.println(pressure2 / 2.0);
    updateDisplay();
  }
  
  // Фиксируем время последнего движения, пока энкодер активен
  if (encoderChanged && (millis() - lastEncoderTime <= 30)) {
    lastEncoderTime = millis();
  }
}

void updateDisplay() {
  if (isStdModeActive) {
    display.setSegments(SEG_STD); // Снова выводим "Std "
  } else {
    display.showNumberDec(pressure2 / 2); 
  }
}

void onEncoderStateChanged() {
  if (digitalRead(SW_PIN) == LOW) {
    if (millis() - lastButtonPress > 200) {
      lastButtonPress = millis();
    }
  }
}

bool readStdButtonPhysicalState() {
  int analogValue = analogRead(STD_BUTTON_PIN);
  return (analogValue < 200) ? LOW : HIGH; 
}

bool debounceStdButton(bool currentStdReading) {
  if (currentStdReading != lastStdReading) {
    lastStdDebounceTime = millis();
  }
  
  lastStdReading = currentStdReading;

  if ((millis() - lastStdDebounceTime) > STD_BUTTON_DEBOUNCE_TIME) {
    if (currentStdReading != stdButtonState) {
      stdButtonState = currentStdReading;
      return true; 
    }
  }
  return false;
}

void handleStdButtonStateChange() {
  if (stdButtonState == LOW) {
    isStdModeActive = !isStdModeActive; 

    if (isStdModeActive) {
      Serial.println("EFIS:1:PULL_STD:ON");
    } else {
      pressure2 = PRESSURE_START2; 
      Serial.println("EFIS:1:PULL_STD:OFF");
    }
    
    updateDisplay(); 
  }
}
