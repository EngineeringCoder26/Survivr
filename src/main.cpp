#include <Arduino.h>

const char* const NAV_STATUS = "OFFLINE";
const char* const GPS_STATUS = "NOT CONNECTED";

void displayStartup(){
  Serial.println("\n========================");
  Serial.println("\tSURVIVR"); 
  Serial.println("\tV0.0.1"); 
  Serial.println("========================");
  Serial.println("System initialised");
  Serial.print("Navigation: ");
  Serial.println(NAV_STATUS);
  Serial.print("GPS: ");
  Serial.println(GPS_STATUS);
}
void updateUptime(){
  unsigned long currentSeconds = millis() / 1000;
  static unsigned long lastPrintTime = 0;
  static bool firstRun = true;

  if (firstRun || (currentSeconds - lastPrintTime >= 1)){
    firstRun = false; 
    lastPrintTime = currentSeconds;
    Serial.print("System uptime: ");
    Serial.print(currentSeconds);
    Serial.println(" seconds");
  }
}

void setup(){
  Serial.begin(115200);
  displayStartup();
}

void loop(){
  updateUptime();
}
