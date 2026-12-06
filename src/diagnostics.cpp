#include "diagnostics.h"
#include "config.h"
#include <Arduino.h>

void displayStartup(){
    Serial.println("\n========================");
    Serial.println("\tSURVIVR"); 
    Serial.print("\t");
    Serial.println(FIRMWARE_VERSION);
    Serial.println("========================");
    Serial.println("System initialised");
    Serial.print("Navigation: ");
    Serial.println(NAV_STATUS);
    Serial.print("GPS: ");
    Serial.println(GPS_STATUS);
}

void printUptime(unsigned long currentSeconds){
    Serial.print("System uptime: ");
    Serial.print(currentSeconds);
    Serial.println(" seconds");
}