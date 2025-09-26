#include "led_control.h"
#include <Arduino.h>
#include <FS.h>
#include <SPIFFS.h>

#define LED_PIN 2
#define LED_CHANNEL 0
#define LED_FREQ 5000
#define LED_RESOLUTION 8
#define STATE_FILE "/state.txt"

String currentMode = "breathe";
int brightness = 128;

void applyLEDState() {
  if (currentMode == "on") {
    ledcWrite(LED_CHANNEL, brightness);
  } else if (currentMode == "off") {
    ledcWrite(LED_CHANNEL, 0);
  } else if (currentMode == "blink") {
    int val = (millis() % 1000 < 500) ? brightness : 0;
    ledcWrite(LED_CHANNEL, val);
  } else if (currentMode == "breathe") {
    int val = (sin(millis() / 1000.0 * PI) + 1) * (brightness / 2);
    ledcWrite(LED_CHANNEL, val);
  }
}

void initLED() {
  bool pwmOK = ledcSetup(LED_CHANNEL, LED_FREQ, LED_RESOLUTION);
  ledcAttachPin(LED_PIN, LED_CHANNEL);
  Serial.println("[LED] PWM 初始化：" + String(pwmOK ? "成功" : "失败"));

  if (SPIFFS.exists(STATE_FILE)) {
    File file = SPIFFS.open(STATE_FILE, "r");
    if (file) {
      String mode = file.readStringUntil('\n');
      mode.trim();  // 去除换行符
      int duty = file.readStringUntil('\n').toInt();
      currentMode = mode;
      brightness = constrain(duty, 0, 255);
      file.close();
      Serial.println("[LED] 已恢复状态：模式=" + currentMode + "，亮度=" + String(brightness));
    } else {
      Serial.println("[LED] 状态文件打开失败");
    }

  applyLEDState();  // 恢复状态
}

void updateLED() {
  applyLEDState();  // 刷新状态

  // 串口命令处理
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    if (cmd == "on" || cmd == "off" || cmd == "blink" || cmd == "breathe") {
      currentMode = cmd;
      Serial.println("[LED] 模式切换为：" + currentMode);
      applyLEDState();  
      saveState();      // 保存状态
    } else {
      Serial.println("[LED] 无效命令：" + cmd);
    }
  }
}

void saveState() {
  File file = SPIFFS.open(STATE_FILE, "w");
  if (file) {
    file.println(currentMode);
    file.println(brightness);
    file.close();
    Serial.println("[LED] 状态已保存：模式=" + currentMode + "，亮度=" + String(brightness));
  } else {
    Serial.println("[LED] 状态保存失败");
  }
}

void setMode(String mode) {
  currentMode = mode;
  applyLEDState();
  saveState();
}

void setBrightness(int duty) {
  brightness = constrain(duty, 0, 255);
  applyLEDState();
  saveState();
}

String getMode() {
  return currentMode;
}

int getBrightness() {
  return brightness;
}
