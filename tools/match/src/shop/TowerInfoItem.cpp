// CTowerInfoItem: a tower in the almanac, with one pip for each upgrade that the player has.
// MATCH 0x51ef08 _GLOBAL__sub_I_TowerInfoItem.cpp
// MATCH 0x51f44c _ZN14CTowerInfoItemC2EP7CSpriteP23CBasePositionableObjectmP10STowerInfoPvN5boost10shared_ptrI5CFontEES3_P19CGameSystemPointersP15IButtonDelegateP12CTransitions
// MATCH 0x521000 _ZN14CTowerInfoItemD2Ev
// MATCH 0x5210ec _ZThn296_N14CTowerInfoItemD1Ev
// MATCH 0x5210f4 _ZN14CTowerInfoItemD0Ev
// MATCH 0x52110c _ZThn296_N14CTowerInfoItemD0Ev
// MATCH 0x521128 _ZN14CTowerInfoItem16OnDeleteChildrenEv
// MATCH 0x521164 _ZN14CTowerInfoItem6UnlockEv
// MATCH 0x521180 _ZN14CTowerInfoItem4vf49Ev
// MATCH 0x521534 _ZN14CTowerInfoItem14DisableButtonsEb
// MATCH 0x521558 _ZN14CTowerInfoItem4DrawEb
// MATCH 0x5217c8 _ZN14CTowerInfoItem6UpdateERKf
// MATCH 0x521d78 _ZN14CTowerInfoItem7PlayNewEv
// MATCH 0x522998 _ZN14CTowerInfoItem8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x5229b8 _ZThn296_N14CTowerInfoItem8OnButtonEP11CBaseButtonRK12SButtonEvent
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "../bloon/flag_string_convertor.h"
#include "../hud/animation_system.h"
#include "../hud/font.h"
#include "../hud/math_helper.h"
#include "../hud/particles.h"
#include "../hud/sprite.h"
#include "../hud/store.h"
#include "../hud/systems.h"
#include "../profile/store_items.h"
#include "tower_info_item.h"

extern const CColour kColourTowerName;             // 0xb85220, the names of the colours are guesses
extern const CColour kColourComplete;              // 0xb85208
extern const CColour kColourPipSparkles;           // 0xb85210
extern const CColour kColourSparkles;              // 0xb85218
const SStoreItem *FindStoreItem(const std::string &id) noexcept;  // 0x4766ec
template <class T> int IndexOf(const std::vector<T> &list, T value);
extern template int IndexOf(const std::vector<std::string> &list, std::string value);  // 0x37e3b0

static int wobblesLeft = 5;                        // 0xb6a418

