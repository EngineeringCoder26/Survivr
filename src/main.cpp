#include <Arduino.h>
#include "i2c.h"
#include "display.h"
#include "diagnostics.h"

static void updateUptime(){
  unsigned long currentSeconds = millis() / 1000;
  static unsigned long lastPrintTime = 0;
  static bool firstRun = true;

  if (firstRun || (currentSeconds - lastPrintTime >= 1)){
    firstRun = false; 
    lastPrintTime = currentSeconds;
    printUptime(currentSeconds);

    renderDisplay(currentSeconds);
  }
}

void setup(){
  Serial.begin(115200);
  displayStartup();

  if (initI2C()){
    scanI2C();
    initOLED();
  }
}

void loop(){
  updateUptime();
}
