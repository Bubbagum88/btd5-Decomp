// The parts of a battle that the interface uses. CGameSystemPointers is in the binary, member names are ours.
#pragma once
#include <string>
#include <vector>

class CTextureManager;
class CEventManager;

struct BattleMode {
  char pad0[0x78];
  int map;                     // +0x78
};
class CMap {
public:
  char pad0[0xb8];
  unsigned effects;            // +0xb8, bits by kEffectNames
};
class CGameSystemPointers {
public:
  void *unknown0;
  CTextureManager *textures;   // +0x8
  char pad10[0xb8];
  CEventManager *events;       // +0xc8
  char padd0[0xb8];
  BattleMode *mode;            // +0x188
  char pad190[8];
  CMap *map;                   // +0x198
};
