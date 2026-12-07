#pragma once

#include <cstdint>

// Hardware configuration
constexpr uint8_t SDA_PIN = 8;
constexpr uint8_t SCL_PIN = 9;
constexpr uint8_t SCREEN_WIDTH = 128;
constexpr uint8_t SCREEN_HEIGHT = 64;
constexpr uint8_t OLED_ADDRESS = 0x3C;
constexpr unsigned long NAV_UPDATE_INTERVAL_MS = 2000;

// Firmware configuration
constexpr char FIRMWARE_VERSION[] = "V0.0.4";

// Temporary system status constants
const char* const NAV_STATUS = "SIM MODE";
const char* const GPS_STATUS = "NOT CONNECTED";
const char* const SYSTEM_STATUS = "ONLINE";