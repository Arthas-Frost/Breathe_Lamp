#include "websocket_handler.h"
#include "led_control.h"

#include <ArduinoJson.h>

WebSocketsServer* socketPtr;

void initWebSocket(WebSocketsServer& ws) {
  socketPtr = &ws;
  ws.begin();
  ws.onEvent([](uint8_t num, WStype_t type, uint8_t * payload, size_t length) {
    if (type == WStype_TEXT) {
      handleWebSocketMessage(String((char*)payload));
    }
  });
}

void handleWebSocketMessage(String msg) {
  StaticJsonDocument<256> doc;
  DeserializationError error = deserializeJson(doc, msg);
  if (error) {
    Serial.println("JSON解析失败");
    return;
  }

  String cmd = doc["cmd"];
  if (cmd == "set_mode") {
    String mode = doc["mode"];
    setMode(mode);
  } else if (cmd == "set_brightness") {
    int duty = doc["duty"];
    setBrightness(duty);
  }
}