CTowerInfoItem::CTowerInfoItem(CSprite *avatar_, CBasePositionableObject *glow_, unsigned long type_, STowerInfo *info_, void *unknown,
                               boost::shared_ptr<CFont> font, CBasePositionableObject *background_, CGameSystemPointers *systems_,
                               IButtonDelegate *delegate_, CTransitions *transitions_)
    : CCard(background_, systems_), delegate(delegate_), type(type_), avatar(avatar_), skinIcon(0), info(info_), glow(glow_),
      unknown1c8((SUnusedTexture *)unknown), infoButton(0), padlock(0), unlocking(0), isUnlocking(false), hasNew(false), isPlaying(false),
      transitions(transitions_), wobble(-1) {
  if (glow) glow->SetParent(this);
  if (avatar) avatar->SetParent(this);
  name = new CTextObject(Vec2(0, 0), font, "");
  name->SetAnchors(0, 4);
  name->SetWrapWidth(background->GetScaledWidth() - 8, true);
  name->SetParent(this);
  name->SetColour(kColourTowerName, 0);
  std::string file = systems->towerFactory->GetFile(type);
  name->SetText(file);
  bars[0] = new CCompoundSprite(Vec2(0, 0), systems->textures->GetCompoundSprite("Assets/JSON/UILayout/", "card_upgrade_bar.json", true), 0);
  bars[0]->SetY(22);
  bars[0]->SetParent(this);
  bars[1] = new CCompoundSprite(Vec2(0, 0), systems->textures->GetCompoundSprite("Assets/JSON/UILayout/", "card_upgrade_bar.json", true), 0);
  bars[1]->SetY(bars[0]->GetY() + bars[0]->GetScaledHeight());
  bars[1]->SetParent(this);
  padlock = new CSprite(0, -38, systems->textures->GetSpriteInfoPtr("shared_sheet", "padlock_shared"), false);
  padlock->SetParent(this);
  padlock->visible = false;
  unlocking = new CCompoundSprite(Vec2(0, -38), systems->textures->GetCompoundSprite("Assets/JSON/UILayout/", "padlock_unlocking.json", true), 0);
  unlocking->SetParent(this);
  unlocking->visible = false;
  flare = new CCompoundSprite(Vec2(0, -38), systems->textures->GetCompoundSprite("Assets/JSON/UILayout/", "padlock_unlock_flare.json", true), 0);
  flare->SetParent(this);
  flare->visible = false;
  SSpriteInfo *pip = systems->textures->GetSpriteInfoPtr("newshared", "newshared_xp_full");
  for (int i = 0; i < 4; ++i) {
    leftPips[i] = new CSprite(0, 0, pip, false);
    leftPips[i]->MoveTo(bars[0]->GetPosition() + Vec2(-(bars[0]->halfSize.x - 4) + (leftPips[i]->GetScaledWidth() + 2) * i + 2, 0));
    leftPips[i]->SetParent(this);
    leftPips[i]->SetAnchor(1);
  }
  for (int i = 0; i < 4; ++i) {
    rightPips[i] = new CSprite(0, 0, pip, false);
    rightPips[i]->MoveTo(bars[1]->GetPosition() + Vec2(-(bars[1]->halfSize.x - 4) + (rightPips[i]->GetScaledWidth() + 2) * i + 2, 0));
    rightPips[i]->SetParent(this);
    rightPips[i]->SetAnchor(1);
  }
  std::string typeName = systems->towerFactory->Name(0, type_);
  CProjectileSkinDataList *skins = systems->skins;
  std::vector<std::string> &owned = systems->profile->GetPremiumUpgrades();
  for (size_t i = 0; i < skins->GetCount(); ++i) {
    SProjectileSkinInfo *skin = skins->Get(i);
    if (skin && skin->tower == typeName) {
      const SStoreItem *item = FindStoreItem(skin->name);
      if (IndexOf<std::string>(owned, item->sku) != -1) {
        skinIcon = new CSprite(-66, -96, systems->textures->GetSpriteInfoPtr("premium_store_building", skin->icon), false);
        skinIcon->SetAnchors(1, 3);
        skinIcon->SetScale(Vec2(1.25f, 1.25f));
        skinIcon->SetParent(this);
        break;
      }
    }
  }
  infoButton = new CSpriteButton(systems->input, "InfoButton", Vec2(0, 0), systems->textures->GetSpriteInfoPtr("newshared", "newshared_info"), true);
  infoButton->MoveTo(Vec2(background->halfSize.x - infoButton->halfSize.x, -93));
  infoButton->SetParent(this);
  infoButton->SetScale(Vec2(0.7f, 0.7f));
  infoButton->AddDelegate(SButtonDelegate(SButtonEvent::PRESSED, SButtonEvent::CLICKED, delegate));
  unlockButton = new CSpriteButton(systems->input, "UnlockTower", Vec2(0, 0), systems->textures->GetSpriteInfoPtr("newshared", "newshared_button_wide"), true);
  unlockButton->AddDelegate(SButtonDelegate(0xf, SButtonEvent::CLICKED, delegate));
  unlockButton->AddDelegate(SButtonDelegate(0xf, SButtonEvent::PRESSED, this));
  unlockButton->SetParent(this);
  unlockButton->MoveTo(Vec2(0, background->halfSize.y - 28));
  std::string language = systems->loc->language->code;
  systems->store->Find("btd5towerlevelup");
  boost::shared_ptr<CFont> smallFont = systems->fonts->GetFont("oetztype_20");
  CTextObject *label = new CTextObject(Vec2(0, 0), smallFont, systems->loc->GetText(189, 0));
  label->SetWrapWidth(unlockButton->halfSize.x * 1.8f, true);
  label->SetParent(unlockButton);
  complete = new CTextObject(Vec2(0, 0), font, systems->loc->GetText(191, 0));
  complete->SetParent(this);
  complete->SetColour(kColourComplete, 0);
  complete->MoveTo(unlockButton->GetPosition() + Vec2(-2, -2));
  complete->visible = false;
  SSpriteInfo *sparkle = systems_->textures->GetSpriteInfoPtr("shared_sheet", "sparkle_shared");
  if (sparkle) {
    gravity = new PARTICLES::CFadeWithGrav();
    sparkles = new CParticleEmitter(GetTotalPosition().XY(), sparkle, 0);
    sparkles->SetParent(unlocking);
    sparkles->SetCount(20);
    sparkles->SetAngle(-90, 360);
    sparkles->SetLife(1, 0.2f);
    sparkles->SetUnknown78(100, 15);
    sparkles->Add(gravity);
    sparkles->SetOn(false);
    pipSparkles = new CParticleEmitter(GetTotalPosition().XY(), sparkle, 0);
    pipSparkles->SetParent(bars[0]);
    pipSparkles->SetColour(kColourPipSparkles);
    pipSparkles->SetPosition(Vec2(leftPips[0]->GetScaledWidth() * 0.5f, 0));
    pipSparkles->SetCount(8);
    pipSparkles->SetAngle(-90, 360);
    pipSparkles->SetLife(0.5f, 0.1f);
    pipSparkles->SetUnknown78(100, 15);
    pipSparkles->Add(gravity);
    pipSparkles->SetOn(false);
  }
  if (glow && wobblesLeft > 0) {
    if (wobble != -1) transitions->DeleteTransition(wobble);
    wobble = transitions->Create(0, true);
    transitions->AddStep(wobble, 0, 1, 1, 0.2f, TRANSITION_QUAD_IN_OUT);
    transitions->AddStep(wobble, 1, 0, 1, 0.5f, TRANSITION_BOUNCE_IN);
    transitions->AddStep(wobble, 0, 0, 1, 1, TRANSITION_LINEAR);
    transitions->Restart(wobble);
    transitions->Resume(wobble);
    transitions->SetDelay(wobble, 1, 1);
  }
  vf49();
}

