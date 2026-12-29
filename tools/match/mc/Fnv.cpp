// 32-bit FNV-1a, done with 64-bit variables. Name is ours.
// MATCH 0xc7bdbc _Z7Fnv1a32PKcmm

unsigned long Fnv1a32(const char *s, unsigned long hash, unsigned long prime) {
  while (*s) {
    unsigned h = hash;
    h ^= (unsigned char)*s++;
    hash = h * prime;
  }
  return hash & 0xffffffff;
}
