// The screen of a battle and the screens that open over it. Class names are in the binary, other
// names are ours.
#pragma once
#include "status_effect.h"
#include <string>

struct IScreenData {
  virtual ~IScreenData() {}
};
struct SInGameTowerSelectionData : public IScreenData {
  SInGameTowerSelectionData(CBaseTower *const &t, CWeapon *const &w) : tower(t), weapon(w) {}
  CBaseTower *tower;                  // +0x8
  CWeapon *weapon;                    // +0x10
};
class COverclockTowerTask;
struct STowerTargetScreenData : public IScreenData {
  STowerTargetScreenData(CBaseTower *const &t, COverclockTowerTask *k) : tower(t), task(k) {}
  CBaseTower *tower;                  // +0x8
  COverclockTowerTask *task;          // +0x10
};

// How the screens change.
struct ScreenChange {
  ScreenChange(int k) : kind(k) {}
  int kind;
  float unknown4;
};
class CBaseScreen {
public:
  virtual ~CBaseScreen();
  void Open(CBaseScreen *screen, const IScreenData &data, const ScreenChange &change, float time);  // 0xb71388
};
class CGameScreen : public CBaseScreen {
public:
  virtual ~CGameScreen();
  char pad8[0x574];
  int side;                           // +0x57c, that this player has
  char pad580[0x1e0];
  CBaseTower *selected;               // +0x760
};
class CScreenManager {
public:
  CBaseScreen *Find(const std::string &name);      // 0xb70f98
};
struct GameSettings {
  static GameSettings *Get();                      // 0xbbfe2c
  char pad0[0x40];
  int unknown40;
};
CBaseScreen *CreateScreen(const std::string &name, int unknown, BattleSystems *systems);  // 0xa4cb2c
