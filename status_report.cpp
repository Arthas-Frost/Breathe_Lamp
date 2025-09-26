#include "status_report.h"
#include "led_control.h"
#include <WiFi.h>

WebSocketsServer* statusSocket;
unsigned long lastReport = 0;

void initStatus(WebSocketsServer& ws) {
  statusSocket = &ws;
}

void updateStatus() {
  if (millis() - lastReport > 2000) {
    lastReport = millis();
    String json = "{\"evt\":\"status\",\"uptime\":" + String(millis()) +
                  ",\"rssi\":" + String(WiFi.RSSI()) +
                  ",\"mode\":\"" + getMode() +
                  "\",\"brightness\":" + String(getBrightness()) + "}";
    statusSocket->broadcastTXT(json);
  }
}
