#include "i2c.h"
#include <Arduino.h>
#include <Wire.h>
#include "config.h"

bool initI2C(){
    if (Wire.begin(SDA_PIN, SCL_PIN)) {
        Serial.println("I2C initialised successfully.");
        return true;
    } 
    else {
        Serial.println("ERROR: I2C initialisation failed.");
        return false;
    }
}
void scanI2C(){
  int deviceCount = 0;
  int errorCount = 0;
  Serial.println("Scanning I2C bus...");

  for (int address = 0x08; address <= 0x77; address++){
    Wire.beginTransmission(address);
    uint8_t error = Wire.endTransmission();

    if (error == 0){
      Serial.print("I2C device found at 0x");
      Serial.println(address, HEX);
      deviceCount++;
    }
    else if (error != 2) {
    Serial.print("I2C error at address 0x");
    Serial.print(address, HEX);
    Serial.print(": Error code ");
    Serial.println(error);
    errorCount++;
    }
  }
  Serial.print("Total devices found: ");
  Serial.println(deviceCount);
  Serial.print("Communication errors: ");
  Serial.println(errorCount);
  if (deviceCount == 0 && errorCount == 0){
    Serial.println("WARNING: No I2C devices detected");
  } 
  else if(errorCount > 0){
    Serial.println("WARNING: I2C Communication errors detected");
  }
  else{
    Serial.println("Scan complete.");  
  }
}