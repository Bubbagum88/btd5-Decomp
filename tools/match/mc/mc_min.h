// Shared declarations for the Monkey City units. Layouts come from the
// disassembly; names not found in the binary are ours.
#pragma once
#include <stddef.h>
#pragma GCC visibility push(hidden)

template <class T> T Clamp(const T &v, const T &lo, const T &hi);  // 0xc4c398 float, 0xc4c530 int
template <class T> T Ceil(const T &v);                             // 0xc4c380 float
template <class T> T Floor(const T &v);                            // 0xc4c38c float
extern template float Clamp<float>(const float &, const float &, const float &);
extern template int Clamp<int>(const int &, const int &, const int &);

// Anti-tamper integer: two XOR-masked copies, keys picked with rand().
class ObfuscatedUInt {
public:
  unsigned Get() const;  // 0x6814c0
  unsigned a;
  unsigned char ka;
  unsigned b;
  unsigned char kb;
};
