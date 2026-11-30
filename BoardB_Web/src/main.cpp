// Board B: original EV2 sensors + TFT, with an offline exhibition web server.
// A -> B UART wiring and all measurement/model constants are preserved.
#include <Arduino.h>
#include <TFT_eSPI.h>
#include <WiFi.h>
#include <WebServer.h>
#include "queue_logic.h"
#include "web_config.h"
#include "web_page.h"

TFT_eSPI tft;
WebServer server(80);
BoardAReceiver boardA;

const int NUM_S = 4;  // Connected sensors, S1 first. Keep within 1..4.
const int TRIG[4] = {13, 14, 25, 26};
const int ECHO[4] = {34, 35, 36, 39};
float THRESH_CM[4] = {8, 8, 8, 8};
const int PPL_AT[4] = {6, 12, 16, 20};
static_assert(NUM_S >= 1 && NUM_S <= 4, "NUM_S must be 1..4");
int hit[4] = {};
int sensorIndex = 0;
int lastOccupied = 0;
int n2 = -1;  // Not yet scanned. Distinct from an empty queue.
uint32_t lastScanMs = 0;
uint32_t scanId = 0;
uint32_t nextSensorMs = 0;
uint32_t lastDrawMs = 0;
bool displayDirty = true;
bool webStarted = false;
QueueResult current = calculateQueues(-1, -1);

void refreshResult() {
  current = calculateQueues(boardA.count, n2);
  displayDirty = true;
}

float readCm(int i) {
  digitalWrite(TRIG[i], LOW);  delayMicroseconds(2);
  digitalWrite(TRIG[i], HIGH); delayMicroseconds(10);
  digitalWrite(TRIG[i], LOW);
  const unsigned long duration = pulseIn(ECHO[i], HIGH, 25000);
  return duration == 0 ? 999.0f : duration * 0.0343f / 2.0f;
}

// One sensor per step. No 30/200ms blocking delay: service web/UART in the gaps.
// pulseIn still blocks for at most 25ms for each sensor measurement.
void sampleSensorStep() {
  if (static_cast<int32_t>(millis() - nextSensorMs) < 0) return;
  if (sensorIndex == 0) lastOccupied = 0;
  const float distance = readCm(sensorIndex);
  hit[sensorIndex] = updateHit(hit[sensorIndex], distance < THRESH_CM[sensorIndex]);
  const bool occupied = hit[sensorIndex] >= 2;
  if (occupied) lastOccupied = sensorIndex + 1;
  Serial.printf("S%d:%5.1f%s  ", sensorIndex + 1, distance, occupied ? "*" : " ");
  ++sensorIndex;
  if (sensorIndex == NUM_S) {
    n2 = lastOccupied == 0 ? 0 : PPL_AT[lastOccupied - 1];
    lastScanMs = millis();
    ++scanId;
    sensorIndex = 0;
    refreshResult();
    Serial.printf("-> N1=%d N2=%d\n", current.n1, current.n2);
    nextSensorMs = millis() + 230;  // Original last 30ms + loop's 200ms gap.
  } else nextSensorMs = millis() + 30;
}

void readBoardA() {
  bool changed = false;
  while (Serial2.available()) {
    if (boardA.feed(static_cast<char>(Serial2.read()), millis())) changed = true;
  }
  if (boardA.expire(millis())) changed = true;
  if (changed) refreshResult();
}

void drawRow(int y, const char* name, int n, int w) {
  char buf[32];
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.drawString(name, 10, y, 4);
  tft.setTextPadding(90);
  if (n < 0) {
    tft.drawString("--", 110, y, 4);
    tft.setTextColor(TFT_DARKGREY, TFT_BLACK);
    tft.drawString("--:--", 220, y, 4);
  } else {
    snprintf(buf, sizeof(buf), "%2d ppl", n);
    tft.drawString(buf, 110, y, 4);
    snprintf(buf, sizeof(buf), "%d:%02d", w / 60, w % 60);
    tft.setTextColor(TFT_YELLOW, TFT_BLACK);
    tft.drawString(buf, 220, y, 4);
  }
  tft.setTextPadding(0);
}

