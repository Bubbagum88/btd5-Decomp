// A clock that can be stopped. CLocalTimer is in the binary, member names are ours.
#pragma once
#include <ctime>

double GetSeconds();                               // 0x77c5a0, since some moment in the past

class CLocalTimer {
public:
  CLocalTimer() : paused(false), pausedAt(0) { start = GetSeconds(); }
  virtual ~CLocalTimer() {}

  double GetElapsed() const { return (paused ? pausedAt : GetSeconds()) - start; }
  void Restart() {
    double now = GetSeconds();
    start = now;
    if (paused) pausedAt = now;
  }
  // Starts `seconds` from now, or before now if it is negative.
  void StartIn(double seconds) {
    double now = GetSeconds();
    start = now + seconds;
    if (paused) pausedAt = now;
  }

private:
  bool paused;                                     // +0x8
  double start;                                    // +0x10
  double pausedAt;                                 // +0x18
};

// Time that has not moved yet, for an update that only puts things in their places.
struct SNoTime {
  SNoTime() : seconds(0), unknown8(0), unknown10(false), now(time(0)), unknown20(0), unknown28(0) {}
  float seconds;
  double unknown8;
  bool unknown10;
  time_t now;
  double unknown20, unknown28;
};
