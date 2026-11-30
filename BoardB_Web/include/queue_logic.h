#pragma once
#include <stdint.h>

// The uploaded firmware/PDF constants are intentionally preserved.
static const int C_EFF1 = 15;
static const int C_EFF2 = 12;
static const int T_CYCLE1 = 114;
static const int T_CYCLE2 = 137;
static const int T_RIDE1 = 42;
static const int T_RIDE2 = 63;
static const int T_STAIR = 160;

inline int waitSec(int n, int capacity, int cycle) {
  if (n < 0) n = 0;
  return cycle / 2 + (n / capacity) * cycle;
}

enum class Route { Unknown, EV1, EV2, Stairs };

struct QueueResult {
  int n1, n2;
  int w1, w2;
  int a1, a2;
  Route route;
};

inline QueueResult calculateQueues(int n1, int n2) {
  QueueResult r{n1, n2, -1, -1, -1, -1, Route::Unknown};
  if (n1 >= 0) {
    r.w1 = waitSec(n1, C_EFF1, T_CYCLE1);
    r.a1 = r.w1 + T_RIDE1;
  }
  if (n2 >= 0) {
    r.w2 = waitSec(n2, C_EFF2, T_CYCLE2);
    r.a2 = r.w2 + T_RIDE2;
  }
  if (r.a1 < 0 && r.a2 < 0) return r;
  const int best = r.a1 < 0 ? r.a2 :
                   (r.a2 < 0 ? r.a1 : (r.a1 <= r.a2 ? r.a1 : r.a2));
  if (best > T_STAIR) r.route = Route::Stairs;
  else if (r.a1 >= 0 && (r.a2 < 0 || r.a1 <= r.a2)) r.route = Route::EV1;
  else r.route = Route::EV2;
  return r;
}

inline const char* routeKey(Route route) {
  switch (route) {
    case Route::EV1: return "EV1";
    case Route::EV2: return "EV2";
    case Route::Stairs: return "STAIRS";
    default: return "UNKNOWN";
  }
}

// Saturating score filter: the original 0..3 score, occupied at >=2.
inline int updateHit(int score, bool detected) {
  if (detected) return score < 3 ? score + 1 : 3;
  return score > 0 ? score - 1 : 0;
}

// Accept only complete, plausible EV1 counts. A sends these exact table values.
class BoardAReceiver {
 public:
  int count = -1;
  uint32_t lastRx = 0;

  bool feed(char c, uint32_t now) {
    discardStalePartial(now);
    lastByte = now;
    if (c == '\r') return false;
    if (c != '\n') {
      if (length < sizeof(buffer) - 1) buffer[length++] = c;
      else overflow = true;
      return false;
    }
    buffer[length] = '\0';
    bool valid = !overflow && length > 0;
    int value = 0;
    for (unsigned int i = 0; i < length && valid; ++i) {
      if (buffer[i] < '0' || buffer[i] > '9') valid = false;
      else value = value * 10 + buffer[i] - '0';
    }
    valid = valid && (value == 0 || value == 6 || value == 12 ||
                      value == 16 || value == 20 || value == 26 || value == 32);
    length = 0;
    overflow = false;
    if (!valid) return false;
    count = value;
    lastRx = now;
    return true;
  }

  bool expire(uint32_t now) {
    discardStalePartial(now);
    if (count >= 0 && static_cast<uint32_t>(now - lastRx) > 3000U) {
      count = -1;
      return true;
    }
    return false;
  }

 private:
  // EV1 is at most two digits. Three digits are retained for validation;
  // longer lines are discarded until the next newline, never truncated to 0.
  char buffer[4] = {};
  unsigned int length = 0;
  bool overflow = false;
  uint32_t lastByte = 0;

  void discardStalePartial(uint32_t now) {
    if ((length > 0 || overflow) &&
        static_cast<uint32_t>(now - lastByte) > 1000U) {
      length = 0;
      // Resynchronize only at a newline. Never join pre-gap and post-gap bytes.
      overflow = true;
    }
  }
};