void drawDisplay() {
  if (!displayDirty || millis() - lastDrawMs < 200) return;
  lastDrawMs = millis();
  displayDirty = false;
  drawRow(60, "EV1", current.n1, current.w1);
  drawRow(110, "EV2", current.n2, current.w2);
  const char* text = "Waiting for data";
  uint16_t color = TFT_DARKGREY;
  switch (current.route) {
    case Route::EV1: text = "Take EV1 (1/9F)"; color = TFT_GREEN; break;
    case Route::EV2: text = "Take EV2 (1/4/9F)"; color = TFT_GREEN; break;
    case Route::Stairs: text = "Take the STAIRS"; color = TFT_RED; break;
    default: break;
  }
  // Clear a bounded row rather than drawing 320px padding starting at x=10.
  tft.fillRect(0, 190, 320, 32, TFT_BLACK);
  tft.setTextColor(color, TFT_BLACK);
  tft.drawString(text, 10, 195, 4);
}

void appendLiftJson(String& json, int count, int wait, int arrival) {
  json += "{\"available\":";
  json += count >= 0 ? "true" : "false";
  json += ",\"people\":";
  json += count >= 0 ? String(count) : "null";
  json += ",\"wait_sec\":";
  json += count >= 0 ? String(wait) : "null";
  json += ",\"arrival_sec\":";
  json += count >= 0 ? String(arrival) : "null";
  json += '}';
}

void sendStatus() {
  // Drop expired UART data even when this request arrived between loop steps.
  readBoardA();
  String json;
  json.reserve(650);
  json = "{\"schema\":1,\"scan_id\":";
  json += String(scanId);
  json += ",\"scan_age_ms\":";
  json += scanId ? String(static_cast<uint32_t>(millis() - lastScanMs)) : "null";
  json += ",\"ev1_rx_age_ms\":";
  json += boardA.count >= 0 ? String(static_cast<uint32_t>(millis() - boardA.lastRx)) : "null";
  json += ",\"clients\":";
  json += String(WiFi.softAPgetStationNum());
  json += ",\"ev1\":";
  appendLiftJson(json, current.n1, current.w1, current.a1);
  json += ",\"ev2\":";
  appendLiftJson(json, current.n2, current.w2, current.a2);
  json += ",\"stairs_sec\":";
  json += String(T_STAIR);
  json += ",\"recommendation\":\"";
  json += routeKey(current.route);
  json += "\"}";
  server.sendHeader("Cache-Control", "no-store, max-age=0");
  server.send(200, "application/json; charset=utf-8", json);
}

void startWeb() {
  WiFi.mode(WIFI_AP);
  const IPAddress ip(192, 168, 4, 1);
  const IPAddress mask(255, 255, 255, 0);
  if (!WiFi.softAPConfig(ip, ip, mask) ||
      !WiFi.softAP(AP_SSID, AP_PASSWORD, AP_CHANNEL, 0, AP_MAX_CLIENTS)) {
    Serial.println("[WEB] Wi-Fi AP failed. TFT and sensors remain active.");
    return;
  }
  server.on("/", HTTP_GET, []() {
    server.sendHeader("Cache-Control", "no-store");
    server.send_P(200, "text/html; charset=utf-8", WEB_PAGE);
  });
  server.on("/api/status", HTTP_GET, sendStatus);
  server.on("/favicon.ico", HTTP_GET, []() { server.send(204, "text/plain", ""); });
  server.onNotFound([]() { server.send(404, "text/plain; charset=utf-8", "Not found. Open http://192.168.4.1/"); });
  server.begin();
  webStarted = true;
  Serial.printf("\n[WEB] Wi-Fi: %s\n[WEB] Open http://192.168.4.1/\n", AP_SSID);
}

void setup() {
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, 16, 17);
  for (int i = 0; i < NUM_S; ++i) {
    pinMode(TRIG[i], OUTPUT);
    digitalWrite(TRIG[i], LOW);
    pinMode(ECHO[i], INPUT);
  }
  tft.init();
  tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_CYAN, TFT_BLACK);
  tft.drawString("ELEVATOR WAIT TIME", 10, 10, 2);
  tft.drawFastHLine(0, 30, 320, TFT_DARKGREY);
  startWeb();
  tft.setTextColor(webStarted ? TFT_DARKGREY : TFT_RED, TFT_BLACK);
  tft.drawString(webStarted ? "Web: 192.168.4.1" : "Wi-Fi unavailable", 10, 223, 2);
  nextSensorMs = millis();
}

void loop() {
  readBoardA();
  sampleSensorStep();
  if (webStarted) server.handleClient();
  readBoardA();
  drawDisplay();
  delay(1);  // Yield to ESP32 networking; no long loop delay.
}
