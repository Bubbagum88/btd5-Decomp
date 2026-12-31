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
#include <map>
#include "../proj/string_helper.h"

// The prize of a quest; screen/game_screen.h has the whole class.
class CGameRewardData {
public:
  typedef std::map<unsigned long, unsigned> Counts;
  unsigned monkeyMoney, tokens, multiplier, multiplierHours;
  int specialItem;                                 // +0x10
  Counts agents, towers;                           // +0x18
};
class CPlayerProfileV1 {
public:
  bool HasUpgrade(const std::string &id) const;    // 0x476008
  bool HasRewardMultiplier();                      // 0x4a62e4
  int GetRewardMultiplier();                       // 0x4a6334
};
std::string ToLower(const std::string &s);         // 0x83c6a8
// The parts of screen/flag_string_convertor.h used here; its string helper clashes.
class CFlagStringConvertor {
public:
  enum Kind { kFlags = 0, kNumbers = 1 };
  struct tCategory {
    Kind kind;
    std::vector<std::string> names;                 // +0x8
  };
  typedef std::map<unsigned, tCategory> Categories;
  virtual ~CFlagStringConvertor() {}
  const tCategory *GetCategoryPtr(unsigned category) const;  // 0x37f5b4
  Categories categories;
};
class CTowerFactory {
public:
  char unknown0[0x80];
  CFlagStringConvertor names;                      // +0x80
};
// The parts of daily_quest.h used here; its includes clash with the interface's.
class CDailyQuest {
public:
  char unknown0[0x52];
  bool isLong;                                     // +0x52
  char unknown53[5];
  CGameRewardData reward;                          // +0x58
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
// The parts of screen/particles.h used here; its sprite header clashes with the interface's.
float ToRadians(const float &degrees);             // 0x821eec
namespace PARTICLES {
class CParticleModifier {
public:
  virtual ~CParticleModifier() {}
  virtual void vf2() {}
};
class CFadeWithGrav : public CParticleModifier {
public:
  virtual void vf2();
  Vec2 gravity;
};
}
class CParticleEmitter {
public:
  CParticleEmitter(const Vec2 &position, SSpriteInfo *sprite, void *unknown);  // 0x81fc08
  ~CParticleEmitter();                             // 0x81fda4
  void Update(const double &dt);                   // 0x81ff28
  void SetOwner(CBasePositionableObject *s) { owner = s; }
  void SetCount(int n) { count = n; }
  void SetAngle(const float &degrees, const float &spread) {
    angle = ToRadians(degrees);
    angleSpread = ToRadians(spread);
    unknownd0 = true;
  }
  void SetLife(const float &v, const float &spread) { life = v; lifeSpread = spread; }
  void SetUnknown78(const float &v, const float &spread) { unknown78 = v; unknown7c = spread; }
  inline void Add(PARTICLES::CParticleModifier *m) { modifiers.push_back(m); }
  void SetEnds(bool on, float seconds) {
    ends = on;
    duration = seconds;
  }

private:
  char pad0[0x10];
  bool ends;                                       // +0x10
  float duration;                                  // +0x14
  char pad18[0x14];
  int count;                                       // +0x2c
  char pad30[0x10];
  std::vector<PARTICLES::CParticleModifier *> modifiers;  // +0x40
  char pad58[0x18];
  float life, lifeSpread;                          // +0x70
  float unknown78, unknown7c;
  char pad80[0x38];
  float angle, angleSpread;                        // +0xb8
  char padc0[0x10];
  bool unknownd0;                                  // +0xd0
  char padd1[0x17];
  CBasePositionableObject *owner;                  // +0xe8
  char padf0[8];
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
  char unknown130[8];
  CTowerFactory *towerFactory;                     // +0x138
  char unknown140[0x40];
  CPlayerProfileV1 *profile;                       // +0x180
};
class CDailyQuestInfoPanel : public CBasePositionableObject {
public:
  virtual ~CDailyQuestInfoPanel();                 // 0x4de32c
  virtual void Update(const float &dt);            // 0x4dd5b4
  virtual void SetScale(float s, bool canMirror);  // 0x4dd578
  virtual void OnDeleteChildren();                 // 0x4de4e4
  using CBasePositionableObject::SetScale;

  void Claim();                                    // 0x4de5fc
  void AddSparkle(CBasePositionableObject *on);    // 0x4de098
  // An icon from the quest icons, with its amount and the amount's own icon.
  CBasePositionableObject *CreateRewardIcon(std::string icon, std::string amount, std::string prefix);  // 0x4dda98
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
  PARTICLES::CFadeWithGrav *sparkle;               // +0x178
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
