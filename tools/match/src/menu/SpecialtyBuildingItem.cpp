// MATCH 0x5157bc _ZN22CSpecialtyBuildingItemC2EP23CBasePositionableObjectRKN5boost10shared_ptrI5CFontEERKNSt6__ndk112basic_stringIcNS8_11char_traitsIcEENS8_9allocatorIcEEEEP14SSpecialtyInfoS7_S1_P19CGameSystemPointersP15IButtonDelegate
// MATCH 0x5177dc __cxx_global_array_dtor
// MATCH 0x517900 __cxx_global_array_dtor.20
// MATCH 0x517a24 __cxx_global_array_dtor.42
// MATCH 0x516c8c _ZThn296_N22CSpecialtyBuildingItemD1Ev
// MATCH 0x516cac _ZThn296_N22CSpecialtyBuildingItemD0Ev
// MATCH 0x5177bc _ZThn296_N22CSpecialtyBuildingItem8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x516af8 _ZN22CSpecialtyBuildingItemD2Ev
// MATCH 0x516c94 _ZN22CSpecialtyBuildingItemD0Ev
// MATCH 0x516cc8 _ZN22CSpecialtyBuildingItem16OnDeleteChildrenEv
// MATCH 0x516d10 _ZN22CSpecialtyBuildingItem4DrawEb
// MATCH 0x516e3c _ZN22CSpecialtyBuildingItem12OnTransitionEi
// MATCH 0x516e50 _ZN22CSpecialtyBuildingItem5BuiltEv
// MATCH 0x517050 _ZN22CSpecialtyBuildingItem6UpdateERKf
// MATCH 0x5172d4 _ZN22CSpecialtyBuildingItem14DisableButtonsEb
// NEAR 0x517310 _ZN22CSpecialtyBuildingItem4vf49Ev
// MATCH 0x51779c _ZN22CSpecialtyBuildingItem8OnButtonEP11CBaseButtonRK12SButtonEvent
// The building's card in the specialty building list. Member names are ours.
#include <algorithm>
#include <string>
#include <vector>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../constants/sound_names.h"
#include "../constants/link_error.h"
#include "../constants/link_names.h"
#include "../hud/card.h"
#include "../hud/colour.h"
#include "../hud/particles.h"
#include "../hud/systems.h"
#include "../hud/text_object.h"
#include "../transition/transitions.h"

extern const CColour kColourLocked;                // 0xb85200, name is a guess
extern const CColour kColourCardTitle;                 // 0xb851f4, name is a guess
extern const CColour kColourSparkle;               // 0xb85210, name is a guess
std::string FormatNumber(int number, const std::string &separator);  // 0x83d148

struct SSpecialtyInfo {
  char pad0[0x18];
  std::string name;                                // +0x18, number of its text
  char pad30[0x80 - 0x30];
  std::vector<unsigned> prices;                    // +0x80, in Monkey Money, one for each tier
};

static inline float Sub(float a, float b) { return a - b; }
// Where light i is on the bar, from the bar's middle.
static inline float Along(float half, float gap, CSprite *light, int i) {
  return gap + ((gap + light->GetScaledWidth()) * i - (half + -2.0f));
}
static inline Vec2 Shift(const Vec2 &at, const Vec2 &by) { return Vec2(by.x + at.x, at.y + by.y); }
static inline Vec2 Flat(const Vec3 &v) { return Vec2(v.x, v.y); }

#define SAFE_DELETE(p) \
  if (p) {             \
    delete p;          \
    p = 0;             \
  }

static inline void SetShown(CSpriteButton *button, bool on) { button->visible = on; }

class CSpecialtyBuildingItem : public CCard, public IButtonDelegate {
public:
  CSpecialtyBuildingItem(CBasePositionableObject *art, const boost::shared_ptr<CFont> &unused, const std::string &name,
                         SSpecialtyInfo *info, const boost::shared_ptr<CFont> &font, CBasePositionableObject *background,
                         CGameSystemPointers *systems, IButtonDelegate *delegate);  // 0x5157bc
  virtual ~CSpecialtyBuildingItem();               // 0x516af8
  virtual void Draw(bool withChildren);            // 0x516d10
  virtual void Update(const float &dt);            // 0x517050
  virtual void OnDeleteChildren();                 // 0x516cc8
  virtual void vf49();                             // 0x517310
  virtual void DisableButtons(bool on);            // 0x5172d4
  virtual void OnTransition(TRANS_ID id);          // 0x516e3c
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x51779c
  void Built();                                    // 0x516e50, name is a guess

