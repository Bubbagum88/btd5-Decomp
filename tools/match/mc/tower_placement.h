// The screen on which a player puts a new tower. Class names, TryPlaceTower and the events are in the
// binary, other names are ours.
#pragma once
#include "status_effect.h"
#include "map.h"
#include "tower_manager.h"
#include "path_manager.h"
#include "game_profile.h"
#include "profile.h"
#include <boost/shared_ptr.hpp>
#include <string>
#include <vector>

struct IScreenData {
  virtual ~IScreenData() {}
};
struct ScreenChange {
  ScreenChange(int k) : kind(k) {}
  int kind;
  float unknown4;
};
class CBaseScreen {
public:
  CBaseScreen(const std::string &name);            // 0xb707dc
  virtual ~CBaseScreen();                          // 0xb70978
  virtual void vf2();
  virtual void Init(const IScreenData &data);      // 0xb70b64
  virtual void Uninit();                           // 0xb70dec
  virtual void OnOpened();                         // 0xb70e1c
  virtual void vf6();
  virtual void vf7();                              // 0xb70e34
  virtual void vf8();
  virtual void vf9();
  virtual void vf10();                             // 0xb70ef4
  virtual void vf11();
  virtual void vf12();
  virtual void vf13();
  virtual void vf14();
  virtual void vf15();
  virtual void vf16();
  virtual void Update(const float &dt);            // 0xb7187c
  virtual void Input(const float &dt);             // 0x669f80
  virtual void Draw();                             // 0xa4c7a0
  virtual void vf20();
  virtual void vf21();
  virtual void vf22();
  virtual void vf23();
  virtual void vf24();
  CBaseScreen *Find(const std::string &name);      // 0xb70f98
  void Close(CBaseScreen *screen);                 // 0xb710b4
  void Open(CBaseScreen *screen, const IScreenData &data, const ScreenChange &change, float time);  // 0xb71388

  enum { kOpen = 2 };
  class CTextureManager *textures;                 // +0x8
  char pad10[8];
  class CTouchInput *touch;                        // +0x18
  char pad20[8];
  class CFontManager *fonts;                       // +0x28
  char pad30[8];
  CBaseScreen *screens;                            // +0x38
  char pad40[0xd0];
  unsigned flags;                                  // +0x110
  char pad114[0x24];
  int state;                                       // +0x138
  char pad13c[0x1c];
};
class CBloonsBaseScreen : public CBaseScreen {
public:
  CBloonsBaseScreen(const std::string &name, BattleSystems *s) : CBaseScreen(name), systems(s) {}
  virtual ~CBloonsBaseScreen() {}
  virtual void Init(const IScreenData &data);
  virtual void Uninit();
  BattleSystems *systems;                          // +0x158
  std::vector<void *> unknown160;
  boost::shared_ptr<void> font;                    // +0x178
};
CBaseScreen *CreateScreen(const std::string &name, int device, BattleSystems *systems);  // 0xa4cb2c

class CGameScreen : public CBaseScreen {
public:
  void RemoveGhost();                              // 0x9e8080, name guessed

  char pad158[0x38c];
  int mode;                                        // +0x4e4, 3 = towers cost nothing
  char pad4e8[0x50];
  int unknown538;
  bool contested;                                  // +0x53c
  char pad53d[0x3f];
  int side;                                        // +0x57c
  bool unknown580;
  char pad581[0x107];
  CMap *map;                                       // +0x688
  CGameRules *rules;                               // +0x690
  struct SGameSetup *setup;                        // +0x698
  CGameProfile *profile;                           // +0x6a0
};

class CSpriteButton;
class IButtonDelegate {
public:
  IButtonDelegate();                               // 0xb6b738
  virtual ~IButtonDelegate();                      // 0xb6b774
  virtual void OnButton(CSpriteButton *button);
  virtual void vf3();
  virtual void vf4();
  virtual void vf5();
  virtual void vf6();
  virtual void vf7();
  char pad8[0x68];
};
class CBaseButton {
public:
  virtual ~CBaseButton();
  virtual void button_vf2();
  virtual void button_vf3();
  virtual void button_vf4();
  virtual void button_vf5();
  virtual void button_vf6();
  virtual void button_vf7();
  virtual void button_vf8();
  virtual void button_vf9();
  virtual void button_vf10();
  virtual void InputButton(const float &dt);
  virtual void AddDelegate(void *delegate);
  virtual void button_vf13();
  virtual void button_vf14();
  virtual void button_vf15();
  virtual void button_vf16();
  virtual void button_vf17();
  virtual void button_vf18();
  virtual void button_vf19();
  virtual void DrawButton(int pass);
  char pad8[0x100];
};
class CSpriteButton : public CBaseButton, public CBasePositionableObject {
public:
  virtual ~CSpriteButton();
};

