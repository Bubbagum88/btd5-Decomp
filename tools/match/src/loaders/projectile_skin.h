// Skins of projectiles: which sprites a skin has in place of others. SProjectileSkinInfo is in the binary, the rest is ours.
#pragma once
#include <map>
#include <string>
#include <vector>

struct SpriteName {
  std::string folder;
  std::string name;
  std::string sheet;
};
typedef std::map<std::string, SpriteName> SkinSprites;  // by the name of what is replaced

struct SProjectileSkinInfo {
  SProjectileSkinInfo()
      : id(""), displayIcon(""), smallIcon(""), requiresSkin(""), requiresTower(""), cost(0), medallionCost(0), type(""),
        group("") {}

  std::string id;
  std::string displayIcon;             // +0x18
  std::string smallIcon;               // +0x30
  std::string requiresSkin;            // +0x48
  std::string requiresTower;           // +0x60
  unsigned long cost;                  // +0x78
  unsigned long medallionCost;         // +0x80
  std::string type;                    // +0x88
  std::string group;                   // +0xa0
  std::vector<std::string> tags;       // +0xb8
  SkinSprites sprites;                 // +0xd0, "ProjectileMap"
  SkinSprites towerSprites;            // +0xe8, "TowerMap"
};
