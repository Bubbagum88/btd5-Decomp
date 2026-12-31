// What the player sees of a boss: health bar, abilities and their cooldowns. Class names are in the binary, member names
// are ours.
#pragma once
#include "../transition/transitions.h"
#include "bloon.h"
#include "button.h"
#include "popping.h"
#include "tower.h"
#include "positionable.h"
#include "sprite.h"
#include "bloon_ability.h"
#include "events.h"
#include "text_object.h"

// Object that only cuts off what is outside its size.
namespace BTD5 {
class CScissorObject : public CBasePositionableObject {
public:
  CScissorObject();                            // 0x5110f0
  virtual void Draw(bool pass);
  bool on;                                     // +0xc8
};
}  // namespace BTD5

typedef size_t ShaderId;                       // hash of its name
size_t HashName(const char *name, unsigned basis = 0x811c9dc5, unsigned prime = 0x1000193);  // 0x83d424, FNV-1a
void LoadShader(const std::string &name, const std::string &unknown1 = "", const std::string &unknown2 = "");  // 0x829ba0
void SetUniform(ShaderId shader, const std::string &name, void *value, int size, int kind);  // 0x829d18, takes over `value`

// Icon of an ability, grey from the top down to how much of the cooldown is left.
class CBossAbilityCooldown : public CBasePositionableObject {
public:
  CBossAbilityCooldown(CGameSystemPointers *s, SSpriteInfo *icon, int reward, bool small);
  virtual ~CBossAbilityCooldown();
  virtual void Draw(bool pass);
  virtual void Update(const float &dt);
  float GetHalfHeight() const { return height * 0.5f; }
  void SetProgress(float progress);            // 0x4ca70c
  void ShowCurrency(bool show);                // 0x4ca770

  CGameSystemPointers *systems;                // +0xc8
  CSprite *icon;                               // +0xd0
  CSprite *currency;                           // +0xd8
  BTD5::CScissorObject *clip;                           // +0xe0
  TRANS_ID transition;                         // +0xe8
  float height;                                // +0xec
};

class CRenderableColouredObject : public virtual CBasePositionableObject {
public:
  virtual ~CRenderableColouredObject();
  virtual bool HitTest(Vec2 at, float scale);
  virtual void SetSize(Vec2 s);
  virtual void SetWidth(float width);
  virtual void SetHeight(float height);
  virtual void SetAnchor(int place);
  virtual void SetAnchorY(int place);
  virtual void SetAnchors(int x, int y);

  char pad8[0x18];
};
// Rectangle with a colour for each corner.
class CColouredQuad : public CRenderableColouredObject {
public:
  CColouredQuad(Vec2 at, Vec2 size);           // 0x762194
  void SetColour(const CColour &c, int corner);  // 0x76231c

  CColour colours[5];                          // +0x20
};

std::string ToLower(const std::string &s);     // 0x83c6a8

class CBossHealthBar : public CBasePositionableObject, public CObserver<CBloonPoppedEvent> {
public:
  CBossHealthBar(CGameSystemPointers *s, Vec2 shownAt, Vec2 hiddenAt, const std::string &level, unsigned type);
  virtual ~CBossHealthBar();
  virtual void Draw(bool pass);
  virtual void Update(const float &dt);
  virtual void On(CBloonPoppedEvent *event, bool *stop);
  void Show(bool show, bool force);            // 0x4cc094
  void SetHealth(float part);                  // 0x4cc280, from 0 to 1

  CGameSystemPointers *systems;                // +0xd8
  CBasePositionableObject *bar;                // +0xe0
  CColouredQuad *left, *right;                 // +0xe8, red to yellow and yellow to green
  TRANS_ID moveX, moveY;                       // +0xf8
  CCompoundSprite *frame;                      // +0x100
  CCompoundSprite *armour;                     // +0x108, of the shield ability
  BTD5::CScissorObject *clip;                  // +0x110
  Vec2 shownAt, hiddenAt;                      // +0x118
  bool shown;                                  // +0x128
  CTextObject *level;                          // +0x130
  void *unknown138;
  void *unknown140;
  std::vector<void *> unknown148;
};

// Panel with the abilities of a boss that the player has: four buttons that fire weapons, and one that explains them.
class CBossAbilitiesContainer : public CBasePositionableObject, public IButtonDelegate {
public:
  // `d` gets the clicks too. The weapons go to `t`, a tower that isn't on the map.
  CBossAbilitiesContainer(CGameSystemPointers *s, IButtonDelegate *d, CBaseTower *t, Vec2 shownAt, Vec2 hiddenAt, bool vertical,
                          bool small);
  virtual ~CBossAbilitiesContainer();
  virtual void Draw(bool pass);
  virtual void Update(const float &dt);
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);
  void CreateWeapons();                        // 0x4c7470
  CBasePositionableObject *AddPrice(CSpriteButton *button, CWeapon *weapon);  // 0x4c7908
  void UpdateAllButtons(const float &dt);      // 0x4c83e4
  void Open(bool o);                           // 0x4c8be4
  void SlidePanel(float down, float right) {   // the way that it is laid out
    float to = vertical ? down : right;
    systems->transitions->Set(movePanel, vertical ? panelEnd->GetY() : panelEnd->GetX(), to, 0.3f, TRANSITION_ELASTIC_OUT, 0, true);
  }
  void ShowInfo(bool show);                    // 0x4c8e64
  void UpdatePrices();                         // 0x4c8f08
  void Show(bool show, bool force);            // 0x4c904c

  CGameSystemPointers *systems;                // +0x138
  TRANS_ID moveX, moveY;                       // +0x140
  TRANS_ID movePanel;                          // +0x148
  TRANS_ID pulse;                              // +0x14c
  CBasePositionableObject *root;               // +0x150
  TRANS_ID moveInfo;                           // +0x158
  CSpriteButton *mainButton;                   // +0x160
  CExplodedPoppingObject *abilities;           // +0x168
  CBasePositionableObject *info;               // +0x170
  CSpriteButton *chill, *bane, *blast, *weaken;  // +0x178
  CSpriteButton *infoButton;                   // +0x198
  CBossAbilityCooldown *chillIcon, *baneIcon, *blastIcon, *weakenIcon;  // +0x1a0
  CBasePositionableObject *chillPrice, *banePrice, *blastPrice, *weakenPrice;  // +0x1c0
  CSprite *panel, *panelEnd;                   // +0x1e0
  BTD5::CScissorObject *panelClip, *infoClip;  // +0x1f0
  Vec2 shownAt, hiddenAt;                      // +0x200
  bool shown;                                  // +0x210
  bool open;                                   // +0x211
  bool infoShown;                              // +0x212
  bool closesLater;                            // +0x213, once the explanation is gone
  bool showsInfoLater;                         // +0x214
  bool vertical;                               // +0x215
  CBaseTower *tower;                           // +0x218
  ScopedPtr<CWeapon> chillWeapon, baneWeapon, blastWeapon, weakenWeapon;  // +0x220
  CTextObject *chillPrice2, *banePrice2, *blastPrice2, *weakenPrice2;  // +0x240, "10" agents
  std::vector<CExplodedPoppingObject *> prices;  // +0x260
  CGameScreen *screen;                         // +0x278
  void *unknown280, *unknown288;
};
