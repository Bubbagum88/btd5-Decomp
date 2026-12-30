// The towers of a battle. Method names are ours.
#pragma once
#include <string>
#include <vector>
#include "vec2.h"
#include "bloon.h"

class CBaseTower;
class CTowerManager {
public:
  virtual ~CTowerManager();
  virtual void vf2();
  virtual void vf3();
  virtual void vf4();
  virtual void vf5();
  virtual void vf6();
  virtual void vf7();
  virtual void vf8();
  virtual void Add(CBaseTower *t);                                                    // slot 9
  void Upgrade(CBaseTower *t, int path, bool unknown);                                // 0x76f394
  void GetByCost(std::vector<CBaseTower *> &out) const;                               // 0x76f34c, most valuable first
  void GetInRange(Vec2 at, float radius, std::vector<CBaseTower *> &out) const;       // 0x76f278
  CBaseTower *GetAt(Vec2 at, bool unknown) const;  // 0x76d4f8

  char pad8[0xc0];
  bool changed;                       // +0xc8
};

// Has the towers on the map; class name not found.
class CTowerList {
public:
  virtual ~CTowerList();
  virtual void Add(CBaseTower *t);
  void AddMade();                                  // 0x7042a8
};
class CTowerFactory {
public:
  virtual ~CTowerFactory();
  CBaseTower *Make(std::string type);              // 0x6efee0
  char pad8[0x98];
  CFlagStringConvertor names;         // +0xa0
  char padc0[0x18];
  int side;                           // +0xd8, of the next tower
};
