// Skins of projectiles: which sprites a skin has in place of others. SProjectileSkinInfo is in the binary, the rest is ours.
#pragma once
#include <map>
#include <string>

struct SpriteName {
  std::string folder;
  std::string name;
  std::string sheet;
};
typedef std::map<std::string, SpriteName> SkinSprites;  // by the name of what is replaced

struct SProjectileSkinInfo {
  char pad0[0xd0];
  SkinSprites sprites;                 // +0xd0
  char unknowne8[0x18];
};
