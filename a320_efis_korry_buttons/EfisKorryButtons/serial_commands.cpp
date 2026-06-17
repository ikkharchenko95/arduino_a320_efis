#include "EfisKorryButtons.h"

unsigned long previousHeartbeatSentAt = 0; 
const long heartbeatInterval = 1000;

void initSerial() {
  Serial.begin(115200);
}

void doSendHeartbeat() {
   unsigned long currentMillis = millis();

  if (currentMillis - previousHeartbeatSentAt >= heartbeatInterval) {
    previousHeartbeatSentAt = currentMillis;
    Serial.println(PING_COMMAND);
  }
}

void sendCommand(String command) {
  Serial.print(COMMAND_PREFIX);
  Serial.println(command);
}