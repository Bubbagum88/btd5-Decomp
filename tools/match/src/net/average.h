// The average and the highest of the last few values. All names are ours.
#pragma once
#include <string.h>
#include <vector>

class CMovingAverage {
public:
  CMovingAverage(unsigned length);                  // 0x8394a8
  ~CMovingAverage();                                // 0x8394c0
  void Add(const double &value);                    // 0x8394d8

  unsigned length;                                  // +0x0
  std::vector<double> values;                       // +0x8, the newest is the last
  double average, highest;                          // +0x20
};
