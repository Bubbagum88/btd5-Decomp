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

#include <stdlib.h>
#include <string>

void ReportTamper(const std::string &what);  // 0xb7de28

// Anti-tamper value: two copies, each XORed with one of 16 keys picked with
// rand(). Get compares the copies. One key table per type. The bodies have to be
// visible: callers of Set only tail-call when the compiler knows that Set does
// not keep the reference.
template <class T> struct MaskedCopy {
  MaskedCopy();                                // 0x672bc0 int
  void Set(const T &v) {
    value = v;
    key = rand() % 16;
    for (unsigned i = 0; i < sizeof(T); ++i) ((unsigned char *)&value)[i] ^= kKeys[key][i];
  }
  T Get() const {
    T v = value;
    for (unsigned i = 0; i < sizeof(T); ++i) ((unsigned char *)&v)[i] ^= kKeys[key][i];
    return v;
  }
  T value;
  unsigned char key;
  static unsigned char kKeys[16][sizeof(T)];
};

template <class T> class Obfuscated {
public:
  Obfuscated() {}
  Obfuscated(const T &v) { Set(v); }
  T Get() const;
  void Set(const T &v);
  void operator=(T v) { Set(v); }
  MaskedCopy<T> a, b;
};

template <class T> T Obfuscated<T>::Get() const {
  T v = a.Get();
  if (v != b.Get()) ReportTamper("unknown");
  return v;
}
template <class T> void Obfuscated<T>::Set(const T &v) {
  a.Set(v);
  b.Set(v);
}
typedef Obfuscated<unsigned> ObfuscatedUInt;
typedef Obfuscated<int> ObfuscatedInt;
typedef Obfuscated<float> ObfuscatedFloat;
typedef Obfuscated<unsigned long> ObfuscatedU64;
typedef Obfuscated<double> ObfuscatedDouble;
