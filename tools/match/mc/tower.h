// A placed tower (CBaseTower). Offsets from the disassembly, member names ours.
#pragma once
#include "mc_min.h"

struct Vec2 {
  float x, y;
};

struct Tower {
  virtual void v0() = 0;
#define V(n) virtual void v##n() = 0;
#define V8(n) V(n##0) V(n##1) V(n##2) V(n##3) V(n##4) V(n##5) V(n##6) V(n##7)
  V8(1) V8(2) V8(3) V8(4) V(50) V(51)
#undef V8
#undef V
  virtual const Vec2 &GetPosition() const = 0;  // +0x118
  unsigned NextRandom();

  char pad8[0xf0];
  unsigned long type;          // +0xf8, one bit per type
  char pad100[0x78];
  unsigned char upgradeA;      // +0x178, level on each path
  char pad179[3];
  unsigned char upgradeB;      // +0x17c
  char pad17d[0x16f];
  unsigned random;             // +0x2ec, state of NextRandom
};
