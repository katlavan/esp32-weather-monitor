#include "config.h"
#include "net.h"
#include "display.h"
#include "weather.h"

void setup() {
  display_begin();
  net_begin();

  if (auto w = net_fetch_weather()) {
    WEATHER = *w;              // updated the global object with a single assignment
  }
}

void loop() {
  static uint32_t tWeather=0, tScreen=0;
  uint32_t now = millis();

  if (now - tWeather > WEATHER_MS) {
    if (auto w = net_fetch_weather()) {
      WEATHER = *w;
    }
    tWeather = now;
  }

  if (now - tScreen > SCREEN_MS) {
    display_next();
    tScreen = now;
  }

  display_render();
}
