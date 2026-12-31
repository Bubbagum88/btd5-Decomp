// What the track uses of the other systems.
#pragma once
#include "../loaders/flag_string_convertor.h"
#include "../loaders/game_rules.h"
#include "../loaders/game_systems.h"
#include "map_mask.h"
#include <string>
#include <vector>

class CBaseTower;
class IPath;
class IPathModifier;

class CTowerManager {
public:
  virtual ~CTowerManager();
  virtual void Add(CBaseTower *t);                 // +0x10
  bool IsTaken(CBaseTower *t) const;               // 0x43f4ac
  void FindInCircle(Vec2 at, float radius, std::vector<CBaseTower *> &out) const;  // 0x440e48
  void Upgrade(CBaseTower *t, int path, bool unknown);  // 0x441010
};
class CBloonManager {
public:
  char pad0[0x30c0];
  IPath *bossPath;                                 // +0x30c0
};
class CPathManager {
public:
  bool Load(const std::string &folder, const Vec2 &offset, bool reversed, bool unknown);  // 0x55a188
  void AddModifier(IPathModifier *m);              // 0x5595fc
  IPath *GetPath();                                // 0x55986c
  IPath *GetPath(const int &entry, const int &exit, const bool &unknown);  // 0x5598a0
};
class CPathModifierFactory {
public:
  CPathModifierFactory();                          // 0x55b2b8
  ~CPathModifierFactory();                         // 0x55be68
  IPathModifier *Create(const json_spirit::mObject &object, bool reversed);
  void *unknown[3];                                // a map from names to functions
};
