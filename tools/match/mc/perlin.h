// The noise of the terrain generator. Names are ours.
#pragma once
#include "rndm.h"

class Perlin {
public:
  Perlin(int octaves, int seed, double persistence);
  ~Perlin();
  int Sample(double x, double y);
  double Noise(double x, double y, double z);
  void SetScale(const double &x, const double &y) { scaleX = x; scaleY = y; }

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
