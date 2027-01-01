// MATCH 0x518ee4 _ZN29CSpecialtyBuildingUpgradeItemD2Ev
// MATCH 0x518fe4 _ZN29CSpecialtyBuildingUpgradeItemD0Ev
// MATCH 0x518fdc _ZThn296_N29CSpecialtyBuildingUpgradeItemD1Ev
// MATCH 0x518ffc _ZThn296_N29CSpecialtyBuildingUpgradeItemD0Ev
// MATCH 0x519018 _ZN29CSpecialtyBuildingUpgradeItem16OnDeleteChildrenEv
// MATCH 0x519030 _ZN29CSpecialtyBuildingUpgradeItem4DrawEb
// MATCH 0x519128 _ZN29CSpecialtyBuildingUpgradeItem6UpdateERKf
// MATCH 0x519190 _ZN29CSpecialtyBuildingUpgradeItem14DisableButtonsEb
// MATCH 0x519238 _ZN29CSpecialtyBuildingUpgradeItem4vf49Ev
// MATCH 0x5199a8 _ZN29CSpecialtyBuildingUpgradeItem8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x5199c8 _ZThn296_N29CSpecialtyBuildingUpgradeItem8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x5199e8 __cxx_global_array_dtor
// MATCH 0x519428 _ZN29CSpecialtyBuildingUpgradeItem7SetTierENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEP14SSpecialtyInfoi
// An upgrade's card in the specialty building screen. Member names are ours.
#include <string>
#include "../constants/log_channels.h"
#include "../hud/card.h"
#include "../hud/colour.h"
#include "../hud/particles.h"
#include "../hud/systems.h"
#include "../hud/text_object.h"

extern const CColour kColourLocked;                // 0xb85200, name is a guess

struct SUpgradeCount {
  char pad0[0x70];
  int count;                                       // +0x70
};
struct SUpgradeMark : public CSprite {
  void *pad138[8];
  SUpgradeCount *of;                               // +0x178
};

std::string FormatNumber(int number, const std::string &separator);  // 0x83d148
extern const CColour kColourText;                  // 0xb85224, name is a guess

struct SSpecialtyInfo {
  char pad0[0x80];
  std::vector<unsigned> prices;                    // +0x80, in Monkey Money, one for each tier
  std::vector<std::string *> tiers;                // +0x98, names are a guess
};

// Keeps the product and the sum apart: the game has no fused multiply-add here.
static inline float Mul(float a, float b) { return a * b; }
static inline bool Both(bool a, bool b) { return a & b; }

class CSpecialtyBuildingUpgradeItem : public CCard, public IButtonDelegate {
public:
  virtual ~CSpecialtyBuildingUpgradeItem();        // 0x518ee4
  virtual void Draw(bool withChildren);            // 0x519030
  virtual void Update(const float &dt);            // 0x519128
  virtual void OnDeleteChildren();                 // 0x519018
  virtual void vf49();                             // 0x519238
  virtual void DisableButtons(bool on);            // 0x519190
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x5199a8
  void SetTier(std::string building, SSpecialtyInfo *info, int tier);  // 0x519428

  void *unknown198;
  CTextObject *banner, *art;                       // +0x1a0
  CSpriteButton *buyButton, *infoButton;           // +0x1b0
  CTextObject *cost;                               // +0x1c0
  CSprite *owns, *tick;                            // +0x1c8
  SUpgradeMark *badge;                             // +0x1d8
  CSprite *badgeBack;                              // +0x1e0
  unsigned level;                                  // +0x1e8
  std::string name;                                // +0x1f0
  CParticleEmitter *sparks;                        // +0x208
  CBasePositionableObject *unknown210;             // +0x210
};

#define SAFE_DELETE(p) \
  if (p) {             \
    delete p;          \
    p = 0;             \
  }

