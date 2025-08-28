#pragma once
#include <Arduino.h>
#include "config_private.h"  // WiFi, OWM keys

// --- OLED pins/addr ---
inline constexpr int SDA_PIN = 5;
inline constexpr int SCL_PIN = 4;
inline constexpr uint8_t OLED_ADDR = 0x3C;

// --- intervals ---
inline constexpr uint32_t WEATHER_MS = 600000; // 10 min
inline constexpr uint32_t SCREEN_MS  = 5000;   // 5 sec
