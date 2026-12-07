#include "diagnostics.h"
#include "config.h"
#include <Arduino.h>
#include <cmath>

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

void printNavigation(
    const NavigationInput& input,
    const NavigationOutput& output
){
    Serial.println("\n[NAVIGATION - SIM MODE]");
    Serial.print("Latitude: ");
    Serial.println(input.currentPosition.latitude, 6);
    Serial.print("Longitude: ");
    Serial.println(input.currentPosition.longitude, 6);
    Serial.print("Distance: ");
    Serial.print(output.distance, 2);
    Serial.println(" m");
    Serial.print("Heading: ");
    Serial.print(input.heading, 2);
    Serial.println(" deg");

    Serial.print("Bearing: ");
    if (std::isnan(output.bearing)){
        Serial.println("N/A");
    }
    else{
        Serial.print(output.bearing, 2);
        Serial.println(" deg");
    }

    Serial.print("Heading error: ");
    if (std::isnan(output.headingError)){
        Serial.println("N/A");
    }
    else{
        Serial.print(output.headingError, 2);
        Serial.println(" deg");
    }

    Serial.print("Arrived: ");    
    Serial.println(output.arrived ? "YES" :  "NO"); 
}