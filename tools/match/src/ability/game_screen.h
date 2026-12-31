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
  void Open(CBaseScreen *screen, const IScreenData &data, float time, const ScreenChange &change);  // 0x75dcf4
};
struct ScreenBounds {
  float left, right, top, bottom;
};
class CGameScreen : public CBaseScreen {
public:
  virtual ~CGameScreen();
  ScreenBounds GetBounds(const int &player) const;  // 0x5c4968, where that player's towers can stand
  char pad8[0x6d8];
  int side;                           // +0x6e0, that this player has
  bool unknown6e4;
  char pad6e5[0x1a3];
  CBaseTower *selected;               // +0x888
};
class CGameHudScreen : public CBaseScreen {
public:
  virtual void vf2() = 0;
  virtual void vf3() = 0;
  virtual void vf4() = 0;
  virtual void vf5() = 0;
  virtual void vf6() = 0;
  virtual void vf7() = 0;
  virtual void vf8() = 0;
  virtual void vf9() = 0;
  virtual void vf10() = 0;
  virtual void vf11() = 0;
  virtual void vf12() = 0;
  virtual void vf13() = 0;
  virtual void vf14() = 0;
  virtual void vf15() = 0;
  virtual void vf16() = 0;
  virtual void vf17() = 0;
  virtual void vf18() = 0;
  virtual void vf19() = 0;
  virtual void vf20() = 0;
  virtual void vf21() = 0;
  virtual void vf22() = 0;
  virtual void vf23() = 0;
  virtual void vf24() = 0;
  virtual void vf25() = 0;
  virtual void vf26() = 0;
  virtual void vf27() = 0;
  virtual void OpenTowerSelection() = 0;           // slot 28
};
class CTowerSelectionScreen : public CBaseScreen {
public:
  virtual ~CTowerSelectionScreen();
  virtual void vf2();
  virtual void vf3();
  virtual void vf4();
  virtual void vf5();
  virtual void vf6();
  virtual void vf7();
  virtual void vf8();
  virtual void vf9();
  virtual void vf10();
  virtual void vf11();
  virtual void vf12();
  virtual void vf13();
  virtual void vf14();
  virtual void vf15();
  virtual void vf16();
  virtual void vf17();
  virtual void vf18();
  virtual void vf19();
  virtual void vf20();
  virtual void vf21();
  virtual void vf22();
  virtual void vf23();
  virtual void vf24();
  virtual void vf25();
  virtual void vf26();
  virtual void vf27();
  virtual void Place(int type, const std::string &icon, Vec2 at);  // slot 28
  // Fires an ability weapon, if the player can pay for it.
  bool TryActivate(CWeapon *weapon, CGameScreen *screen, CGameSystemPointers *systems, const Vec2 &at);  // 0x725c60
};
class CScreenManager {
public:
  CBaseScreen *Find(const std::string &name);      // 0xb70f98
};
struct GameSettings {
  static GameSettings *Get();                      // 0x7a4e2c
  char pad0[0x40];
  int unknown40;
};
CBaseScreen *CreateScreen(const std::string &name, int unknown, CGameSystemPointers *systems);  // 0x59bfd8
