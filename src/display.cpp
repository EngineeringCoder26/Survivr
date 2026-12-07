#include "display.h"
#include "config.h"
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <cstring>

static Adafruit_SSD1306 display(
    SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1
);
static bool oledReady = false;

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

static void centerText(const char* text, uint8_t textSize, int16_t y) {
  int length = strlen(text);
  int textWidth = (6 * length * textSize) - textSize;

  int16_t pos_x = max(0, (SCREEN_WIDTH - textWidth) / 2);

  display.setTextSize(textSize);
  display.setCursor(pos_x, y);
  display.print(text);
}

void renderDisplay(
  unsigned long currentSeconds,
  const NavigationSnapshot& snapshot){
  if (!oledReady) {
    return;
  }

  display.clearDisplay();
  centerText("SURVIVR", 2, 0);
  centerText(FIRMWARE_VERSION, 1, 16);
  display.drawLine(0, 25, SCREEN_WIDTH - 1, 25, SSD1306_WHITE);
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