// ================================================
//  보드 A : EV1 (1·9층) 대기열 센서 6개
//  -> 인원 N1 계산 -> UART(TX=17)로 보드 B에 전송
// ================================================
#include <Arduino.h>

// ---- 센서 설정 ----
// 줄 서는 순서대로 S1(문 앞) ~ S6(줄 끝)
const int NUM_S = 6;   // 실제로 꽂은 센서 수 (테스트 중이면 줄여서 사용)
const int TRIG[6] = {13, 14, 25, 26, 27, 22};
const int ECHO[6] = {34, 35, 36, 39, 32, 33};

// 센서별 감지 거리(cm): 줄 폭 10cm 기준, 사람이 가운데 서면 약 5cm
// 모형 완성 후 시리얼 모니터 값 보고 조정
float THRESH_CM[6] = {8, 8, 8, 8, 8, 8};

// 센서 위치별 대기 인원 ("가장 뒤 감지 센서가 Sx일 때 줄 전체 인원")
// [실측] 첫 직선 두 줄 6x2 = 12명 / 첫 꺾임 후 한 줄 8명 / 두 번째 꺾임 후 한 줄 12명 -> 꽉 차면 32명
// 센서는 각 구간의 1/4, 3/4 지점 -> 줄 끝이 다음 센서와의 중간에 있다고 보고 환산
//                     S1  S2  S3  S4  S5  S6
const int PPL_AT[6] = { 6, 12, 16, 20, 26, 32};

// ---- 노이즈 필터 ----
// 2회 이상 연속 감지돼야 "사람 있음", 2회 연속 미감지면 해제
const int HIT_ON  = 2;
const int HIT_MAX = 3;
int hit[6] = {0};

float readCm(int i) {
  digitalWrite(TRIG[i], LOW);  delayMicroseconds(2);
  digitalWrite(TRIG[i], HIGH); delayMicroseconds(10);
  digitalWrite(TRIG[i], LOW);
  long dur = pulseIn(ECHO[i], HIGH, 25000);
  if (dur == 0) return 999;          // 응답 없음 = 아무것도 없음
  return dur * 0.0343 / 2;
}

// 사람이 감지된 가장 뒤쪽 센서 위치 -> 그 위치의 인원
int countQueue() {
  int last = 0;   // 가장 뒤쪽 감지 칸 번호
  for (int i = 0; i < NUM_S; i++) {
    float d = readCm(i);
    if (d < THRESH_CM[i]) hit[i] = min(hit[i] + 1, HIT_MAX);
    else                  hit[i] = max(hit[i] - 1, 0);

    bool occ = (hit[i] >= HIT_ON);
    if (occ) last = i + 1;
    Serial.printf("S%d:%5.1f%s  ", i + 1, d, occ ? "*" : " ");
    delay(30);                       // 센서 간 간섭 방지
  }
  return (last == 0) ? 0 : PPL_AT[last - 1];
}

void setup() {
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, 16, 17);   // RX=16, TX=17
  for (int i = 0; i < NUM_S; i++) {
    pinMode(TRIG[i], OUTPUT);
    pinMode(ECHO[i], INPUT);
  }
}

void loop() {
  int n1 = countQueue();
  Serial2.printf("%d\n", n1);       // 보드 B로 전송
  Serial.printf("-> N1=%d\n", n1);
  delay(200);
}
