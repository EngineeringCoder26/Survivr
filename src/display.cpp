#include "display.h"
#include "config.h"
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <cstring>
#include <cmath>
#include <cstddef>

struct Point2D{
  double x;
  double y;
};

struct PixelPoint{
  int16_t x;
  int16_t y;
};

static constexpr Point2D ARROW_VERTICES[] = {
    { 0, 10},
    { 6,  2},
    { 2,  2},
    { 2, -8},
    {-2, -8},
    {-2,  2},
    {-6,  2}
};

constexpr std::size_t ARROW_VERTEX_COUNT =
  sizeof(ARROW_VERTICES) / sizeof(ARROW_VERTICES[0]);
constexpr int16_t ARROW_CENTER_X = 102;
constexpr int16_t ARROW_CENTER_Y = 28;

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

static void renderTurnInstruction(double headingError){
  display.setTextSize(1);
  display.setCursor(78, 46);

  if (std::isnan(headingError)){
    display.print("N/A");
  }
  else if (std::abs(headingError) <= STRAIGHT_THRESHOLD_DEG){
    display.print("STRAIGHT");
  }
  else if (headingError > 0 ){
    display.print("R ");
    display.print(headingError, 0);
  }
  else{
    display.print("L ");
    display.print(std::abs(headingError), 0);
  }
}

static PixelPoint transformPoint(
    const Point2D& point,
    double cosTheta,
    double sinTheta,
    int16_t centerX,
    int16_t centerY
){
    double transformedX = centerX + (point.x * cosTheta) + (point.y * sinTheta);
    double transformedY = centerY + (point.x * sinTheta) - (point.y * cosTheta);

    int16_t pixelX = static_cast<int16_t>(std::round(transformedX));
    int16_t pixelY = static_cast<int16_t>(std::round(transformedY));

    return {pixelX, pixelY};
}

static void renderDirectionArrow(double headingError){
  if (!std::isfinite(headingError)){
    return;
  }
  double theta = degreesToRadians(headingError);

  double cosTheta = std::cos(theta);
  double sinTheta = std::sin(theta);

  PixelPoint pixels[ARROW_VERTEX_COUNT];

  for (std::size_t i = 0; i < ARROW_VERTEX_COUNT; i++){
    pixels[i] = transformPoint(
    ARROW_VERTICES[i],
    cosTheta, sinTheta,
    ARROW_CENTER_X, ARROW_CENTER_Y);
  }

  display.fillTriangle( //Arrowhead
  pixels[0].x, pixels[0].y,
  pixels[1].x, pixels[1].y,
  pixels[6].x, pixels[6].y,
  SSD1306_WHITE
  );

  display.fillTriangle( //Shaft Triangle 1
  pixels[2].x, pixels[2].y,
  pixels[3].x, pixels[3].y,
  pixels[4].x, pixels[4].y,
  SSD1306_WHITE
  );

  display.fillTriangle( //Shaft Triangle 2
  pixels[2].x, pixels[2].y,
  pixels[4].x, pixels[4].y,
  pixels[5].x, pixels[5].y,
  SSD1306_WHITE
  );
}

static void renderNavigationScreen(
  const NavigationSnapshot& snapshot
){
    display.setTextSize(1);
    display.setCursor(2, 13);
    display.print("TARGET: BASE");

    display.setTextSize(2);
    display.setCursor(2, 22);
    display.print(snapshot.output.distance, 1);
    display.print("m");

    display.setTextSize(1);
    display.setCursor(2, 38);
    display.print("BRG: ");
    if (std::isnan(snapshot.output.bearing)){
      display.print("N/A");
    }
    else{
      display.print(snapshot.output.bearing, 0);
    }

    display.setCursor(2, 46);
    display.print("HDG: ");
    display.print(snapshot.input.heading, 0);

    renderDirectionArrow(snapshot.output.headingError);
    renderTurnInstruction(snapshot.output.headingError);
}

static void renderArrivalScreen(const NavigationSnapshot& snapshot){
    centerText("TARGET: BASE", 1, 13);

    // Checkmark
    display.drawLine(10, 30, 14, 33, SSD1306_WHITE);
    display.drawLine(14, 33, 21, 26, SSD1306_WHITE);

    // Arrived Text
    display.setTextSize(2);
    display.setCursor(28, 23);
    display.print("ARRIVED");

    // Distance Text
    display.setTextSize(1);
    display.setCursor(22, 43);
    display.print("DISTANCE: ");
    display.print(snapshot.output.distance, 1);
    display.print("m");
}

void renderDisplay(
  unsigned long currentSeconds,
  const NavigationSnapshot& snapshot){
  if (!oledReady) {
    return;
  }
  display.clearDisplay();

  display.setTextSize(1);
  display.setCursor(2, 1);
  display.print("SURVIVR");

  display.setCursor(78, 1);
  display.print(NAV_STATUS);

  display.drawLine(0, 10, SCREEN_WIDTH - 1, 10, SSD1306_WHITE);
  if (!snapshot.valid){
    centerText("WAITING FOR NAV", 1, 28);
  }
  else if (snapshot.output.arrived){
    renderArrivalScreen(snapshot);
  }
  else{
    renderNavigationScreen(snapshot);
  }
    display.drawLine(0, 54, SCREEN_WIDTH - 1, 54, SSD1306_WHITE);

    display.setCursor(2, 57);
    display.print("GPS: SIM");

    display.setCursor(80, 57);
    display.print("UP: ");
    display.print(currentSeconds);
    display.print("s");

    display.display();
}