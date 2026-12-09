#include <Arduino.h>
#include "i2c.h"
#include "display.h"
#include "diagnostics.h"
#include "simulation.h"
#include "navigation_state.h"
#include "config.h"


static constexpr Coordinate DESTINATION = {0.0, 0.00100};
static NavigationSnapshot latestNavigation{};
static bool displayDirty = true;

static void updateDisplay(){
  if (displayDirty){
    unsigned long currentSeconds = millis() / 1000;
    renderDisplay(currentSeconds, latestNavigation);
    displayDirty = false;
  }
}


static void updateUptime(){
  unsigned long currentSeconds = millis() / 1000;
  static unsigned long lastPrintTime = 0;
  static bool firstRun = true;

  if (firstRun || (currentSeconds - lastPrintTime >= 1)){
    firstRun = false; 
    lastPrintTime = currentSeconds;
    printUptime(currentSeconds);

    displayDirty = true;
  }
}

static void updateNavigation(){
  unsigned long currentTime = millis();

  static unsigned long lastUpdateTime = 0;
  static bool firstRun = true;

  if (firstRun || (currentTime - lastUpdateTime >= NAV_UPDATE_INTERVAL_MS)){
    firstRun = false;
    lastUpdateTime = currentTime;

    SensorFrame frame = getSimulationFrame();

    NavigationInput input = {
      frame.position,
      DESTINATION,
      frame.heading
    };

    NavigationOutput output = processNavigation(input);
    latestNavigation = {input, output, true};
    displayDirty = true;
    printNavigation(input, output);
    advanceSimulation();
  } 
}

void setup(){
  Serial.begin(115200);
  displayStartup();

  if (initI2C()){
    scanI2C();
    initOLED();
  }

  resetSimulation();
}

void loop(){
  updateNavigation();
  updateUptime();
  updateDisplay();
}
