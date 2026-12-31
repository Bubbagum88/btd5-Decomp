// BTD5
// MATCH 0x83d424 _Z10HashStringPKcmm
// MATCH 0x83d450 _Z15HashStringTimesPKc
#include <cstddef>

// FNV-1a; the callers pass the 32-bit offset basis and prime.
size_t HashString(const char *s, size_t hash, size_t prime) {
  while (*s) hash = ((unsigned)hash ^ (unsigned char)*s++) * prime;
  return hash & 0xffffffff;
}

// Bernstein's hash with xor.
unsigned HashStringTimes(const char *s) {
  unsigned hash = 0;
  while (*s) hash = hash * 33 ^ (unsigned char)*s++;
  return hash;
}