  CBasePositionableObject *art;                    // +0x198
  std::string name;                                // +0x1a0
  SSpecialtyInfo *info;                            // +0x1b8
  CTextObject *title;                              // +0x1c0
  CCompoundSprite *label;                          // +0x1c8
  CSprite *icons[4];                               // +0x1d0
  CSpriteButton *infoButton, *upgradeButton;       // +0x1f0
  CSprite *upgraded;                               // +0x200
  CTextObject *upgradeText;                        // +0x208
  CTextObject *cost;                               // +0x210
  CSpriteButton *buildButton;                      // +0x218
  CGameSystemPointers *pointers;                   // +0x220
  IButtonDelegate *owner;                          // +0x228
  bool unknown230, flipping;                       // +0x230
  CParticleEmitter *sparks, *burst;                // +0x238
  PARTICLES::CFadeWithGrav *fade;                  // +0x248
  std::vector<TRANS_ID> flips;                     // +0x250
  std::vector<CSprite *> flipped;                  // +0x268
  CTransitions *transitions;                       // +0x280
};

CSpecialtyBuildingItem::CSpecialtyBuildingItem(
    CBasePositionableObject *art, const boost::shared_ptr<CFont> &unused, const std::string &name, SSpecialtyInfo *info,
    const boost::shared_ptr<CFont> &font, CBasePositionableObject *background, CGameSystemPointers *systems,
    IButtonDelegate *delegate)
    : CCard(background, systems), art(art), name(name), info(info), pointers(systems), owner(delegate),
      unknown230(false), flipping(false), sparks(0), burst(0), fade(0), transitions(systems->transitions) {
  if (this->art) this->art->SetParent(this);
  title = new CTextObject(Vec2(0, 0), font, pointers->loc->GetText(this->info->name, 0));
  title->SetAnchors(0, 4);
  title->SetWrapping(this->background->GetScaledWidth() - 48.0f, true);
  title->SetParent(this);
  title->MoveTo(Vec2(0, 20.0f));
  title->SetColour(kColourCardTitle, 0);

  label = new CCompoundSprite(
      Vec2(0, 0), pointers->textures->GetCompoundSprite("Assets/JSON/UILayout/", "card_upgrade_bar.json", true), 0);
  label->SetY(50.0f);
  label->SetParent(this);

  SSpriteInfo *bar = pointers->textures->GetSpriteInfoPtr("newshared", "newshared_xp_full");
  float gap = (label->GetScaledWidth() - 4.0f - bar->width * 4.0f) / 5.0f;
  for (int i = 0; i < 4; ++i) {
    icons[i] = new CSprite(0, 0, bar, false);
    icons[i]->SetAnchor(1);
    icons[i]->MoveTo(Shift(label->GetPosition(), Vec2(Along(label->halfSize.x, gap, icons[i], i), 0)));
    icons[i]->SetParent(this);
  }

  upgradeButton = new CSpriteButton(pointers->input, "State",  Vec2(0, 0),
                                    pointers->textures->GetSpriteInfoPtr("newshared", "newshared_button_wide"), true);
  upgradeButton->AddDelegate(SButtonDelegate(0xf, SButtonEvent::CLICKED, owner));
  upgradeButton->AddDelegate(SButtonDelegate(0xf, SButtonEvent::PRESSED, this));
  upgradeButton->SetParent(this);
  upgradeButton->MoveTo(Vec2(0, this->background->halfSize.y + -27.0f));

  upgradeText = new CTextObject(Vec2(-7.0f, 0), font, pointers->loc->GetText(0x11a, 0));
  upgradeText->SetWrapping(this->background->GetScaledWidth() - 10.0f, true);
  upgradeText->SetParent(upgradeButton);
  upgradeText->SetColour(kColourGreen, 0);

  CSprite *off = new CSprite(0, 0, pointers->textures->GetSpriteInfoPtr("newshared", "newshared_lightOFF"), false);
  off->MoveTo(Vec2(upgradeButton->halfSize.x - off->GetScaledWidth() + 10.0f, 0));
  off->SetParent(upgradeButton);

  upgraded = new CSprite(off->GetPosition(),
                         pointers->textures->GetSpriteInfoPtr("newshared", "newshared_lightON"), false);
  upgraded->SetParent(upgradeButton);
  upgraded->visible = false;

  infoButton = new CSpriteButton(pointers->input, "Info", Vec2(0, 0),
                                 pointers->textures->GetSpriteInfoPtr("newshared", "newshared_info"), true);
  infoButton->scalesPressed = true;
  infoButton->scalesHovered = true;
  infoButton->MoveTo(Vec2(this->background->halfSize.x - infoButton->GetScaledHalfWidth(),
                          -this->background->halfSize.y + infoButton->halfSize.y));
  infoButton->SetParent(this);
  infoButton->SetScale(Vec2(0.7f, 0.7f));

  buildButton = new CSpriteButton(pointers->input, "BuyFront", Vec2(0, 0),
                                  pointers->textures->GetSpriteInfoPtr("newshared", "newshared_button_wide"), true);
  buildButton->AddDelegate(SButtonDelegate(0xf, SButtonEvent::CLICKED, owner));
  buildButton->AddDelegate(SButtonDelegate(0xf, SButtonEvent::PRESSED, this));
  buildButton->SetParent(this);
  buildButton->MoveTo(Vec2(0, this->background->halfSize.y + -27.0f));

  CSprite *coin = new CSprite(0, 0, pointers->textures->GetSpriteInfoPtr("shared_sheet", "monkey_money_icon_shared"),
                              false);
  coin->MoveTo(Vec2(buildButton->halfSize.x - coin->GetScaledWidth() + 43.0f, 0));
  coin->SetScale(0.8f, 0.8f);
  coin->SetParent(buildButton);

  std::string price = StringHelper::Format(pointers->loc->GetText(0x153, 0), "$",
                                           FormatNumber(info->prices[0], pointers->loc->GetText(2, 0)).c_str());
  cost = new CTextObject(Vec2(-7.0f, 0), font, price);
  cost->SetParent(buildButton);
  cost->SetColour(kColourGreen, 0);

  SSpriteInfo *sparkle = pointers->textures->GetSpriteInfoPtr("shared_sheet", "sparkle_shared");
  if (sparkle) {
    fade = new PARTICLES::CFadeWithGrav;
    burst = new CParticleEmitter(Flat(GetTotalPosition()), sparkle, 0);
    burst->SetParent(label);
    burst->SetColour(kColourSparkle);
    burst->SetPosition(Vec2(icons[0]->GetScaledWidth() * 0.5f, 0));
    burst->SetCount(10);
    burst->SetAngle(-90.0f, 360.0f);
    burst->SetLife(0.5f, 0.1f);
    burst->SetUnknown78(100.0f, 15.0f);
    burst->Add(fade);
    burst->SetOn(false);
  }
  vf49();
}

