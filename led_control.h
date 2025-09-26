#ifndef LED_CONTROL_H
#define LED_CONTROL_H

#include <Arduino.h>

void initLED();
void updateLED();
void setMode(String mode);
void setBrightness(int duty);
String getMode();
int getBrightness();
void saveState();          
void applyLEDState(); 

#endif
