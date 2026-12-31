// The list of systems that the game screen hands to everything it makes. The class name is in the binary, members are ours.
#pragma once

class CTextureManager;
class CFileSystem;
class CTowerFactory;
class CBloonFactory;
class CTowerUnlocks;
class CTowerInventory;

struct GameSettings {
  char pad0[0x2c];
  bool normalRewards;          // +0x2c, without it the rewards are doubled
};

class CGameSystemPointers {
public:
  char pad0[8];
  CTextureManager *textures;   // +0x8
  char pad10[0x20];
  CFileSystem *files;          // +0x30
  char pad38[0x20];
  GameSettings *settings;      // +0x58
  char pad60[0xd8];
  CTowerFactory *towerFactory; // +0x138
  char pad140[0x10];
  CBloonFactory *bloonFactory; // +0x150
  char pad158[0x28];
  CTowerUnlocks *unlocks;      // +0x180
  CTowerInventory *inventory;  // +0x188
};