CSpecialtyBuildingItem::~CSpecialtyBuildingItem() {
  SAFE_DELETE(infoButton);
  SAFE_DELETE(buildButton);
  SAFE_DELETE(art);
  SAFE_DELETE(upgradeButton);
  SAFE_DELETE(label);
  SAFE_DELETE(icons[0]);
  SAFE_DELETE(icons[1]);
  SAFE_DELETE(icons[2]);
  SAFE_DELETE(icons[3]);
  SAFE_DELETE(sparks);
  SAFE_DELETE(burst);
  SAFE_DELETE(fade);
}

void CSpecialtyBuildingItem::OnDeleteChildren() {
  buildButton = 0;
  art = 0;
  label = 0;
  icons[0] = 0;
  icons[1] = 0;
  icons[2] = 0;
  icons[3] = 0;
  infoButton = 0;
  upgradeButton = 0;
  if (sparks) sparks->Clear();
  if (burst) burst->Clear();
}

void CSpecialtyBuildingItem::Draw(bool withChildren) {
  if (!visible || !isShown) return;
  DrawCard();
  if (art) art->Draw(withChildren);
  if (title) title->Draw(true);
  if (label) label->Draw(true);
  if (upgradeButton) upgradeButton->Draw(true);
  if (buildButton) buildButton->Draw(true);
  if (infoButton) infoButton->Draw(true);
  if (icons[0]) icons[0]->Draw(true);
  if (icons[1]) icons[1]->Draw(true);
  if (icons[2]) icons[2]->Draw(true);
  if (icons[3]) icons[3]->Draw(true);
}

