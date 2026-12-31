// MATCH 0x8394a8 _ZN14CMovingAverageC2Ej
// MATCH 0x8394c0 _ZN14CMovingAverageD2Ev
// MATCH 0x8394d8 _ZN14CMovingAverage3AddERKd
// MATCH 0x8396a4 _ZNSt6__ndk16vectorIdNS_9allocatorIdEEE8__appendEm
#include "average.h"
CMovingAverage::CMovingAverage(unsigned length) : length(length), average(0), highest(0) {}
CMovingAverage::~CMovingAverage() {}
void CMovingAverage::Add(const double &value) {
  values.push_back(value);
  unsigned count = values.size();
  if (count > length) {
    memmove(&values[0], &values[1], length * sizeof(double));
    values.resize(length);
  }
  double sum = 0, top = 0;
  for (size_t i = 0; i < values.size(); ++i) {
    double value = values[i];
    if (value > top) top = value;
    sum = (sum + value) / (i + 1 == values.size() ? (double)values.size() : 1.0);
  }
  average = sum;
  highest = top;
}
