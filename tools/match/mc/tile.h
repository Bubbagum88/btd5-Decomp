// CTile and its terrain definitions. Offsets from the disassembly, names ours.
#pragma once
#include <string>
#include <vector>
#include "mc_min.h"

struct GridPoint {
  GridPoint(int x_, int y_) : x(x_), y(y_) {}
  GridPoint operator+(const GridPoint &o) const { return GridPoint(x + o.x, y + o.y); }
  int x, y;
};

struct TrackEntry {
  std::string name;
  float difficulty;
};

struct TileDefinition {
  char pad0[0xc];
  int itemId;                // +0xc
  int level;                 // +0x10
  char pad14[0x1c];
  std::vector<TrackEntry> tracks;  // +0x30
  ObfuscatedInt cash, cashPerDifficulty, cashFixed;       // +0x48
  ObfuscatedInt bloonstones;                              // +0x78
  ObfuscatedFloat bloonstonesPerDifficulty;               // +0x88
  ObfuscatedInt bloontonium;                              // +0x98
  ObfuscatedInt xp, xpPerDifficulty;                      // +0xa8
};

// Two definition types: GetCaptureXP only matches when the pointers need an upcast.
struct TerrainDefinition : TileDefinition {};
struct SpecialDefinition : TileDefinition {};

class CTile {
public:
  unsigned GetCaptureCash(float bonus, int tier) const;
  float GetDifficulty() const;
  int GetCaptureXP(const unsigned long &cityLevel) const;
  float GetTrackDifficulty() const;
  int GetCaptureBloonstones() const;
  int GetCaptureBloontonium(float bonus) const;
  int GetItemId() const;

  unsigned BaseDifficulty() const { return bits.difficulty; }
  float ExtraDifficulty() const { return extraDifficulty; }
  float TrackPick() const { return trackPick; }
  float Level() const { return (float)terrain->level + (special ? (float)special->level : 0.f); }
  const GridPoint &Position() const { return position; }
  bool IsEdge() const { return bits.edge == 0xc; }
  const TileDefinition *Def() const { if (special) return special; return terrain; }

  char pad0[0x158];
  GridPoint position;        // +0x158
  struct {
    unsigned low : 9, edge : 4, mid : 4, difficulty : 7, high : 8;
  } bits;                    // +0x160
  unsigned word1;
  float extraDifficulty;     // +0x168
  float trackPick;           // +0x16c
  TerrainDefinition *terrain;   // +0x170
  SpecialDefinition *special;   // +0x178, null on plain tiles
  bool owned;                // +0x180
};
