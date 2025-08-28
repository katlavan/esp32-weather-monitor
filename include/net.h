#pragma once
#include <optional>
#include "weather.h"

void net_begin();

std::optional<WeatherData> net_fetch_weather();
