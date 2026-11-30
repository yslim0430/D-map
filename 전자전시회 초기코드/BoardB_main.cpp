// ================================================
//  보드 B : EV2 (1·4·9층) 대기열 센서 4개 + TFT
//  보드 A에서 N1 수신(RX=16) -> 대기시간 계산 -> 화면 표시
// ================================================
#include <Arduino.h>
#include <TFT_eSPI.h>

TFT_eSPI tft;

// ---- 대기시간 상수 ----
// [실측] EV1(1·9층): 정원 21, 문 열림 2s, 닫힘 5s, 상승 35s, 하강 30s
// [실측] EV2(1·4·9층): 정원 17, 문 열림 2s, 닫힘 5s, 1->4층 상승 20s, 4->1층 하강 18s
// [추정] 층간 이동 = 가감속 t0 + 층수 x k  (EV1·EV2 실측 두 점으로 계산)
//        상승: t0 11s, k 3s/층  -> EV2 4->9층 = 11 + 5x3 = 26s
//        하강: t0 11s, k 2.4s/층 -> EV2 9->1층 직행 = 11 + 8x2.4 ≈ 30s

// C_EFF = 1회 실제 탑승 인원. 정원만큼 꽉 차게 안 타므로 정원 x 0.7 (임시)
const int C_EFF1   = 15;    // 21 x 0.7
const int C_EFF2   = 12;    // 17 x 0.7

// T_CYCLE = 1층 재도착 간격(승하차 포함)
// EV1: 랩타임 실측 121s, 107s 평균 = 114s
//      (기계 동작 2+5+35+2+5+30 = 79s -> 승하차 약 35s)
// EV2: 문 동작 3개 층 x 7s = 21 + 상승 20+26 + 하강 30 + 승하차 약 40 ≈ 137s (추정)
const int T_CYCLE1 = 114;
const int T_CYCLE2 = 137;

// T_RIDE = 탑승 후 9층 도착까지
const int T_RIDE1  = 42;    // 닫힘 5 + 상승 35 + 열림 2
const int T_RIDE2  = 63;    // 닫힘 5 + 1->4층 20 + 4층 정차 약 10 + 4->9층 26 + 열림 2 (추정)

const int T_STAIR  = 160;   // 계단 1->9층 - 실측 2분 40초

// ---- 센서 설정 ----
// 줄 서는 순서대로 S1(문 앞) ~ S4(줄 끝)
const int NUM_S = 4;   // 실제로 꽂은 센서 수 (테스트 중이면 줄여서 사용)
const int TRIG[4] = {13, 14, 25, 26};
const int ECHO[4] = {34, 35, 36, 39};
float THRESH_CM[4] = {8, 8, 8, 8};
// 센서 위치별 대기 인원 ("가장 뒤 감지 센서가 Sx일 때 줄 전체 인원")
// [실측] 첫 직선 두 줄 6x2 = 12명 / [가정] 꺾인 후 한 줄 8명 (EV1과 같은 길이) -> 꽉 차면 20명
//                     S1  S2  S3  S4
const int PPL_AT[4] = { 6, 12, 16, 20};

const int HIT_ON  = 2;
const int HIT_MAX = 3;
int hit[4] = {0};

// ---- 보드 A 수신 ----
int n1 = -1;                 // -1 = 수신 없음
unsigned long lastRx = 0;
char rxBuf[16];
int rxIdx = 0;

float readCm(int i) {
  digitalWrite(TRIG[i], LOW);  delayMicroseconds(2);
  digitalWrite(TRIG[i], HIGH); delayMicroseconds(10);
  digitalWrite(TRIG[i], LOW);
  long dur = pulseIn(ECHO[i], HIGH, 25000);
  if (dur == 0) return 999;
  return dur * 0.0343 / 2;
}

int countQueue() {
  int last = 0;
  for (int i = 0; i < NUM_S; i++) {
    float d = readCm(i);
    if (d < THRESH_CM[i]) hit[i] = min(hit[i] + 1, HIT_MAX);
    else                  hit[i] = max(hit[i] - 1, 0);

    bool occ = (hit[i] >= HIT_ON);
    if (occ) last = i + 1;
    Serial.printf("S%d:%5.1f%s  ", i + 1, d, occ ? "*" : " ");
    delay(30);
  }
  return (last == 0) ? 0 : PPL_AT[last - 1];
}

void readBoardA() {
  while (Serial2.available()) {
    char c = Serial2.read();
    if (c == '\n') {
      rxBuf[rxIdx] = '\0';
      n1 = atoi(rxBuf);
      lastRx = millis();
      rxIdx = 0;
    } else if (rxIdx < 15) {
      rxBuf[rxIdx++] = c;
    }
  }
  if (millis() - lastRx > 3000) n1 = -1;   // 3초 끊기면 오프라인 처리
}

// 평균 보정 대기시간
// T_wait = T_cycle/2 + floor(N / C) * T_cycle
//  - T_cycle/2 : 엘리베이터가 언제 떠났는지 모르므로 평균 대기
//  - floor(N/C) : 앞사람 때문에 그냥 보내야 하는 엘리베이터 수
// (포스터 수식 ceil(N/C)*T_cycle 은 최대 대기시간)
int waitSec(int n, int c, int tCycle) {
  if (n < 0) n = 0;
  return tCycle / 2 + (n / c) * tCycle;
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
    sprintf(buf, "%2d ppl", n);
    tft.drawString(buf, 110, y, 4);
    sprintf(buf, "%d:%02d", w / 60, w % 60);
    tft.setTextColor(TFT_YELLOW, TFT_BLACK);
    tft.drawString(buf, 220, y, 4);
  }
  tft.setTextPadding(0);
}

// 추천: 9층 "도착" 시간끼리 비교 (엘베 = 대기 + 탑승, 계단 = T_STAIR)
void drawRecommend(int n1, int w1, int w2) {
  const char* msg; uint16_t color;
  int a1 = (n1 < 0) ? 99999 : w1 + T_RIDE1;   // EV1 오프라인이면 비교 제외
  int a2 = w2 + T_RIDE2;
  if (min(a1, a2) > T_STAIR) { msg = "Take the STAIRS";   color = TFT_RED; }
  else if (a1 <= a2)         { msg = "Take EV1 (1/9F)";   color = TFT_GREEN; }
  else                       { msg = "Take EV2 (1/4/9F)"; color = TFT_GREEN; }
  tft.setTextPadding(320);
  tft.setTextColor(color, TFT_BLACK);
  tft.drawString(msg, 10, 195, 4);
  tft.setTextPadding(0);
}

void setup() {
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, 16, 17);
  for (int i = 0; i < NUM_S; i++) {
    pinMode(TRIG[i], OUTPUT);
    pinMode(ECHO[i], INPUT);
  }
  tft.init();
  tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_CYAN, TFT_BLACK);
  tft.drawString("ELEVATOR WAIT TIME", 10, 10, 2);
  tft.drawFastHLine(0, 30, 320, TFT_DARKGREY);
}

void loop() {
  readBoardA();
  int n2 = countQueue();
  int w1 = waitSec(n1, C_EFF1, T_CYCLE1);
  int w2 = waitSec(n2, C_EFF2, T_CYCLE2);

  Serial.printf("-> N1=%d  N2=%d\n", n1, n2);
  drawRow(60,  "EV1", n1, w1);
  drawRow(110, "EV2", n2, w2);
  drawRecommend(n1, w1, w2);
  delay(200);
}
