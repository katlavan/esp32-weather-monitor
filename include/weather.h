#pragma once
#include <Arduino.h>

enum class WeatherType { Clear, Clouds, Rain, Snow, Mist, Unknown };

struct WeatherData {
  float  temp = 0.0f;
  int    humidity = 0;
  int    pressure = 0;
  float  windSpeed = 0.0f;
  int    windDeg = 0;
  String condition;
  WeatherType type = WeatherType::Unknown;
};

extern WeatherData WEATHER;  // <-- only extern!

WeatherType parseCondition(const String& cond);