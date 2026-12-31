// A clock that can be stopped. CLocalTimer is in the binary (vtable 0xb307e0).
#pragma once
double GetTime();  // 0x77c5a0, seconds

class CLocalTimer {
public:
  CLocalTimer() : stopped(false), stoppedAt(0) { start = GetTime(); }
  virtual ~CLocalTimer() {}  // 0x7967b4
  void Reset() {
    start = GetTime();
    if (stopped) stoppedAt = start;
  }

private:
  bool stopped;      // +0x8
  double start;      // +0x10
  double stoppedAt;  // +0x18
};
