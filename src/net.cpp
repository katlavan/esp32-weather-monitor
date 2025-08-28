#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include "config.h"
#include "net.h"
#include "weather.h"

static String make_url() {
  String url = "http://api.openweathermap.org/data/2.5/weather?q=";
  url += OWM_CITY;
  url += "&appid=";  url += OWM_API_KEY;
  url += "&units=";  url += OWM_UNITS;
  return url;
}

void net_begin() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);

  const unsigned long TMO = 15000;
  unsigned long t0 = millis();
  while (WiFi.status() != WL_CONNECTED && (millis() - t0) < TMO) {
    delay(200);
  }
}

std::optional<WeatherData> net_fetch_weather() {
  if (WiFi.status() != WL_CONNECTED) return std::nullopt;

  HTTPClient http;
  http.begin(make_url());
  int code = http.GET();
  if (code != 200) { http.end(); return std::nullopt; }


  StaticJsonDocument<2048> doc;
  DeserializationError e = deserializeJson(doc, http.getString());
  http.end();
  if (e) return std::nullopt;

  WeatherData w;
  w.temp      = doc["main"]["temp"]     | 0.0;
  w.humidity  = doc["main"]["humidity"] | 0;
  w.pressure  = doc["main"]["pressure"] | 0;
  w.windSpeed = doc["wind"]["speed"]    | 0.0;
  w.windDeg   = doc["wind"]["deg"]      | 0;
  w.condition = String((const char*)doc["weather"][0]["main"]);
  w.type      = parseCondition(w.condition);

  return w;
}
