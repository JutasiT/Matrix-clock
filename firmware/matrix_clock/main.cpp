// setup() and loop(). Kept in a .cpp so Arduino IDE and PlatformIO build it the same way.
#include <Arduino.h>
#include <WiFi.h>
#include <ESPmDNS.h>
#include <DNSServer.h>
#include <ArduinoOTA.h>
#include "config.h"
#include "settings.h"
#include "display.h"
#include "sensors.h"
#include "knobs.h"
#include "weather.h"
#include "online.h"
#include "buzzer.h"
#include "app.h"
#include "web.h"

static DNSServer dns;
static bool setupAp = false;

static void startSetupAp() {
  setupAp = true;
  WiFi.mode(WIFI_AP);
  WiFi.softAP("MatrixClock-Setup");          // open network, only for first setup
  dns.start(53, "*", WiFi.softAPIP());       // captive portal: any name -> the clock
  Serial.printf("[wifi] setup AP, open http://%s\n", WiFi.softAPIP().toString().c_str());
  appBanner("WIFI SETUP: JOIN MATRIXCLOCK-SETUP, OPEN 192.168.4.1");
}

static void startWifi() {
  if (cfg.ssid.isEmpty()) { startSetupAp(); return; }
  WiFi.mode(WIFI_STA);
  WiFi.setHostname(HOSTNAME);
  WiFi.setAutoReconnect(true);
  WiFi.begin(cfg.ssid.c_str(), cfg.pass.c_str());
  Serial.printf("[wifi] connecting to %s", cfg.ssid.c_str());
  uint32_t t0 = millis();
  Frame f;
  while (!WiFi.isConnected() && millis() - t0 < 20000) {
    f.clear();
    drawTextCentered(f, 5, "WIFI...", rgb(cfg.colText));
    f.set((millis() / 60) % MATRIX_W, 15, rgb(cfg.colTime));
    displayShow(f, 20, true);
    delay(20);
  }
  if (!WiFi.isConnected()) { Serial.println(" failed"); startSetupAp(); return; }
  Serial.printf(" ok, http://%s.local or http://%s\n", HOSTNAME, WiFi.localIP().toString().c_str());
}

void setup() {
  Serial.begin(115200);
  Serial.printf("\n[boot] matrix clock %s\n", FW_VERSION);
  settingsLoad();
  displayBegin();
  sensorsBegin();
  knobsBegin();
  buzzerBegin();
  startWifi();

  // NTP with the Budapest time zone (DST handled by the POSIX TZ string)
  configTzTime(cfg.tz.c_str(), "pool.ntp.org", "time.google.com");

  if (!setupAp) {
    MDNS.begin(HOSTNAME);
    MDNS.addService("http", "tcp", 80);
    ArduinoOTA.setHostname(HOSTNAME);
    if (cfg.otaPass.length()) ArduinoOTA.setPassword(cfg.otaPass.c_str());
    ArduinoOTA.onStart([] { appBanner("UPDATING..."); });
    ArduinoOTA.begin();
  }
  webBegin();
  weatherBegin();
  onlineBegin();
  appBegin();
}

void loop() {
  if (setupAp) dns.processNextRequest();
  else ArduinoOTA.handle();
  webLoop();
  sensorsLoop();
  appLoop();
  delay(1);
}