class CTowerPlacementDone : public IEvent {
public:
  CTowerPlacementDone(CBaseTower *t, bool p) : tower(t), placed(p) {}
  CBaseTower *tower;                               // +0x8
  bool placed;                                     // +0x10
};
class CCloseGameScreensEvent : public IEvent {};
class CWonGameEvent : public IEvent {};
class CBeatBossEvent : public IEvent {};
struct SManualTargetData : public IScreenData {
  SManualTargetData(CBaseTower *t) : tower(t), unknown10(false) {}
  CBaseTower *tower;                               // +0x8
  bool unknown10;
};
// Objects that go when they are done.
class CEffectList {
public:
  void Add(CBasePositionableObject *o);            // 0x8a9074
  void Update(const float &dt);                    // 0x8a9128
  void Draw();                                     // 0x8a9254
};

inline bool IsBetween(float v, float a, float b) { return (a < b ? a : b) < v && v <= (a > b ? a : b); }

class CTowerPlacementScreen : public CBloonsBaseScreen,
                              public IButtonDelegate,
                              public CObserver<CCloseGameScreensEvent>,
                              public CObserver<CLostGameEvent>,
                              public CObserver<CWonGameEvent>,
                              public CObserver<CBeatBossEvent> {
public:
  CTowerPlacementScreen(BattleSystems *s);         // 0xaffea8
  virtual ~CTowerPlacementScreen() {}              // 0xb044fc
  // Uninit stands first so that the vtable is made where it is defined: Init isn't matched yet.
  virtual void Uninit();                           // 0xb024b8
  virtual void Init(const IScreenData &data);      // 0xb0028c
  virtual void OnOpened();                         // 0xb01378
  virtual void vf7();                              // 0xb03a04
  virtual void vf10();                             // 0xb044d8
  virtual void Update(const float &dt);            // 0xb038e0
  virtual void Input(const float &dt);             // 0xb027a8
  virtual void Draw();                             // 0xb02560
  virtual void OnButton(CSpriteButton *button);    // 0xb0390c
  virtual void On(CCloseGameScreensEvent *event, bool *stop);  // 0xb04350
  virtual void On(CLostGameEvent *event, bool *stop);          // 0xb043a4
  virtual void On(CBeatBossEvent *event, bool *stop);          // 0xb043fc
  virtual void On(CWonGameEvent *event, bool *stop);           // 0xb043d0

  void AddForbidden(const FloatRect &area);        // 0xb01194
  void Follow(bool fits);                          // 0xb011c4, the mouse
  bool Take(CBaseTower *t);                        // 0xb013d0, whether it was free
  void Place(CBaseTower *t, bool free);            // 0xb01544
  bool Cancel();                                   // 0xb02d44
  void Drag(bool fits);                            // 0xb03068, with a finger
  void TryPlaceTower(bool fits, CMapMaskModifier *const on);  // 0xb032c4
  bool Buy(CBaseTower *t);                         // 0xb03a28
  bool CanPay(CBaseTower *t);                      // 0xb04428

  // Spikes and pineapples lie on the track, and one follows the other.
  bool HasTrash() const {
    if (!tower || (at.x >= 0 && at.y >= 0)) return false;
    if (tower->type == kRoadSpikes || tower->type == kExplodingPineapple || tower->type == kRedHotSpikes) return true;
    if (GetScreenSize().device == 1) return false;
    if (GetScreenSize().device == 0 && GetScreenSize().width / GetScreenSize().scale >= GetScreenSize().wideWidth) return false;
    return true;
  }
  bool IsFree(const CBaseTower *t) const { return game->mode == 3 || systems->mode->GetFreeTowers(t->type) != 0; }
  // Whether the battle has a number of them.
  bool IsLimited(const CBaseTower *t) const { return systems->mode->GetFreeTowers(t->type) != 0 || systems->mode->IsInPool(t->type); }
  bool IsLeft(const CBaseTower *t) const { return systems->mode->GetFreeTowers(t->type) != 0 || systems->mode->GetInPool(t->type) != 0; }
  bool Fits(CMapMaskModifier **on) const {
    for (size_t i = 0; i < forbidden.size(); ++i)
      if (IsInRect(tower->GetPosition(), forbidden[i])) return false;
    return map->Fits(tower, on);
  }
  enum : unsigned long {
    kRoadSpikes = 1ul << 19, kExplodingPineapple = 1ul << 20, kRedHotSpikes = 1ul << 39,
    kTrackTower56 = 1ul << 56, kTrackTower57 = 1ul << 57
  };

  CGameScreen *game;                               // +0x238
  CBaseTower *tower;                               // +0x240, that is being placed
  CVec2 at;                                         // +0x248, where it goes at once, or -1
  CMap *map;                                       // +0x250
  std::string type;                                // +0x258
  std::string unknown270;
  CSpriteButton *confirm, *cancel, *trash;         // +0x288
  bool dragging;                                   // +0x2a0, by its distance to the finger
  CVec2 last;                                       // +0x2a4, the finger
  bool moved;                                      // +0x2ac
  bool placesAtOnce;                               // +0x2ad
  bool usesButtons;                                // +0x2ae
  std::vector<FloatRect> forbidden;                // +0x2b0
  FloatRect trashArea;                             // +0x2c8
  bool wasInside;                                  // +0x2d8
  char pad2d9[7];
  bool unknown2e0, opensUpgrades;                  // +0x2e0
  boost::shared_ptr<CEffectList> effects;          // +0x2e8
};
