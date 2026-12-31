// A clock that can be stopped. CLocalTimer is in the binary, member names are ours.
#pragma once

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
