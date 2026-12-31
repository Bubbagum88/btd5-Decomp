// CTile and its terrain definitions. Offsets from the disassembly, names ours.
#pragma once
#include <string>
#include <vector>
#include "mc_min.h"
#include "positionable.h"

struct CVec2i {
  CVec2i(int x_, int y_) : x(x_), y(y_) {}
  CVec2i &operator=(const CVec2i &o) {
    x = o.x;
    y = o.y;
    return *this;
  }
  CVec2i operator+(const CVec2i &o) const { return CVec2i(x + o.x, y + o.y); }
  CVec2i operator-(const CVec2i &o) const { return CVec2i(x - o.x, y - o.y); }
  CVec2i operator*(float f) const { return CVec2i(x * f, y * f); }
  CVec2i operator/(float f) const { return CVec2i(x / f, y / f); }
  int LengthSquared() const { return x * x + y * y; }
  bool operator==(const CVec2i &o) const { return x == o.x && y == o.y; }
  template <class A> void Serialize(A &a, A &) { a.Item(x).Item(y); }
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
struct TerrainDefinition : TileDefinition {
  char padc8[4];
  int ground;                // +0xcc
};
struct SpecialDefinition : TileDefinition {};

// The generator's record of a tile (TerrainTile in terrain_grid.h), as the city map uses it.
struct TileWords {
  struct {
    unsigned fixed : 1, chest : 2, picture : 3, ground : 3, terrain : 4, special : 4, difficulty : 7, high : 8;
  } bits;
  unsigned word1;
  float extraDifficulty;     // +8
  float trackPick;           // +0xc
};
const unsigned kRiverTerrain = 8;

typedef CBasePositionableObject CTileSprite;

// Extra pictures on a tile, drawn by ascending order number.
struct TileOverlay {
  TileOverlay() : order(-1), sprite(0) {}
  int order;
  CTileSprite *sprite;
};
struct TileLook {
  int edges[8];
  TileOverlay overlays[4];         // +0x20
  std::vector<unsigned> drawOrder;  // +0x60, slots in use
};

class CTile : public CBasePositionableObject {
public:
  CTile(int gridX, int gridY, float x, float y, const TileWords &words, CTileSprite *ground,
        CTileSprite *special, CTileSprite *chest);
  ~CTile();
  void SetEdge(unsigned side, int edge);
  void SetOverlay(unsigned slot, CTileSprite *sprite, int order);
  int GetOverlayOrder(unsigned slot) const;
  void SetTerrain(TerrainDefinition *def);
  void SetSpecial(SpecialDefinition *def);
  virtual void Draw(int pass);
  void DrawTop();
  unsigned GetCaptureCash(float bonus, int tier) const;
  float GetDifficulty() const;
  int GetCaptureXP(const unsigned long &cityLevel) const;
  float GetTrackDifficulty() const;
  int GetCaptureBloonstones() const;
  int GetCaptureBloontonium(float bonus) const;
  int GetItemId() const;

  unsigned BaseDifficulty() const { return words.bits.difficulty; }
  float ExtraDifficulty() const { return words.extraDifficulty; }
  float TrackPick() const { return words.trackPick; }
  float Level() const { return (float)terrain->level + (special ? (float)special->level : 0.f); }
  const CVec2i &Position() const { return position; }
  // -1 for none
  int Terrain() const { return words.bits.terrain == 0xd ? -1 : (int)words.bits.terrain; }
  int Ground() const { return words.bits.ground == 4 ? -1 : (int)words.bits.ground; }
  unsigned Picture() const { return words.bits.picture; }
  int Special() const { return words.bits.special == 0xf ? -1 : (int)words.bits.special; }
  int Chest() const { return words.bits.chest; }
  bool HasSpecial() const { return words.bits.special != 0xf; }
  unsigned RoundSeed() const { return words.word1; }
  bool IsEdge() const { return words.bits.terrain == 0xc; }
  const TileDefinition *Def() const { if (special) return special; return terrain; }

  CTileSprite *ground, *top, *chest;  // +0xc8
  TileLook look;             // +0xe0
  CVec2i position;        // +0x158
  TileWords words;           // +0x160
  TerrainDefinition *terrain;   // +0x170
  SpecialDefinition *special;   // +0x178, null on plain tiles
  bool owned;                // +0x180
  bool flag181, flag182;
};
