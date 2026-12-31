// The panel of one daily quest. CDailyQuestInfoPanel is in the binary, member and method names are ours.
#pragma once
#include <vector>
#include <boost/shared_ptr.hpp>
#include "../hud/positionable.h"
#include "../proj/transitions.h"

class CFont;
class CDailyQuest {
public:
  char unknown0[0xa4];
  bool unknownA4;
};
// A text that grows in letter by letter; screen/track_selection.h has the whole class.
class CBuildingName : public CBasePositionableObject {
public:
  void Show();                                     // 0x4ce044
  void Hide();                                     // 0x4cdb44
  bool IsHidden();                                 // 0x4cd8f0
  bool IsShown();                                  // 0x4cd92c
  void SetDelay(float seconds);                    // 0x4ce574, name is a guess
  void SetName(const std::string &name);           // 0x4ce2ac
};
class CDailyQuestManager {
public:
  std::string GetTimeText(CDailyQuest *quest);     // 0x411790
  void GiveReward(CDailyQuest *quest);             // 0x410f10
};
class CParticleEmitter {
public:
  ~CParticleEmitter();                             // 0x81fda4
  void Update(const double &dt);                   // 0x81ff28
};
class CGameSystemPointers {
public:
  char unknown0[0x50];
  CTransitions *transitions;                       // +0x50
  char unknown58[0xd0];
  CDailyQuestManager *quests;                      // +0x128
};
// Its drawn object is its second base; the first is not traced.
struct SDailyQuestLabelBase {
  virtual void Unknown();
  char unknown8[0x100];
};
struct SDailyQuestLabel : SDailyQuestLabelBase, CBasePositionableObject {};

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
  void Layout();                                   // 0x4dcefc
  void Animate(float scale, bool canMirror, float delay);  // 0x4dd43c

  CGameSystemPointers *systems;                    // +0xc8
  boost::shared_ptr<CFont> font, smallFont;        // +0xd0
  char unknownF0[8];
  CBuildingName *timeText;                         // +0xf8
  CDailyQuest *quest, *nextQuest;                  // +0x100
  SDailyQuestLabel *label;                         // +0x110
  char unknown118[8];
  CBasePositionableObject *title;                  // +0x120
  CBasePositionableObject *reward;                 // +0x128
  CBuildingName *status;                           // +0x130
  CBasePositionableObject *frame, *icon;           // +0x138
  char unknown148[8];
  CBuildingName *heading, *description;            // +0x150
  char unknown160[8];
  CBasePositionableObject *button;                 // +0x168
  char unknown170[8];
  CBasePositionableObject *owned;                  // +0x178
  std::vector<CParticleEmitter *> emitters;        // +0x180
  std::vector<CBasePositionableObject *> rewards;  // +0x198
  float claimTime;                                 // +0x1b0
  bool hiding;                                     // +0x1b4
  char unknown1b5[7];
  bool changing;                                   // +0x1bc
  TRANS_ID pulse, fade;                            // +0x1c0
  TRANS_ID bounce[4];                              // +0x1c8
  CTransitions *transitions;                       // +0x1d8
  bool claimed;                                    // +0x1e0
};
