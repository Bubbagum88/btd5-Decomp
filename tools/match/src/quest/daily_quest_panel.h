// The panel of one daily quest. CDailyQuestInfoPanel is in the binary, member and method names are ours.
#pragma once
#include <vector>
#include <boost/shared_ptr.hpp>
#include "../hud/positionable.h"
#include "../proj/transitions.h"
#include "../hud/sprite_button.h"
#include "../hud/text_object.h"
#include "../hud/screen.h"
#include "../hud/animation_system.h"
#include "../proj/string_helper.h"

// The parts of daily_quest.h used here; its includes clash with the interface's.
class CDailyQuest {
public:
  char unknown0[0x52];
  bool isLong;                                     // +0x52
  char unknown53[0xa0 - 0x53];
  int target;                                      // +0xa0
  bool active;                                     // +0xa4
  bool claimed;                                    // +0xa5
  char unknownA6[2];
  int progress;                                    // +0xa8
  bool IsComplete() const;                         // 0x44d558
};
// A text that grows in letter by letter; screen/track_selection.h has the whole class.
class CBuildingName : public CTextObject {
public:
  void Show();                                     // 0x4ce044
  void Hide();                                     // 0x4cdb44
  void HideLetters();                              // 0x4cd9ec
  bool IsHidden();                                 // 0x4cd8f0
  bool IsShown();                                  // 0x4cd92c
  void SetDelay(float seconds);                    // 0x4ce574, name is a guess
  void SetName(const std::string &name);           // 0x4ce2ac
};
// The progress bar, cut off at its width.
struct SDailyQuestBar {
  char unknown0[0xd0];
  Vec2 size;                                       // +0xd0
  void SetClip(const Vec2 &v) { size = v; }
};
class CDailyQuestManager {
public:
  std::string GetTimeText(CDailyQuest *quest);     // 0x411790
  void GiveReward(CDailyQuest *quest);             // 0x410f10
  std::string GetQuestDisplayName(CDailyQuest *quest);  // 0x4112dc
  std::string GetQuestDescription(CDailyQuest *quest);  // 0x41154c
};
class CParticleEmitter {
public:
  ~CParticleEmitter();                             // 0x81fda4
  void Update(const double &dt);                   // 0x81ff28
};
class CGameSystemPointers {
public:
  char unknown0[8];
  CTextureManager *textures;                       // +0x8
  char unknown10[0x40];
  CTransitions *transitions;                       // +0x50
  char unknown58[0x60];
  CLoc *loc;                                       // +0xb8
  char unknownc0[0x68];
  CDailyQuestManager *quests;                      // +0x128
};
class CDailyQuestInfoPanel : public CBasePositionableObject {
public:
  virtual ~CDailyQuestInfoPanel();                 // 0x4de32c
  virtual void Update(const float &dt);            // 0x4dd5b4
  virtual void SetScale(float s, bool canMirror);  // 0x4dd578
  virtual void OnDeleteChildren();                 // 0x4de4e4
  using CBasePositionableObject::SetScale;

  void Claim();                                    // 0x4de5fc
  void ShowTime();                                 // 0x4dd2b4

private:
  void Fill();                                     // 0x4dc6f8
  void CreateRewards();                            // 0x4db3c4
  void Layout();                                   // 0x4dcefc
  void Animate(float scale, bool canMirror, float delay);  // 0x4dd43c

  CGameSystemPointers *systems;                    // +0xc8
  boost::shared_ptr<CFont> font, smallFont;        // +0xd0
  CBasePositionableObject *rewardHolder;           // +0xf0
  CBuildingName *timeText;                         // +0xf8
  CDailyQuest *quest, *nextQuest;                  // +0x100
  CSpriteButton *claimButton;                      // +0x110
  CTextObject *claimText;                          // +0x118
  CSprite *stamp;                                  // +0x120
  CBasePositionableObject *reward;                 // +0x128
  CBuildingName *status;                           // +0x130
  CCompoundSprite *cup, *check;                    // +0x138
  SDailyQuestBar *bar;                             // +0x148
  CBuildingName *heading, *description;            // +0x150
  char unknown160[8];
  CBasePositionableObject *button;                 // +0x168
  float barWidth;                                  // +0x170
  CBasePositionableObject *owned;                  // +0x178
  std::vector<CParticleEmitter *> emitters;        // +0x180
  std::vector<CBasePositionableObject *> rewards;  // +0x198
  float claimTime;                                 // +0x1b0
  bool hiding;                                     // +0x1b4
  char unknown1b5[3];
  float claimWidth;                                // +0x1b8
  bool changing;                                   // +0x1bc
  TRANS_ID pulse, fade;                            // +0x1c0
  TRANS_ID bounce[4];                              // +0x1c8
  CTransitions *transitions;                       // +0x1d8
  bool claiming;                                   // +0x1e0
};
