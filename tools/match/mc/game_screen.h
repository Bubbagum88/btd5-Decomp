// The screen of a battle and the screens that open over it. Class names are in the binary, other
// names are ours.
#pragma once
#include "status_effect.h"
#include "map.h"
#include "game_profile.h"
#include "game_setup.h"
#include "battle_setup.h"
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
  void Close(CBaseScreen *screen);    // 0xb710b4
  void Open(CBaseScreen *screen, const IScreenData &data, const ScreenChange &change, float time);  // 0xb71388

  CTextureManager *textures;          // +0x8
  char pad10[0x28];
  class CScreenManager *screens;      // +0x38
  char pad40[0x10];
  class CParticles *particles;        // +0x50
  char pad58[8];
  class CUserService *user;           // +0x60
  char pad68[0xa8];
  unsigned flags;                     // +0x110
};
class CBloonPoppedEvent;
class CRoundStartedEvent;
class CRoundEndedEvent;
// Shows which bloon the player chose. The name is ours.
class CTargetMark : public CBasePositionableObject {
public:
  void *unknownc8;
  bool shown;                         // +0xd0
};
class CGameScreen : public CBaseScreen {
public:
  virtual ~CGameScreen();
  virtual void HandleEvent(CBloonPoppedEvent *event, bool &stop);   // 0xae3968, its slot isn't traced
  virtual void HandleEvent(CRoundStartedEvent *event, bool &stop);  // 0xae34a4
  virtual void HandleEvent(CRoundEndedEvent *event, bool &stop);    // 0xae1c4c

  void ResetGame();                   // 0xad80e4
  void LoadMap(std::string name, int unknown, bool resumed, bool reversed);  // 0xad8b54
  void SetupGameRules(const SGameScreenPacket &packet);  // 0xad8f08
  void MakeProfile();                 // 0xad93cc
  void OpenHud(const SGameScreenPacket &packet);  // 0xad96d8
  void StartMusic();                  // 0xad979c

  GameSystems *Game() const { return reinterpret_cast<GameSystems *>(systems); }  // the same object with other members

  RoundManager *Rounds() const { return reinterpret_cast<RoundManager *>(systems->rounds); }

  char pad118[0x40];
  BattleSystems *systems;             // +0x158
  char pad160[0x370];
  bool ready;                         // +0x4d0
  bool reversed;                      // +0x4d1
  SGameScreenPacket packet;           // +0x4d8
  char pad610[8];
  float speed;                        // +0x618, 4 while fast forward is on
  bool fast;                          // +0x61c
  bool wasFast;                       // +0x61d, starts fast forward with the round
  bool keepsFast;                     // +0x61e
  bool over;                          // +0x61f
  bool losesLives;                    // +0x620, after some time
  float livesTimer;                   // +0x624
  char pad628[0x20];
  float cooldownScale;                // +0x648
  char pad64c[0xc];
  bool bossBattle;                    // +0x658
  bool bossDead;                      // +0x659
  bool roundRuns;                     // +0x65a
  char pad65b[0x1d];
  CVec2 mapOffset;                    // +0x678
  CBasePositionableObject *frame;     // +0x680, holds the picture beside the map on wide screens
  CMap *map;                          // +0x688
  CGameRules *rules;                  // +0x690
  SGameSetup *setup;                  // +0x698
  std::unique_ptr<CGameProfile> profile;  // +0x6a0
  char pad6a8[8];
  CBloon *target;                     // +0x6b0
  CCompoundSprite *bossDeath;         // +0x6b8
  char pad6c0[8];
  CCompoundSprite *bossDeathSprite;   // +0x6c8
  char pad6d0[8];
  CTargetMark *targetMark;            // +0x6d8
  int pad6e0;
  unsigned bossType;                  // +0x6e4
  char pad6e8[0x18];
  std::vector<CBasePositionableObject *> objects;  // +0x700
  std::vector<class CParticleEmitter *> emitters;  // +0x718
  char pad730[0x28];
  int effect;                         // +0x758
  unsigned popups;                    // +0x75c
  CBaseTower *crateTower;             // +0x760, builds what the player gets from supply crates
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
  virtual void Place(int type, const std::string &icon, CVec2 at);  // slot 28
};
class CScreenManager {
public:
  CBaseScreen *Find(const std::string &name);      // 0xb70f98
};
struct GameSettings {
  static GameSettings *Get();                      // 0xbbfe2c
  int width, height;
  char pad8[0x24];
  float scale;                                     // +0x2c, from the units of the game's files
  char pad30[0x10];
  int unknown40;                                   // 0 = phone, 1 = iPad
  char pad44[8];
  int wideWidth;                                   // +0x4c
};
CBaseScreen *CreateScreen(const std::string &name, int unknown, BattleSystems *systems);  // 0xa4cb2c