CSpecialtyBuildingUpgradeItem::~CSpecialtyBuildingUpgradeItem() {
  SAFE_DELETE(buyButton);
  SAFE_DELETE(tick);
  SAFE_DELETE(infoButton);
  SAFE_DELETE(badge);
  SAFE_DELETE(badgeBack);
  SAFE_DELETE(sparks);
  SAFE_DELETE(unknown210);
}

void CSpecialtyBuildingUpgradeItem::OnDeleteChildren() {
  buyButton = 0;
  infoButton = 0;
  badge = 0;
  badgeBack = 0;
  tick = 0;
  sparks->Clear();
}

void CSpecialtyBuildingUpgradeItem::Draw(bool withChildren) {
  if (!visible || !isShown) return;
  DrawCard();
  if (banner) banner->Draw(true);
  if (art) art->Draw(true);
  if (buyButton) buyButton->Draw(true);
  if (tick) tick->Draw(true);
  if (badgeBack) badgeBack->Draw(true);
  if (badge) badge->Draw(true);
  if (owns) owns->Draw(true);
  if (infoButton) infoButton->Draw(true);
  if (sparks) sparks->Draw();
}

void CSpecialtyBuildingUpgradeItem::Update(const float &dt) {
  CCard::Update(dt);
  sparks->Update(dt);
  if (badge) {
    badge->visible = badge->of->count != 0;
    if (badgeBack) badgeBack->visible = badge->visible;
  }
}

void CSpecialtyBuildingUpgradeItem::DisableButtons(bool on) {
  buyButton->SetDisabled(on);
}

void CSpecialtyBuildingUpgradeItem::vf49() {
  unsigned owned = systems->profile->GetSpecialtyLevel(name);
  bool has = systems->profile->HasSpecialty("SpecialtyLand.json");
  tick->visible = level >= owned || !has;
  banner->SetAlpha(has && level < owned ? 1.0f : 0.5f);
  art->SetAlpha(has && level < owned ? 1.0f : 0.5f);
  DisableButtons(level > owned || !has);
  buyButton->SetAllAlphas(has & (level <= owned) ? 1.0f : 0.5f, 4);
  buyButton->visible = level >= owned;
  owns->visible = !buyButton->visible;
  cost->SetColour(level > owned ? kColourLocked : *(has ? &kColourGreen : &kColourLocked), 0);
  if (!Both(has, buyButton->visible)) buyButton->SetDisabled(true);
}

void CSpecialtyBuildingUpgradeItem::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (button && event.type == SButtonEvent::PRESSED) scroller->SetCanScroll(false);
}

void CSpecialtyBuildingUpgradeItem::SetTier(std::string building, SSpecialtyInfo *info, int tier) {
  name = building;
  level = tier;
  unsigned owned = systems->profile->GetSpecialtyLevel(building);
  std::string title;
  switch (tier) {
    case 0:
      title = systems->loc->GetText(0x11f, 0).c_str();
      break;
    case 2:
      title = systems->loc->GetText(0x121, 0).c_str();
      break;
    case 3:
      title = systems->loc->GetText(0x122, 0).c_str();
      break;
    case 1:
      title = systems->loc->GetText(0x120, 0).c_str();
      break;
    default:
      title = "Level ?";
  }
  std::string description = systems->loc->GetText(*info->tiers[tier], 0).c_str();

  banner->MoveTo(Vec2(0, Mul(background->halfSize.y, -0.5f) - 18.0f));
  banner->SetText(title);
  banner->SetColour(kColourText, 0);
  banner->SetParent(this);
  art->MoveTo(Vec2(0, Mul(background->halfSize.y, -0.5f) + 10.0f));
  art->SetText(description);
  art->SetColour(kColourText, 0);
  art->SetParent(this);

  std::string number = FormatNumber(info->prices[tier], systems->loc->GetText(2, 0));
  std::string price = StringHelper::Format(systems->loc->GetText(0x153, 0), "$", number.c_str());
  cost->MoveTo(Vec2(-7.0f, 0));
  cost->SetText(price);
  cost->SetColour((unsigned)tier > owned ? kColourLocked : kColourGreen, 0);
  vf49();
}
