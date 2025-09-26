#include <WiFi.h>
#include <SPIFFS.h>
#include <WebSocketsServer.h>
#include <ESPAsyncWebServer.h>

#include "led_control.h"
#include "websocket_handler.h"
#include "status_report.h"

const char* ssid = "ESP32-Lamp";
const char* password = "12345678";

AsyncWebServer server(80);
WebSocketsServer webSocket(81);

void setup() {
  Serial.begin(115200);
  WiFi.softAP(ssid, password);
  SPIFFS.begin(true);

  initLED();
  initWebSocket(webSocket);
  initStatus(webSocket);

  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send(SPIFFS, "/index.html", "text/html");
  });
  server.begin();
}

void loop() {
  webSocket.loop();
  updateLED();
  updateStatus();
  checkConnectionStatus();
}

void checkConnectionStatus() {
  static unsigned long lastCheck = 0;
  static bool disconnected = false;
  static String previousMode = "on";  // 默认恢复模式

  if (millis() - lastCheck > 5000) {  // 每5秒检查一次
    lastCheck = millis();
    int connected = WiFi.softAPgetStationNum();

    if (connected == 0 && !disconnected) {
      previousMode = getMode();       
      setMode("breathe");             
      disconnected = true;
      Serial.println("[掉线检测] 无设备连接，进入呼吸模式");
    } else if (connected > 0 && disconnected) {
      setMode(previousMode);          
      disconnected = false;
      Serial.println("[掉线检测] 有设备连接，恢复模式：" + previousMode);
    }
  }
}
