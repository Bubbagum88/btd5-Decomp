// The towers of a battle. Method names are ours.
#pragma once
#include <string>
#include <vector>
#include "vec2.h"

class CBaseTower;
class CTowerManager {
public:
  void GetByCost(std::vector<CBaseTower *> &out) const;                               // 0x76f34c, most valuable first
  void GetInRange(Vec2 at, float radius, std::vector<CBaseTower *> &out) const;       // 0x76f278
  CBaseTower *GetAt(Vec2 at, bool unknown) const;  // 0x76d4f8
};

// Has the towers on the map; class name not found.
class CTowerList {
public:
  virtual ~CTowerList();
  virtual void Add(CBaseTower *t);
};
class CTowerFactory {
public:
  virtual ~CTowerFactory();
  CBaseTower *Make(std::string type);              // 0x6efee0
  char pad8[0xd0];
  int side;                           // +0xd8, of the next tower
};
