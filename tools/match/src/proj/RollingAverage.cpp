// BTD5
// MATCH 0x8394a8 _ZN15CRollingAverageC2Ej
// MATCH 0x8394c0 _ZN15CRollingAverageD2Ev
// NEAR  0x8394d8 _ZN15CRollingAverage3AddERKd
// MATCH 0x8396a4 _ZNSt6__ndk16vectorIdNS_9allocatorIdEEE8__appendEm
#include <cstring>
#include <vector>

// The last `size` values with their average and largest value. The class name is ours.
class CRollingAverage {
public:
  CRollingAverage(unsigned size);
  ~CRollingAverage();
  void Add(const double &value);

  unsigned size;               // 0x00
  std::vector<double> values;  // 0x08
  double average;              // 0x20
  double largest;              // 0x28
};

CRollingAverage::CRollingAverage(unsigned n) : size(n), average(0), largest(0) {}

CRollingAverage::~CRollingAverage() {}

void CRollingAverage::Add(const double &value) {
  values.push_back(value);
  if ((unsigned)values.size() > size) {
    memmove(&values[0], &values[1], size * sizeof(double));
    values.resize(size);
  }
  double top = 0, sum = 0;
  size_t count = values.size();
  for (size_t i = 0; i < count; i++) {
    top = values[i] > top ? values[i] : top;
    sum = (sum + values[i]) / (i == count - 1 ? count : 1.0);
  }
  average = sum;
  largest = top;
}
