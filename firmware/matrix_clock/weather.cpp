#include "weather.h"
#include "config.h"
#include "settings.h"
#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <ArduinoJson.h>

static Weather current;
static SemaphoreHandle_t lock;
static volatile bool refreshFlag = true;

static bool fetch(Weather& w) {
  char url[512];
  snprintf(url, sizeof(url),
           "https://api.open-meteo.com/v1/forecast?latitude=%.4f&longitude=%.4f"
           "&current=temperature_2m,apparent_temperature,relative_humidity_2m,weather_code,is_day,wind_speed_10m"
           "&hourly=precipitation_probability,precipitation,temperature_2m"
           "&daily=weather_code,temperature_2m_max,temperature_2m_min,precipitation_probability_max,sunrise,sunset"
           "&timezone=auto&forecast_days=2&forecast_hours=12",
           cfg.lat, cfg.lon);

  WiFiClientSecure client;
  client.setInsecure();   // no certificate pinning: weather data is not sensitive
  HTTPClient http;
  http.setTimeout(10000);
  http.useHTTP10(true);   // no chunked encoding, so the JSON can be parsed from the stream
  if (!http.begin(client, url)) return false;
  int status = http.GET();
  if (status != 200) {
    Serial.printf("[weather] HTTP %d\n", status);
    http.end();
    return false;
  }
  JsonDocument doc;
  DeserializationError err = deserializeJson(doc, http.getStream());
  http.end();
  if (err) {
    Serial.printf("[weather] JSON %s\n", err.c_str());
    return false;
  }

  JsonObject c = doc["current"];
  w.temp = c["temperature_2m"] | 0.0f;
  w.feels = c["apparent_temperature"] | w.temp;
  w.humidity = c["relative_humidity_2m"] | 0;
  w.code = c["weather_code"] | 0;
  w.isDay = (c["is_day"] | 1) == 1;
  w.wind = c["wind_speed_10m"] | 0.0f;

  JsonObject d = doc["daily"];
  w.todayCode = d["weather_code"][0] | 0;
  w.todayMax = d["temperature_2m_max"][0] | 0.0f;
  w.todayMin = d["temperature_2m_min"][0] | 0.0f;
  w.todayRainProb = d["precipitation_probability_max"][0] | 0;
  w.tomorrowCode = d["weather_code"][1] | 0;
  w.tomorrowMax = d["temperature_2m_max"][1] | 0.0f;
  w.tomorrowMin = d["temperature_2m_min"][1] | 0.0f;
  w.tomorrowRainProb = d["precipitation_probability_max"][1] | 0;
  auto hm = [](const char* iso) { return strlen(iso) >= 16 ? atoi(iso + 11) * 60 + atoi(iso + 14) : -1; };   // "2026-12-20T07:28"
  w.sunrise = hm(d["sunrise"][0] | "");
  w.sunset = hm(d["sunset"][0] | "");

  JsonObject h = doc["hourly"];
  const char* t0 = h["time"][0] | "0000-00-00T00:00";   // "2026-12-20T13:00"
  w.hourStart = strlen(t0) >= 13 ? atoi(t0 + 11) : 0;
  for (int i = 0; i < 12; i++) {
    w.hourRainProb[i] = h["precipitation_probability"][i] | 0;
    w.hourRain[i] = h["precipitation"][i] | 0.0f;
    w.hourTemp[i] = h["temperature_2m"][i] | w.temp;
  }
  w.valid = true;
  w.fetchedMs = millis();
  Serial.printf("[weather] %.1fC code %d\n", w.temp, w.code);
  return true;
}

static void task(void*) {
  uint32_t last = 0;
  for (;;) {
    bool due = refreshFlag || (millis() - last > WEATHER_INTERVAL_MS);
    if (due && WiFi.isConnected()) {
      Weather w;
      if (fetch(w)) {
        xSemaphoreTake(lock, portMAX_DELAY);
        current = w;
        xSemaphoreGive(lock);
        last = millis();
        refreshFlag = false;
      } else {
        last = millis() - WEATHER_INTERVAL_MS + 60000;   // retry in 1 min
        refreshFlag = false;
      }
    }
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

void weatherBegin() {
  lock = xSemaphoreCreateMutex();
  // core 0 next to the Wi-Fi stack (the C3 has only core 0 anyway)
  xTaskCreatePinnedToCore(task, "weather", 12288, nullptr, 1, nullptr, 0);
}

Weather weatherGet() {
  xSemaphoreTake(lock, portMAX_DELAY);
  Weather w = current;
  xSemaphoreGive(lock);
  return w;
}

void weatherRefreshNow() { refreshFlag = true; }

const char* weatherText(int c, uint8_t hu) {
  if (c == 0) return hu ? "DERULT" : "CLEAR";
  if (c == 1) return hu ? "NAPOS" : "SUNNY";
  if (c == 2) return hu ? "FELHOS" : "CLOUDS";
  if (c == 3) return hu ? "BORULT" : "GREY";
  if (c == 45 || c == 48) return hu ? "KOD" : "FOG";
  if (c >= 51 && c <= 57) return hu ? "SZITAL" : "DRIZZLE";
  if (c == 66 || c == 67) return hu ? "ONOS ESO" : "ICE RAIN";
  if (c >= 61 && c <= 65) return hu ? "ESO" : "RAIN";
  if (c >= 71 && c <= 77) return hu ? "HO" : "SNOW";
  if (c >= 80 && c <= 82) return hu ? "ZAPOR" : "SHOWERS";
  if (c == 85 || c == 86) return hu ? "HOZAPOR" : "SNOW";
  if (c >= 95) return hu ? "ZIVATAR" : "STORM";
  return "?";
}