CTowerInfoItem::~CTowerInfoItem() {
  if (wobble != -1) transitions->DeleteTransition(wobble);
  if (sparkles) {
    delete sparkles;
    sparkles = 0;
  }
  if (pipSparkles) {
    delete pipSparkles;
    pipSparkles = 0;
  }
  if (gravity) {
    delete gravity;
    gravity = 0;
  }
}

void CTowerInfoItem::OnDeleteChildren() {
  sparkles->Clear();
  pipSparkles->Clear();
  bars[0] = 0;
  bars[1] = 0;
  for (int i = 0; i < 4; ++i) {
    leftPips[i] = 0;
    rightPips[i] = 0;
  }
  infoButton = 0;
  padlock = 0;
  unlocking = 0;
  flare = 0;
  unlockButton = 0;
}

void CTowerInfoItem::Unlock() {
  unlocking->visible = true;
  flare->visible = true;
  isUnlocking = true;
}

void CTowerInfoItem::vf49() {
  if (systems->profile->IsTowerUnlocked(type)) {
    bool hasAll[2];
    int seen = systems->profile->GetLevelSeen(type, 0);
    for (int i = 0; i < 4; ++i) {
      bool has = systems->profile->IsUpgradeUnlocked(type, 0, i);
      bool isNew = seen < i + 1 && has;
      hasNew = isNew || hasNew;
      leftPips[i]->visible = has != isNew;
      hasAll[0] = has;
    }
    seen = systems->profile->GetLevelSeen(type, 1);
    for (int i = 0; i < 4; ++i) {
      bool has = systems->profile->IsUpgradeUnlocked(type, 1, i);
      bool isNew = seen < i + 1 && has;
      hasNew = isNew || hasNew;
      rightPips[i]->visible = has != isNew;
      hasAll[1] = has;
    }
    if (hasAll[0] && hasAll[1]) {
      complete->visible = true;
      unlockButton->visible = false;
      unlockButton->SetDisabled(true);
    } else if (systems->store->isAvailable) {
      unlockButton->SetDisabled(false);
    } else {
      unlockButton->visible = false;
      unlockButton->SetDisabled(true);
    }
  } else {
    padlock->visible = true;
    avatar->SetAlpha(0.5f, ALL_CORNERS);
    name->SetAlpha(0.5f);
    for (int i = 0; i < 4; ++i) {
      leftPips[i]->visible = false;
      rightPips[i]->visible = false;
    }
    unlockButton->visible = false;
    unlockButton->SetDisabled(true);
  }
}

