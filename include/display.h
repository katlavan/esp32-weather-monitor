#pragma once
#include "weather.h"

// initialize display (Wire, Adafruit_SSD1306, etc)
void display_begin();

// flip to the next screen (if needed manually)
void display_next();

// render the current screen, based on WEATHER
void display_render();

// optional: set the current screen (0..2)
void display_set_screen(int idx);

