#include "online.h"
#include "config.h"
#include "settings.h"
#include "app.h"
#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <ArduinoJson.h>
#include <time.h>

static SemaphoreHandle_t lock;
static Departures dep;
static Stocks stk;
static Air air;
static volatile bool refreshFlag = true;

// Hungarian (and a few other) accented letters in UTF-8 -> plain upper case ASCII for the 3x5 font
void asciiUpper(const char* in, char* out, size_t n) {
  size_t o = 0;
  const unsigned char* p = (const unsigned char*)in;
  while (*p && o + 1 < n) {
    unsigned char c = *p++;
    char r = '?';
    if (c < 0x80) r = (char)toupper(c);
    else if (c == 0xC3 && *p) {             // Latin-1 block
      unsigned char d = *p++;
      if (d == 0x81 || d == 0xA1) r = 'A'; else if (d == 0x89 || d == 0xA9) r = 'E';
      else if (d == 0x8D || d == 0xAD) r = 'I';
      else if (d == 0x93 || d == 0xB3 || d == 0x96 || d == 0xB6) r = 'O';
      else if (d == 0x9A || d == 0xBA || d == 0x9C || d == 0xBC) r = 'U';
    } else if (c == 0xC5 && *p) {           // o/u with double acute
      unsigned char d = *p++;
      r = (d == 0x90 || d == 0x91) ? 'O' : (d == 0xB0 || d == 0xB1) ? 'U' : '?';
    } else { while ((*p & 0xC0) == 0x80) p++; }
    out[o++] = r;
  }
  out[o] = 0;
}

static int getJson(const String& url, JsonDocument& doc, JsonDocument* filter) {
  WiFiClientSecure client;
  client.setInsecure();   // public, non-sensitive data
  HTTPClient http;
  http.setTimeout(10000);
  http.useHTTP10(true);
  if (!http.begin(client, url)) return -1;
  int status = http.GET();
  if (status != 200) { http.end(); return status; }
  DeserializationError err = filter ? deserializeJson(doc, http.getStream(), DeserializationOption::Filter(*filter))
                                    : deserializeJson(doc, http.getStream());
  http.end();
  return err ? -2 : 200;
}

// --- BKK FUTAR: https://opendata.bkk.hu (API key needed, free)
static void fetchDepartures() {
  Departures d;
  if (!cfg.bkkKey.length()) { strcpy(d.err, "NO API KEY"); goto done; }
  {
    String url = "https://go.bkk.hu/api/query/v1/ws/otp/api/where/arrivals-and-departures-for-stop.json?key=" +
                 cfg.bkkKey + "&version=3&appVersion=matrixclock-1.0&onlyDepartures=true&minutesBefore=0&minutesAfter=60&limit=20&stopId=" + cfg.bkkStop;
    JsonDocument filter;
    filter["data"]["entry"]["stopTimes"][0]["departureTime"] = true;
    filter["data"]["entry"]["stopTimes"][0]["predictedDepartureTime"] = true;
    filter["data"]["entry"]["stopTimes"][0]["stopHeadsign"] = true;
    JsonDocument doc;
    int st = getJson(url, doc, &filter);
    if (st != 200) { snprintf(d.err, sizeof(d.err), st == -2 ? "BAD DATA" : "HTTP %d", st); goto done; }
    time_t now = time(nullptr);
    for (JsonObject t : doc["data"]["entry"]["stopTimes"].as<JsonArray>()) {
      const char* hs = t["stopHeadsign"] | "";
      if (cfg.bkkFilter.length() && !strstr(hs, cfg.bkkFilter.c_str())) continue;
      uint32_t pred = t["predictedDepartureTime"] | 0, sched = t["departureTime"] | 0;
      uint32_t w = pred ? pred : sched;
      if (!w || (time_t)w < now - 30) continue;
      if (d.n == 0) asciiUpper(hs, d.headsign, sizeof(d.headsign));
      d.when[d.n] = w; d.live[d.n] = pred != 0;
      if (++d.n == 3) break;
    }
    d.ok = true;
  }
done:
  d.fetchedMs = millis();
  xSemaphoreTake(lock, portMAX_DELAY); dep = d; xSemaphoreGive(lock);
}