void CSpecialtyBuildingItem::OnTransition(TRANS_ID id) {
  if (turnIn == id) Built();
}

void CSpecialtyBuildingItem::Built() {
  float delay = 0;
  for (size_t i = 0; i < flipped.size(); ++i) {
    flips.push_back(pointers->transitions->Create(0, true));
    pointers->transitions->AddStep(flips[i], 0, 0, 1, delay, (TRANSITION_TYPE)0);
    pointers->transitions->AddStep(flips[i], 0, 1, 1, 0.25f, (TRANSITION_TYPE)0);
    pointers->transitions->Pause(flips[i]);
    delay += 0.35f;
  }
  if (IsDeckSeen() && flipped.size() > 0) flipping = true;
}

void CSpecialtyBuildingItem::Update(const float &dt) {
  CCard::Update(dt);
  if (!isShown) return;
  if (upgradeButton) upgradeButton->UpdateTouches(dt);
  if (buildButton) buildButton->UpdateTouches(dt);
  if (burst) burst->Update(dt);
  if (!flipping) return;
  size_t i = 0;
  int running = 0;
  if (flipped.size() > 0) {
    for (; i < flipped.size(); ++i) {
      if (transitions->IsPaused(flips[i])) transitions->Resume(flips[i]);
      float width = transitions->GetValue(flips[i]);
      flipped[i]->SetScale(width, 1.0f);
      if (transitions->IsRunning(flips[i])) ++running;
      if (transitions->IsDone(flips[i])) {
        burst->parent = flipped[i];
        burst->SetOn(true);
        burst->Update(0.4f);
        burst->SetOn(false);
      }
    }
    if (running) return;
  }
  flipping = false;
  flipped.clear();
  flips.clear();
}

void CSpecialtyBuildingItem::DisableButtons(bool on) {
  upgradeButton->SetDisabled(on);
  buildButton->SetDisabled(on);
}

void CSpecialtyBuildingItem::vf49() {
  unsigned level = pointers->profile->GetSpecialtyLevel(name);
  if (name == "SpecialtyLand.json") {
    label->visible = false;
    icons[0]->visible = false;
    icons[1]->visible = false;
    icons[2]->visible = false;
    icons[3]->visible = false;
    infoButton->visible = false;
    SetShown(buildButton, level == 0);
    upgradeButton->visible = false;
    upgradeButton->SetDisabled(true);
    buildButton->SetDisabled(!buildButton->visible);
    return;
  }
  if (pointers->profile->HasSpecialty("SpecialtyLand.json")) {
    buildButton->SetAllAlphas(1.0f, 4);
    cost->SetColour(kColourGreen, 0);
    SetShown(buildButton, level == 0);
    SetShown(upgradeButton, level != 0);
    upgradeButton->SetDisabled(!upgradeButton->visible);
    buildButton->SetDisabled(!buildButton->visible);
    for (size_t i = 0; i < 4; ++i) {
      if (!icons[i]->visible && i < level && std::find(flipped.begin(), flipped.end(), icons[i]) == flipped.end()) {
        icons[i]->SetScale(0.001f, 1.0f);
        flipped.push_back(static_cast<CSprite *>(icons[i]));
      }
      icons[i]->visible = i < level;
    }
    bool up = pointers->profile->HasSpecialtyUpgrade(name);
    upgraded->visible = up;
    upgradeText->SetText(pointers->loc->GetText(up ? 0x11b : 0x11a, 0));
  } else {
    buildButton->SetDisabled(true);
    buildButton->SetAllAlphas(0.5f, 4);
    cost->SetColour(kColourLocked, 0);
    upgradeButton->visible = false;
    upgradeButton->SetDisabled(true);
    icons[0]->visible = false;
    icons[1]->visible = false;
    icons[2]->visible = false;
    icons[3]->visible = false;
  }
}

void CSpecialtyBuildingItem::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (button && event.type == SButtonEvent::PRESSED) scroller->SetCanScroll(false);
}