void CTowerInfoItem::DisableButtons(bool on) {
  if (on) unlockButton->SetDisabled(true);
  else vf49();
}

void CTowerInfoItem::Draw(bool withChildren) {
  SetY(parent == scroller ? 0 : 38);
  if (!visible) return;
  DrawCard();
  UpdateMatrix(false);
  if (!isShown) return;
  if (glow) glow->Draw(withChildren);
  if (avatar) avatar->Draw(withChildren);
  if (skinIcon) skinIcon->Draw(withChildren);
  if (name) name->Draw(true);
  if (bars[0]) bars[0]->Draw(true);
  if (bars[1]) bars[1]->Draw(true);
  if (infoButton) infoButton->Draw(true);
  if (unlockButton) unlockButton->Draw(true);
  if (complete) complete->Draw(true);
  if (pipSparkles) pipSparkles->Draw();
  if (leftPips[0]) leftPips[0]->Draw(true);
  if (leftPips[1]) leftPips[1]->Draw(true);
  if (leftPips[2]) leftPips[2]->Draw(true);
  if (leftPips[3]) leftPips[3]->Draw(true);
  if (rightPips[0]) rightPips[0]->Draw(true);
  if (rightPips[1]) rightPips[1]->Draw(true);
  if (rightPips[2]) rightPips[2]->Draw(true);
  if (rightPips[3]) rightPips[3]->Draw(true);
  if (padlock) padlock->Draw(withChildren);
  if (flare) flare->Draw(withChildren);
  if (sparkles) sparkles->Draw();
  if (unlocking) unlocking->Draw(withChildren);
}

