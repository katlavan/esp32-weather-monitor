#include "weather.h"
WeatherData WEATHER;

WeatherType parseCondition(const String& cond) {
  if (cond.indexOf("Rain")  >= 0) return WeatherType::Rain;
  if (cond.indexOf("Cloud") >= 0) return WeatherType::Clouds;
  if (cond.indexOf("Snow")  >= 0) return WeatherType::Snow;
  if (cond.indexOf("Mist")  >= 0 || cond.indexOf("Fog") >= 0) return WeatherType::Mist;
  if (cond.indexOf("Clear") >= 0) return WeatherType::Clear;
  return WeatherType::Unknown;
}