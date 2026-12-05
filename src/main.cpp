#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <cstring>

constexpr uint8_t SDA_PIN = 8;
constexpr uint8_t SCL_PIN = 9;
constexpr uint8_t SCREEN_WIDTH = 128;
constexpr uint8_t SCREEN_HEIGHT = 64;
constexpr uint8_t OLED_ADDRESS = 0x3C;
constexpr char FIRMWARE_VERSION[] = "V0.0.2";

Adafruit_SSD1306 display(
    SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1
);
bool oledReady = false;

const char* const NAV_STATUS = "OFFLINE";
const char* const GPS_STATUS = "NOT CONNECTED";
const char* const SYSTEM_STATUS = "ONLINE";

// Function prototypes
void renderDisplay(unsigned long currentSeconds);
void displayStartup();
void updateUptime();
void scanI2C();
void initOLED();
void centerText(const char* text, uint8_t textSize, int16_t y);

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

    renderDisplay(currentSeconds);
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
void initOLED() {
    oledReady = false;

    // Check whether the OLED responds
    Wire.beginTransmission(OLED_ADDRESS);

    if (Wire.endTransmission() != 0) {
        Serial.println("ERROR: OLED not detected.");
        return;
    }

    // Initialise the display driver
    if (!display.begin(SSD1306_SWITCHCAPVCC,
                       OLED_ADDRESS, false, false)) {
        Serial.println("ERROR: OLED driver initialisation failed.");
        return;
    }

    display.setTextColor(SSD1306_WHITE);
    oledReady = true;

    Serial.println("OLED initialised successfully.");
}
void centerText(const char* text, uint8_t textSize, int16_t y) {
  int length = strlen(text);
  int textWidth = (6 * length * textSize) - textSize;

  int16_t pos_x = max(0, (SCREEN_WIDTH - textWidth) / 2);

  display.setTextSize(textSize);
  display.setCursor(pos_x, y);
  display.print(text);
}

void renderDisplay(unsigned long currentSeconds){
  if (!oledReady) {
    return;
  }

  display.clearDisplay();
  centerText("SURVIVR", 2, 0);
  centerText(FIRMWARE_VERSION, 1, 16);
  display.drawLine(0, 25, SCREEN_WIDTH, 25, SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(2, 27);
  display.print("SYSTEM: ");
  display.println(SYSTEM_STATUS);
  display.setCursor(2, 35);
  display.print("NAV: ");
  display.println(NAV_STATUS);
  display.setCursor(2, 43);
  display.print("GPS: ");
  display.println(GPS_STATUS);
  display.setCursor(2, 57);
  display.print("UPTIME: ");
  display.print(currentSeconds);
  display.println("s");
  display.display();
}


void setup(){
  Serial.begin(115200);
  displayStartup();
  if (Wire.begin(SDA_PIN, SCL_PIN)) {
    Serial.println("I2C initialised successfully.");
    scanI2C();
    initOLED();
  } 
  else {
    Serial.println("ERROR: I2C initialisation failed.");
  }
}

void loop(){
  updateUptime();
}