void CTowerInfoItem::Update(const float &dt) {
  CCard::Update(dt);
  if (isShown) {
    if (padlock) padlock->Update(dt);
    if (glow) glow->Update(dt);
    if (avatar) avatar->Update(dt);
    if (name) name->Update(dt);
    if (bars[0]) bars[0]->Update(dt);
    if (bars[1]) bars[1]->Update(dt);
    if (infoButton) {
      infoButton->Update(dt);
      infoButton->UpdateTouches(dt);
    }
    if (leftPips[0]) leftPips[0]->Update(dt);
    if (leftPips[1]) leftPips[1]->Update(dt);
    if (leftPips[2]) leftPips[2]->Update(dt);
    if (leftPips[3]) leftPips[3]->Update(dt);
    if (rightPips[0]) rightPips[0]->Update(dt);
    if (rightPips[1]) rightPips[1]->Update(dt);
    if (rightPips[2]) rightPips[2]->Update(dt);
    if (rightPips[3]) rightPips[3]->Update(dt);
    if (unlockButton && unlockButton->CSprite::visible) {
      unlockButton->Update(dt);
      unlockButton->UpdateTouches(dt);
    }
    if (complete) complete->Update(dt);
  }
  if (sparkles) sparkles->Update(dt);
  if (pipSparkles) pipSparkles->Update(dt);
  if (unlocking && !isUnlocking && unlocking->timeline->state == CAnimationSystem::STOPPED) unlocking->visible = false;
  if (flare && !isUnlocking && flare->timeline->state == CAnimationSystem::STOPPED) flare->visible = false;
  if (isPlaying) {
    size_t i = 0;
    int running = 0;
    for (; i < newPips.size(); ++i) {
      if (transitions->IsPaused(widths[i])) transitions->Resume(widths[i]);
      float width = transitions->GetValue(widths[i]);
      newPips[i]->SetScale(width, 1.0f);
      if (transitions->IsRunning(widths[i])) ++running;
      if (transitions->IsDone(widths[i])) {
        pipSparkles->Clear();
        pipSparkles->SetParent(newPips[i]);
        pipSparkles->SetOn(true);
        pipSparkles->Update(0.4f);
        pipSparkles->SetOn(false);
      }
    }
    if (running == 0) {
      isPlaying = false;
      newPips.clear();
      widths.clear();
    }
  }
  if (!IsBusy() && wobble != -1 && wobblesLeft > 0) {
    float scale;
    if (isBig) scale = Lerp(1.0f, 1.2f, transitions->GetValue(wobble));
    else scale = Lerp(0.75f, 0.95f, transitions->GetValue(wobble));
    SetScale(Vec2(scale, scale));
    if (transitions->IsOver(wobble)) {
      --wobblesLeft;
      transitions->Restart(wobble);
      transitions->Resume(wobble);
    }
  }
}

void CTowerInfoItem::PlayNew() {
  if (isUnlocking) {
    isUnlocking = false;
    unlocking->timeline->Play(true);
    flare->timeline->Play(true);
    unlocking->visible = true;
    flare->visible = true;
    sparkles->SetColour(kColourSparkles);
    sparkles->SetParent(unlocking);
    sparkles->SetOn(true);
    sparkles->SetPosition(Vec2(0, 0));
    sparkles->Update(0.4f);
    sparkles->SetOn(false);
  }
  if (!hasNew) return;
  hasNew = false;
  isPlaying = true;
  int seen = systems->profile->GetLevelSeen(type, 0);
  int left = 0;
  for (int i = 0; i < 4; ++i) {
    bool has = systems->profile->IsUpgradeUnlocked(type, 0, i);
    leftPips[i]->visible = has;
    if (has) {
      if (seen <= i) {
        leftPips[i]->SetScale(0.1f, 1.0f);
        newPips.push_back(leftPips[i]);
      }
      left = i + 1;
    }
  }
  seen = systems->profile->GetLevelSeen(type, 1);
  int right = 0;
  for (int i = 0; i < 4; ++i) {
    bool has = systems->profile->IsUpgradeUnlocked(type, 1, i);
    rightPips[i]->visible = has;
    if (has) {
      if (seen <= i) {
        rightPips[i]->SetScale(0.1f, 1.0f);
        newPips.push_back(rightPips[i]);
      }
      right = i + 1;
    }
  }
  systems->profile->SetLevelSeen(type, 0, left);
  systems->profile->SetLevelSeen(type, 1, right);
  float wait = 0;
  for (size_t i = 0; i < newPips.size(); ++i) {
    widths.push_back(transitions->Create(0, true));
    transitions->AddStep(widths[i], 0, 0, 1, wait, TRANSITION_LINEAR);
    transitions->AddStep(widths[i], 0, 1, 1, 0.25f, TRANSITION_LINEAR);
    transitions->Pause(widths[i]);
    wait += 0.35f;
  }
}

void CTowerInfoItem::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (button && event.type == SButtonEvent::PRESSED) scroller->SetCanScroll(false);
}