// --- Finnhub quote: https://finnhub.io/docs/api/quote  {"c":price,"d":change,"dp":percent,"pc":prev close}
static void fetchStocks(bool sample) {
  Stocks s;
  xSemaphoreTake(lock, portMAX_DELAY); s = stk; xSemaphoreGive(lock);
  // symbol list from the setting (keep history of symbols that stay)
  Stocks fresh;
  String list = cfg.stocks + ",";
  int start = 0;
  while (fresh.n < MAX_STOCKS) {
    int c = list.indexOf(',', start);
    if (c < 0) break;
    String sym = list.substring(start, c); sym.trim(); sym.toUpperCase(); start = c + 1;
    if (!sym.length()) continue;
    Stock& t = fresh.s[fresh.n++];
    strlcpy(t.sym, sym.c_str(), sizeof(t.sym));
    for (int i = 0; i < s.n; i++) if (!strcmp(s.s[i].sym, t.sym)) t = s.s[i];
  }
  if (!cfg.fhKey.length()) strcpy(fresh.err, "NO API KEY");
  else for (int i = 0; i < fresh.n; i++) {
    Stock& t = fresh.s[i];
    JsonDocument doc;
    int st = getJson("https://finnhub.io/api/v1/quote?symbol=" + String(t.sym) + "&token=" + cfg.fhKey, doc, nullptr);
    if (st != 200) { snprintf(fresh.err, sizeof(fresh.err), "HTTP %d", st); t.ok = false; continue; }
    float c = doc["c"] | 0.0f;
    if (c <= 0) { t.ok = false; continue; }     // unknown symbol returns zeros
    t.ok = true; t.price = c; t.change = doc["d"] | 0.0f; t.pct = doc["dp"] | 0.0f; t.prevClose = doc["pc"] | 0.0f;
    if (sample || t.histN == 0) {
      if (t.histN == STOCK_HIST) { memmove(t.hist, t.hist + 1, sizeof(float) * (STOCK_HIST - 1)); t.histN--; }
      t.hist[t.histN++] = c;
    }
    delay(1200);   // stay well under the free tier's 60 calls/minute
  }
  xSemaphoreTake(lock, portMAX_DELAY); stk = fresh; xSemaphoreGive(lock);
}

// --- open-meteo air quality (no key)
static void fetchAir() {
  char url[256];
  snprintf(url, sizeof(url), "https://air-quality-api.open-meteo.com/v1/air-quality?latitude=%.4f&longitude=%.4f&current=european_aqi,pm2_5,pm10",
           cfg.lat, cfg.lon);
  JsonDocument doc;
  Air a;
  if (getJson(url, doc, nullptr) == 200) {
    a.eaqi = doc["current"]["european_aqi"] | -1;
    a.pm25 = doc["current"]["pm2_5"] | NAN;
    a.pm10 = doc["current"]["pm10"] | NAN;
    a.ok = a.eaqi >= 0;
  }
  xSemaphoreTake(lock, portMAX_DELAY); air = a; xSemaphoreGive(lock);
}

static void task(void*) {
  uint32_t lastDep = 0, lastStk = 0, lastSample = 0, lastAir = 0;
  for (;;) {
    if (WiFi.isConnected()) {
      uint32_t now = millis();
      bool force = refreshFlag; refreshFlag = false;
      bool depDue = force || now - lastDep > 30000;           // departures every 30 s
      if (depDue && (cfg.appMask & (1UL << A_METRO))) { fetchDepartures(); lastDep = now; }
      if (force || now - lastStk > 5 * 60000UL) {             // quotes every 5 min, history every 10
        bool sample = now - lastSample > 10 * 60000UL;
        if (cfg.appMask & (1UL << A_STOCKS)) fetchStocks(sample);
        if (sample) lastSample = now;
        lastStk = now;
      }
      if (force || now - lastAir > 30 * 60000UL) { if (cfg.appMask & (1UL << A_AIR)) fetchAir(); lastAir = now; }
    }
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

void onlineBegin() {
  lock = xSemaphoreCreateMutex();
  xTaskCreatePinnedToCore(task, "online", 12288, nullptr, 1, nullptr, 0);
}
void onlineRefreshNow() { refreshFlag = true; }
Departures departuresGet() { xSemaphoreTake(lock, portMAX_DELAY); Departures d = dep; xSemaphoreGive(lock); return d; }
Stocks stocksGet() { xSemaphoreTake(lock, portMAX_DELAY); Stocks s = stk; xSemaphoreGive(lock); return s; }
Air airGet() { xSemaphoreTake(lock, portMAX_DELAY); Air a = air; xSemaphoreGive(lock); return a; }
