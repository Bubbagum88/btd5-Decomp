// The boss event's pop-up in the menus and what it needs. The class names are in the binary, most member names are ours.
#pragma once
#include <boost/shared_ptr.hpp>
#include "../ability/json_wrapper.h"
#include "../ability/button.h"
#include "../ability/colour.h"
#include "../ability/text_object.h"
#include "../ability/game_rules.h"
#include "../ability/tower_manager.h"
#include "../spawner/base_screen.h"
#include "boss_manager.h"
#include "game_packet.h"
#include "profile.h"

// The look of a pop-up: its text, colours and textures. Only what is copied is known.
struct SPopupStyle {
  boost::shared_ptr<CFont> font;
  CRGBA colour;                                    // +0x10
  float unknown14[4];
  std::string sheet, sprite;                       // +0x28
  void *unknown58;
  int unknown60;
};
// Buttons with a sprite and text.
class CMainButton : public CSpriteButton {
public:
  CMainButton(CTouchInput *touch, IButtonDelegate *delegate, const std::string &name, std::string text, SSpriteInfo *info,
              void *unknown, SPopupStyle style);   // 0x4ea304
  CTextObject *AddText(boost::shared_ptr<CFont> font, std::string text, CRGBA colour, Vec2 at);  // 0x4eac78
  void SetEnabled(bool on);                        // 0x4ead30
  char pad240[0x2e0 - 0x240];
};

struct SColour4f {
  float r, g, b, a;
};
class CPopupScreenBase : public CBloonsBaseScreen, public IButtonDelegate {
public:
  CPopupScreenBase(const std::string &name, CGameSystemPointers *s);  // 0x69f604
  virtual ~CPopupScreenBase();                     // 0x69f808
  virtual void LoadAssets();                       // 0x69fb80
  virtual void Init(IScreenData *data);            // 0x69fc44
  virtual void Uninit();                           // 0x6a4f9c
  virtual void Show();                             // 0x6a4480
  virtual void OnRefresh();                        // 0x6a5e50
  virtual void OnCovered(CBaseScreen *other, bool hide);  // 0x6a4e8c
  virtual void Update(const float &dt);            // 0x6a5154
  virtual void UpdateInput(const float &dt);       // 0x6a5080
  virtual void Draw();                             // 0x6a5bf4
  virtual void popup25();
  virtual void popup26();
  virtual void popup27();
  virtual void popup28();
  virtual void popup29();
  virtual void popup30();
  virtual void popup31();
  virtual void popup32();
  virtual void popup33();

  void ClosePopup();                               // 0x6a4850
  void ShowAllButtons();                           // 0x6a4e8c
  void AddCloseButton(int kind, std::string name);  // 0x6a3394
  void SetLayout(bool a, bool b, bool c, float z); // 0x6a3f20, not traced
  void Add(CBasePositionableObject *object, void *unknown, bool a, bool b);  // 0x6a2c28, not traced
  static void ResetCount();                        // 0x6a5e30, a number shared by all pop-ups

  int unknown1f8;
  bool unknown1fc, unknown1fd;
  char pad1fe[0x2a8 - 0x1fe];
  int popupState;                                  // +0x2a8, 2 = open
  char pad2ac[0x12];
  bool unknown2be;
  // Not an array: the thunks of the classes on top of this address their fields as if there were single members here.
  void *unknown2c0, *unknown2c8, *unknown2d0, *unknown2d8, *unknown2e0, *unknown2e8, *unknown2f0, *unknown2f8;
  void *unknown300, *unknown308, *unknown310, *unknown318, *unknown320, *unknown328, *unknown330, *unknown338;
  CBaseButton *closeButton;                        // +0x340
  char pad348[0x378 - 0x348];
  SPopupStyle style;                               // +0x378
  char pad3e0[0x400 - 0x3e0];
};

struct SBossFightPopUpData : public IScreenData {
  SBossFightPopUpData(const std::string &id, bool unknown);
  virtual ~SBossFightPopUpData() {}
  std::string eventId;                             // +0x8
  bool unknown20;
};
class CRewardItem : public CBasePositionableObject {  // a picture with a number
public:
  CRewardItem(CGameSystemPointers *systems, CSprite *picture, boost::shared_ptr<CFont> font, SColour4f colour, int count,
              const std::string &format, void *unknown, int place, bool unknown2);  // 0x5107d4
  char padc8[0x120 - 0xc8];
};

class CBossFightPopUp : public CPopupScreenBase {
public:
  CBossFightPopUp(CGameSystemPointers *s);         // 0x60b0e8
  virtual ~CBossFightPopUp();                      // 0x60b1b0
  virtual void LoadAssets();
  virtual void Init(IScreenData *data);            // 0x60b2f0
  virtual void Uninit();                           // 0x60e388
  virtual void Show();
  virtual void OnBack();                           // 0x60e3a0
  virtual void OnCovered(CBaseScreen *other, bool hide);  // 0x60ee7c
  virtual void Update(const float &dt);            // 0x60e2e4
  virtual void UpdateInput(const float &dt);
  virtual void Draw();
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x60e3f8

  void DisplayRewards(float y);                    // 0x60cf44
  void UpdateFightButton() {
    bool waiting = Bosses()->IsWaiting();
    canFight = !waiting;
    waitingText->SetVisible(waiting);
    fightButton->SetVisible(canFight);
    fightButton->SetEnabled(canFight);
    fightButton->SetDisabled(!canFight);
  }
  CBossManager *Bosses() const { return (CBossManager *)systems->boss; }
  bool UpdateTime();                               // 0x60d968
  void ShowMapName(std::string map);               // 0x60da88
  void BuildGamePacket();                          // 0x60e4c4
  void AddReward(std::string sheet, std::string sprite, int count, std::string format, SColour4f colour,
                 int place);                       // 0x60ee88

  std::string eventId;                             // +0x400
  CMainButton *fightButton;                        // +0x418
  CTextObject *fightText;                          // +0x420
  CTextObject *infoText;                           // +0x428, stays empty
  CTextObject *timeText;                           // +0x430
  CTextObject *waitingText;                        // +0x438
  CTextObject *mapName;                            // +0x440
  CSprite *stopwatch;                              // +0x448
  CBasePositionableObject *rewardRoot;             // +0x450
  std::vector<CRewardItem *> rewards;              // +0x458
  int rewardCount;                                 // +0x470
  float timer;                                     // +0x474
  bool canFight;                                   // +0x478
  float updateEvery;                               // +0x47c, seconds
};
