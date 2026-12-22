// Perlin noise of the terrain generator: Ken Perlin's improved noise over several
// octaves. Names are ours.
// NEAR  0x85ad30 _ZN6PerlinC2Eiid
// MATCH 0x85b000 _ZN6Perlin6SampleEdd
// MATCH 0x85b0b8 _ZN6Perlin5NoiseEddd
#include <math.h>
#include "rndm.h"

// Ken Perlin's reference table (0xf7c108).
// Not static: the seed 0 copy loop only matches when the table is visible outside.
extern const int kPermutation[256] = {
  151, 160, 137, 91, 90, 15, 131, 13, 201, 95, 96, 53, 194, 233, 7, 225,
  140, 36, 103, 30, 69, 142, 8, 99, 37, 240, 21, 10, 23, 190, 6, 148,
  247, 120, 234, 75, 0, 26, 197, 62, 94, 252, 219, 203, 117, 35, 11, 32,
  57, 177, 33, 88, 237, 149, 56, 87, 174, 20, 125, 136, 171, 168, 68, 175,
  74, 165, 71, 134, 139, 48, 27, 166, 77, 146, 158, 231, 83, 111, 229, 122,
  60, 211, 133, 230, 220, 105, 92, 41, 55, 46, 245, 40, 244, 102, 143, 54,
  65, 25, 63, 161, 1, 216, 80, 73, 209, 76, 132, 187, 208, 89, 18, 169,
  200, 196, 135, 130, 116, 188, 159, 86, 164, 100, 109, 198, 173, 186, 3, 64,
  52, 217, 226, 250, 124, 123, 5, 202, 38, 147, 118, 126, 255, 82, 85, 212,
  207, 206, 59, 227, 47, 16, 58, 17, 182, 189, 28, 42, 223, 183, 170, 213,
  119, 248, 152, 2, 44, 154, 163, 70, 221, 153, 101, 155, 167, 43, 172, 9,
  129, 22, 39, 253, 19, 98, 108, 110, 79, 113, 224, 232, 178, 185, 112, 104,
  218, 246, 97, 228, 251, 34, 242, 193, 238, 210, 144, 12, 191, 179, 162, 241,
  81, 51, 145, 235, 249, 14, 239, 107, 49, 192, 214, 31, 181, 199, 106, 157,
  184, 84, 204, 176, 115, 121, 50, 45, 127, 4, 150, 254, 138, 236, 205, 93,
  222, 114, 67, 29, 24, 72, 243, 141, 128, 195, 78, 66, 215, 61, 156, 180,
};

class Perlin {
public:
  Perlin(int octaves, int seed, double persistence);
  int Sample(double x, double y);
  double Noise(double x, double y, double z);

private:
  void Shuffle(int *p, int seed);
  static double Fade(double t) { return t * t * t * (t * (t * 6 - 15) + 10); }
  static double Lerp(double t, double a, double b) { return a + t * (b - a); }
  static double Grad(int hash, double x, double y, double z) {
    int h = hash & 15;
    double u = h < 8 ? x : y;
    double v = h < 4 ? y : h == 12 || h == 14 ? x : z;
    return ((h & 1) == 0 ? u : -u) + ((h & 2) == 0 ? v : -v);
  }

  int octaves;
  int *frequency;              // +0x8
  double *amplitude;           // +0x10
  int *p;                      // +0x18, the permutation, twice
  CRndm *random;               // +0x20
  double scaleX, scaleY;       // +0x28
};

inline void Perlin::Shuffle(int *p, int seed) {
  if (seed == 0) {
    for (int i = 1; i < 256; ++i) p[i] = kPermutation[i];
  } else {
    p[0] = kPermutation[0];
    for (int i = 1; i < 256; ++i) {
      int j = random->Next() % (i + 1);
      p[i] = p[j];
      p[j] = kPermutation[i];
    }
  }
}

Perlin::Perlin(int n, int seed, double persistence) {
  p = new int[512];
  frequency = new int[n];
  amplitude = new double[n];
  random = new CRndm(seed);
  octaves = n;
  double sum = 0;
  if (octaves >= 1) for (int i = 0; i < octaves; ++i) {
    int f = (int)pow(2.0, i);
    double a = pow(persistence, i);
    sum += a;
    frequency[i] = f;
    amplitude[i] = a;
  }
  for (int i = 0; i < octaves; ++i) amplitude[i] *= 1 / sum;
  Shuffle(p, seed);
  for (int i = 0; i < 256; ++i) p[i + 256] = p[i];
}

int Perlin::Sample(double x, double y) {
  if (octaves < 1) return 127;
  x /= scaleX;
  y /= scaleY;
  double sum = 0;
  for (long i = 0, n = octaves; i < n; ++i) {
    double f = frequency[i];
    sum += amplitude[i] * Noise(x * f, y * f, 48454.5 * f);
  }
  return (int)((sum * 0.5 + 0.5) * 255);
}

double Perlin::Noise(double x, double y, double z) {
  int X = (int)floor(x) & 255, Y = (int)floor(y) & 255, Z = (int)floor(z) & 255;
  x -= floor(x);
  y -= floor(y);
  z -= floor(z);
  double u = Fade(x), v = Fade(y), w = Fade(z);
  int A = p[X] + Y, AA = p[A] + Z, AB = p[A + 1] + Z;
  int B = p[X + 1] + Y, BA = p[B] + Z, BB = p[B + 1] + Z;
  return Lerp(w,
              Lerp(v, Lerp(u, Grad(p[AA], x, y, z), Grad(p[BA], x - 1, y, z)),
                   Lerp(u, Grad(p[AB], x, y - 1, z), Grad(p[BB], x - 1, y - 1, z))),
              Lerp(v, Lerp(u, Grad(p[AA + 1], x, y, z - 1), Grad(p[BA + 1], x - 1, y, z - 1)),
                   Lerp(u, Grad(p[AB + 1], x, y - 1, z - 1), Grad(p[BB + 1], x - 1, y - 1, z - 1))));
}
