// The list of systems that the game screen hands to everything it makes. The class name is in the binary, members are ours.
#pragma once
#include <string>

class CTextureManager;
class CBloonManager;
class CTowerManager;
class CPathManager;
class CGameRules;
class CFileSystem;
class CTowerFactory;
class CBloonFactory;
class CTowerUnlocks;
class CGameProfile;
class CMap;

struct RewardSettings {
  char pad0[0x2c];
  bool normalRewards;          // +0x2c, without it the rewards are doubled
};

// Names are ours.
struct SAppInfo {
  char pad0[0x11c];
  int version;                 // +0x11c, 10000 * major + 100 * minor + patch
  std::string versionName;
};

class CGameSystemPointers {
public:
  char pad0[8];
  CTextureManager *textures;   // +0x8
  char pad10[0x10];
  SAppInfo *app;               // +0x20
  char pad28[8];
  CFileSystem *files;          // +0x30
  char pad38[0x20];
  RewardSettings *settings;      // +0x58
  char pad60[0x80];
  CBloonManager *bloons;       // +0xe0
  char pade8[8];
  CTowerManager *towers;       // +0xf0
  char padf8[8];
  CPathManager *paths;         // +0x100
  char pad108[0x30];
  CTowerFactory *towerFactory; // +0x138
  char pad140[0x10];
  CBloonFactory *bloonFactory; // +0x150
  char pad158[0x28];
  CTowerUnlocks *unlocks;      // +0x180
  CGameProfile *gameProfile;  // +0x188
  CGameRules *rules;           // +0x190
  CMap *map;                   // +0x198
};
