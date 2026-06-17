#include "EfisBarometer.h"

String serialInputString = "";

unsigned long previousHeartbeatSentAt = 0; 
const long heartbeatInterval = 1000;

void initSerial() {
  Serial.begin(115200);
}

void processSerialCommands() {
  while (Serial.available() > 0) {
    char inChar = (char)Serial.read();
    
    if (inChar == '\n' || inChar == '\r') {
      if (serialInputString.length() > 0) {
        serialInputString.trim();
        parseCommand(serialInputString);
        serialInputString = "";
      }
    } else {
      serialInputString += inChar;
    }
  }
}

void parseCommand(String command) {
  int index = command.indexOf(COMMAND_PREFIX);
  if (index != -1) {
    command.remove(index, strlen(COMMAND_PREFIX));
  }

  if (command == "PULL_STD:ON") {
    isStdModeActive = true;
    pressureHpa = 1013;
    pressureInHgX100 = 2992;
    isGotCommandFromSerial = true;
  } else if (command == "PULL_STD:OFF") {
    isStdModeActive = false;
    pressureHpa = 1013;
    pressureInHgX100 = 2992;
    isGotCommandFromSerial = true;
  } else if (command.startsWith("BARO_TYPE:")) {
    String valueStr = command.substring(10);
    if (valueStr == "IN_HG") {
      isInHgMode = true;
    } else if (valueStr == "HPA") {
      isInHgMode = false;
    }
    isGotCommandFromSerial = true;
  } else if (command.startsWith("BARO:")) {
    String valueStr = command.substring(5);
    
    if (valueStr.indexOf('.') >= 0) {
      // inHg формат (например, 29.92)
      float inHgValue = valueStr.toFloat();
      pressureInHgX100 = (int)(inHgValue * 100 + 0.5);
      pressureHpa = (int)(pressureInHgX100 / 100.0 * 33.8639 + 0.5);
      isInHgMode = true;
    } else {
      // hPa формат (например, 1013)
      pressureHpa = valueStr.toInt();
      pressureInHgX100 = (int)(pressureHpa / 33.8639 * 100 + 0.5);
      isInHgMode = false;
    }
    
    // Ограничения
    if (pressureInHgX100 < 2300) pressureInHgX100 = 2300;
    if (pressureInHgX100 > 3248) pressureInHgX100 = 3248;
    if (pressureHpa < 779) pressureHpa = 779;
    if (pressureHpa > 1100) pressureHpa = 1100;

    isGotCommandFromSerial = true;
    isStdModeActive = false;
  }
}

void doSendHeartbeat() {
   unsigned long currentMillis = millis();

  if (currentMillis - previousHeartbeatSentAt >= heartbeatInterval) {
    previousHeartbeatSentAt = currentMillis;
    Serial.println(PING_COMMAND);
  }
}
