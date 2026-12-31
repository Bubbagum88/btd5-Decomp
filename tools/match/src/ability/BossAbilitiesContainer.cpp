// CBossAbilitiesContainer: the abilities that the player can use against bosses.
// MATCH 0x4c5498 _GLOBAL__sub_I_BossAbilitiesContainer.cpp
// MATCH 0x4c6024 _ZN23CBossAbilitiesContainerC2EP19CGameSystemPointersP15IButtonDelegateP10CBaseTower4Vec2S6_bb
// MATCH 0x4c7470 _ZN23CBossAbilitiesContainer13CreateWeaponsEv
// MATCH 0x4c7908 _ZN23CBossAbilitiesContainer8AddPriceEP13CSpriteButtonP7CWeapon
// MATCH 0x4c8264 _ZNSt6__ndk16vectorIP22CExplodedPoppingObjectNS_9allocatorIS2_EEED2Ev
// MATCH 0x4c827c _ZN9ScopedPtrI7CWeaponED2Ev
// MATCH 0x4c8294 _ZN23CBossAbilitiesContainerD2Ev
// MATCH 0x4c83a8 _ZThn200_N23CBossAbilitiesContainerD1Ev
// MATCH 0x4c83b0 _ZN23CBossAbilitiesContainerD0Ev
// MATCH 0x4c83c8 _ZThn200_N23CBossAbilitiesContainerD0Ev
// MATCH 0x4c83e4 _ZN23CBossAbilitiesContainer16UpdateAllButtonsERKf
// MATCH 0x4c848c _ZN23CBossAbilitiesContainer6UpdateERKf
// MATCH 0x4c8be4 _ZN23CBossAbilitiesContainer4OpenEb
// MATCH 0x4c8e64 _ZN23CBossAbilitiesContainer8ShowInfoEb
// MATCH 0x4c8f08 _ZN23CBossAbilitiesContainer12UpdatePricesEv
// MATCH 0x4c9048 _ZN23CBossAbilitiesContainer4DrawEb
// MATCH 0x4c904c _ZN23CBossAbilitiesContainer4ShowEbb
// MATCH 0x4c9238 _ZN12StringHelper6FormatENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x4c93f8 _ZN23CBossAbilitiesContainer8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x4c96b0 _ZNK23CBasePositionableObject17GetScreenPositionEv
// MATCH 0x4c9718 _ZThn200_N23CBossAbilitiesContainer8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x363b6c _ZN5boost10shared_ptrI5CFontED2Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/pixel_formats.h"
#include "../constants/social_urls.h"
#include "../constants/sound_names.h"
#include "boss_display.h"
#include "weapon_task.h"
#include "game_screen.h"
#include "string_helper.h"

CBossAbilitiesContainer::CBossAbilitiesContainer(CGameSystemPointers *s, IButtonDelegate *d, CBaseTower *t, Vec2 shownAt,
                                                 Vec2 hiddenAt, bool vertical, bool small)
    : systems(s), shownAt(shownAt), hiddenAt(hiddenAt), shown(false), open(false), infoShown(false), closesLater(false),
      showsInfoLater(false), vertical(vertical), tower(t), chillPrice2(0), banePrice2(0), blastPrice2(0), weakenPrice2(0),
      screen(0), unknown280(0), unknown288(0) {
  CTextureManager *textures = s->textures;
  infoClip = new BTD5::CScissorObject;
  infoClip->UseMatrixOf(this);
  panelClip = new BTD5::CScissorObject;
  panelClip->UseMatrixOf(this);
  root = new CBasePositionableObject;
  root->UseMatrixOf(this);
  mainButton = new CSpriteButton(systems->touch, "AbilitiesMain", 0, 0, textures->GetSpriteInfoPtr("in_game_hud", "plain_button"), true);
  mainButton->AddDelegate(SButtonDelegate(0xf, BUTTON_CLICKED, d));
  mainButton->UseMatrixOf(root);
  CSprite *beacon = new CSprite(0, 0, textures->GetSpriteInfoPtr("in_game_hud", "bloon_beacon"), false);
  beacon->UseMatrixOf(mainButton);
  panelEnd = new CSprite(0, 0, textures->GetSpriteInfoPtr("in_game_hud", "black_panel_end"), false);
  panelEnd->SetAnchorY(3);
  panelEnd->UseMatrixOf(panelClip);
  panel = new CSprite(0, 0, textures->GetSpriteInfoPtr("in_game_hud", "black_panel_mid"), false);
  panel->SetAnchorY(4);
  panel->SetScaleY(35);
  panel->UseMatrixOf(panelEnd);
  abilities = new CExplodedPoppingObject(systems, CExplodedPoppingObject::ORDER_DISTANCE, POP_HIDDEN, TRANSITION_BACK_OUT,
                                         TRANSITION_LINEAR, 1, 0.5f);
  abilities->UseMatrixOf(panelClip);
  info = new CBasePositionableObject;
  info->UseMatrixOf(infoClip);
  CreateWeapons();
  chill = new CSpriteButton(systems->touch, "AbilitiesChill", 0, 0, textures->GetSpriteInfoPtr("in_game_hud", "boss_chill"), true);
  chill->AddDelegate(SButtonDelegate(0xf, BUTTON_CLICKED, d));
  chill->AddDelegate(SButtonDelegate(0xf, BUTTON_CLICKED, this));
  chillPrice = AddPrice(chill, chillWeapon.get());
  chillIcon = new CBossAbilityCooldown(systems, textures->GetSpriteInfoPtr("in_game_hud", "boss_chill"), chillWeapon->cost, small);
  chillIcon->UseMatrixOf(chill);
  bane = new CSpriteButton(systems->touch, "AbilitiesBane", 0, 0, textures->GetSpriteInfoPtr("in_game_hud", "boss_bane"), true);
  bane->AddDelegate(SButtonDelegate(0xf, BUTTON_CLICKED, d));
  bane->AddDelegate(SButtonDelegate(0xf, BUTTON_CLICKED, this));
  banePrice = AddPrice(bane, baneWeapon.get());
  baneIcon = new CBossAbilityCooldown(systems, textures->GetSpriteInfoPtr("in_game_hud", "boss_bane"), baneWeapon->cost, small);
  baneIcon->UseMatrixOf(bane);
  blast = new CSpriteButton(systems->touch, "AbilitiesBlast", 0, 0, textures->GetSpriteInfoPtr("in_game_hud", "boss_blast"), true);
  blast->AddDelegate(SButtonDelegate(0xf, BUTTON_CLICKED, d));
  blast->AddDelegate(SButtonDelegate(0xf, BUTTON_CLICKED, this));
  blastPrice = AddPrice(blast, blastWeapon.get());
  blastIcon = new CBossAbilityCooldown(systems, textures->GetSpriteInfoPtr("in_game_hud", "boss_blast"), blastWeapon->cost, small);
  blastIcon->UseMatrixOf(blast);
  weaken = new CSpriteButton(systems->touch, "AbilitiesWeaken", 0, 0, textures->GetSpriteInfoPtr("in_game_hud", "boss_weaken"), true);
  weaken->AddDelegate(SButtonDelegate(0xf, BUTTON_CLICKED, d));
  weaken->AddDelegate(SButtonDelegate(0xf, BUTTON_CLICKED, this));
  weakenPrice = AddPrice(weaken, weakenWeapon.get());
  weakenIcon = new CBossAbilityCooldown(systems, textures->GetSpriteInfoPtr("in_game_hud", "boss_weaken"), weakenWeapon->cost, small);
  weakenIcon->UseMatrixOf(weaken);
  infoButton = new CSpriteButton(systems->touch, "InfoButton", 0, 0, textures->GetSpriteInfoPtr("in_game_hud", "info_button"), true);
  infoButton->AddDelegate(SButtonDelegate(0xf, BUTTON_CLICKED, this));
  if (this->vertical) {
    panelClip->MoveTo(0, 125);
    panelClip->SetSize(Vec2(40, 250));
    panelEnd->SetY(-120);
    chill->SetY(-45);
    bane->SetY(-80);
    blast->SetY(-115);
    weaken->SetY(-150);
    infoButton->SetY(-15);
    infoClip->SetSize(Vec2(120, 250));
    infoClip->MoveTo(-73, 125);
    info->SetY(60);
    info->SetX(122);
  } else {
    panelClip->MoveTo(-120, 0);
    panelClip->SetSize(Vec2(250, 50));
    panelEnd->SetAngle(90);
    panelEnd->SetX(120);
    chill->SetX(40);
    bane->SetX(80);
    blast->SetX(120);
    weaken->SetX(160);
    infoButton->SetX(0);
    infoButton->SetScale(0.8f, 0.8f);
    info->SetY(-110);
    infoClip->SetSize(Vec2(250, 150));
    infoClip->MoveTo(-140, 89);
  }
  chill->UseMatrixOf(abilities);
  abilities->Wrap(chill);
  bane->UseMatrixOf(abilities);
  abilities->Wrap(bane);
  blast->UseMatrixOf(abilities);
  abilities->Wrap(blast);
  weaken->UseMatrixOf(abilities);
  abilities->Wrap(weaken);
  infoButton->UseMatrixOf(abilities);
  abilities->Wrap(infoButton);
  moveX = systems->transitions->Create(0, true);
  moveY = systems->transitions->Create(0, true);
  movePanel = systems->transitions->Create(0, true);
  pulse = systems->transitions->Create(0, true);
  moveInfo = systems->transitions->Create(0, true);
  systems->transitions->AddStep(pulse, 1, 1, 1, 3.5f, TRANSITION_LINEAR);
  systems->transitions->AddStep(pulse, 1, 1.3f, 1, 0.1f, TRANSITION_QUAD_IN);
  systems->transitions->AddStep(pulse, 1.3f, 1, 1, 0.3f, TRANSITION_BOUNCE_OUT);
  MoveTo(this->hiddenAt);
}
void CBossAbilitiesContainer::CreateWeapons() {
  std::string files[] = {"GameDummy/BossBane.weapon", "GameDummy/BossChill.weapon", "GameDummy/BossBlast.weapon", "GameDummy/BossWeaken.weapon"};
  for (int i = 0; i < 4; ++i) {
    ScopedPtr<CWeapon> weapon(systems->weapons[0]->Make(files[i], 0));
    if (!weapon) continue;
    weapon->SetTower(tower, true);
    size_t n = tower->weapons.size();
    tower->weapons.resize(n + 1, 0);
    tower->weapons[n] = new CWeaponSlot(weapon.get(), n);
    tower->weapons[n]->enabled = true;
    switch (i) {
      case 0: baneWeapon.reset(weapon.release()); break;
      case 1: chillWeapon.reset(weapon.release()); break;
      case 2: blastWeapon.reset(weapon.release()); break;
      case 3: weakenWeapon.reset(weapon.release()); break;
    }
  }
}
CBasePositionableObject *CBossAbilitiesContainer::AddPrice(CSpriteButton *button, CWeapon *weapon) {
  boost::shared_ptr<CFont> font = systems->fonts->Get("oetztype_24_black_stroke");
  CBasePositionableObject *price = new CBasePositionableObject;
  price->UseMatrixOf(button);
  CExplodedPoppingObject *pop = new CExplodedPoppingObject(systems, CExplodedPoppingObject::ORDER_DISTANCE, POP_SHOWN,
                                                           TRANSITION_BACK_OUT, TRANSITION_LINEAR, 1, 0.5f);
  pop->UseMatrixOf(price);
  if (weapon->cost > 0) {
    CSprite *icon = new CSprite(0, 0, systems->textures->GetSpriteInfoPtr("in_game_hud", "boss_currency_icon"), false);
    icon->UseMatrixOf(price);
    icon->MoveTo(-10, -10);
    CTextObject *text = new CTextObject(Vec2(0, 0), font, StringHelper::Format("%u", weapon->cost));
    text->UseMatrixOf(icon);
    text->SetScale(0.8f, 0.8f);
    pop->Wrap(text);
  }
  prices.push_back(pop);
  if (button == chill) {
    chillPrice2 = new CTextObject(Vec2(0, 0), font, StringHelper::Format("10"));
    chillPrice2->UseMatrixOf(button);
    chillPrice2->SetScale(0.8f, 0.8f);
    chillPrice2->MoveTo(10, 5);
    chillPrice2->SetColour(CRGBA(255, 234, 0, 255), 0);
    pop->Wrap(chillPrice2);
  } else if (button == bane) {
    banePrice2 = new CTextObject(Vec2(0, 0), font, StringHelper::Format("10"));
    banePrice2->UseMatrixOf(button);
    banePrice2->SetScale(0.8f, 0.8f);
    banePrice2->MoveTo(10, 5);
    banePrice2->SetColour(CRGBA(255, 234, 0, 255), 0);
    pop->Wrap(banePrice2);
  } else if (button == blast) {
    blastPrice2 = new CTextObject(Vec2(0, 0), font, StringHelper::Format("10"));
    blastPrice2->UseMatrixOf(button);
    blastPrice2->SetScale(0.8f, 0.8f);
    blastPrice2->MoveTo(10, 5);
    blastPrice2->SetColour(CRGBA(255, 234, 0, 255), 0);
    pop->Wrap(blastPrice2);
  } else if (button == weaken) {
    weakenPrice2 = new CTextObject(Vec2(0, 0), font, StringHelper::Format("10"));
    weakenPrice2->UseMatrixOf(button);
    weakenPrice2->SetScale(0.8f, 0.8f);
    weakenPrice2->MoveTo(10, 5);
    weakenPrice2->SetColour(CRGBA(255, 234, 0, 255), 0);
    pop->Wrap(weakenPrice2);
  }
  return price;
}
CBossAbilitiesContainer::~CBossAbilitiesContainer() {
  DeleteChildren();
  systems->transitions->DeleteTransition(moveX);
  systems->transitions->DeleteTransition(moveY);
  systems->transitions->DeleteTransition(movePanel);
}
void CBossAbilitiesContainer::UpdateAllButtons(const float &dt) {
  mainButton->UpdateTouches(dt);
  if (abilities->state == POP_SHOWN) {
    chill->UpdateTouches(dt);
    blast->UpdateTouches(dt);
    bane->UpdateTouches(dt);
    weaken->UpdateTouches(dt);
    infoButton->UpdateTouches(dt);
  }
}
void CBossAbilitiesContainer::Update(const float &dt) {
  if (!screen) screen = dynamic_cast<CGameScreen *>(systems->screens->Find("GameScreen"));
  root->UpdateTree(dt);
  if (closesLater) Open(false);
  abilities->UpdateTree(dt);
  panelEnd->UpdateTree(dt);
  if (systems->transitions->IsRunning(moveInfo)) {
    if (vertical)
      info->SetX(systems->transitions->GetValue(moveInfo));
    else
      info->SetY(systems->transitions->GetValue(moveInfo));
  }
  if (systems->transitions->IsRunning(moveX)) {
    visible = true;
    float x = systems->transitions->GetValue(moveX);
    SetX(x);
  }
  if (systems->transitions->IsRunning(moveY)) {
    visible = true;
    float y = systems->transitions->GetValue(moveY);
    SetY(y);
  }
  if (!systems->transitions->IsRunning(moveX) && !systems->transitions->IsRunning(moveY) && !shown) visible = false;
  if (shown && !unknown280) {
    if (!systems->transitions->IsRunning(pulse) && !open) {
      systems->transitions->Restart(pulse);
      systems->transitions->Resume(pulse);
    }
    float scale = systems->transitions->GetValue(pulse);
    root->SetScale(scale, scale);
  }
  abilities->MoveTo(panelEnd->GetPosition());
  if (systems->transitions->IsRunning(movePanel)) {
    float at = systems->transitions->GetValue(movePanel);
    if (vertical)
      panelEnd->SetY(at);
    else
      panelEnd->SetX(at);
  } else if (open && showsInfoLater) {
    ShowInfo(!infoShown);
    showsInfoLater = false;
  }
  chill->SetDisabled(chillWeapon->activeTime > 0);
  bane->SetDisabled(baneWeapon->activeTime > 0);
  blast->SetDisabled(blastWeapon->activeTime > 0);
  weaken->SetDisabled(weakenWeapon->activeTime > 0);
  if (prices[0]->state == POP_HIDDEN && chillWeapon->activeTime == 0) prices[0]->Show();
  if (prices[1]->state == POP_HIDDEN && baneWeapon->activeTime == 0) prices[1]->Show();
  if (prices[2]->state == POP_HIDDEN && blastWeapon->activeTime == 0) prices[2]->Show();
  if (prices[3]->state == POP_HIDDEN && weakenWeapon->activeTime == 0) prices[3]->Show();
  chillIcon->SetProgress(chillWeapon->activeTime / chillWeapon->GetCooldown());
  baneIcon->SetProgress(baneWeapon->activeTime / baneWeapon->GetCooldown());
  blastIcon->SetProgress(blastWeapon->activeTime / blastWeapon->GetCooldown());
  weakenIcon->SetProgress(weakenWeapon->activeTime / weakenWeapon->GetCooldown());
  UpdatePrices();
}
void CBossAbilitiesContainer::Open(bool o) {
  if (open == o) return;
  if (systems->transitions->IsRunning(movePanel)) return;
  if (o) {
    abilities->spread = 1;
    abilities->SetCentre(weaken->GetTotalPosition());
    abilities->SetState(POP_HIDDEN);
    abilities->Show();
    closesLater = false;
    SlidePanel(60, -70);
  } else {
    if (infoShown || systems->transitions->IsRunning(moveInfo)) {
      if (infoShown) {
        ShowInfo(false);
        closesLater = true;
      }
      return;
    }
    abilities->spread = 0;
    abilities->Hide();
    SlidePanel(-120, 120);
  }
  open = o;
}
void CBossAbilitiesContainer::ShowInfo(bool show) {
  infoShown = show;
  if (show) {
    if (vertical)
      systems->transitions->Set(moveInfo, info->GetX(), 0, 0.3f, TRANSITION_ELASTIC_OUT, 0, true);
    else
      systems->transitions->Set(moveInfo, info->GetX(), 50, 0.3f, TRANSITION_ELASTIC_OUT, 0, true);
  } else {
    if (vertical)
      systems->transitions->Set(moveInfo, info->GetY(), 120, 0.3f, TRANSITION_ELASTIC_OUT, 0, true);
    else
      systems->transitions->Set(moveInfo, info->GetY(), -110, 0.3f, TRANSITION_ELASTIC_OUT, 0, true);
  }
}
void CBossAbilitiesContainer::UpdatePrices() {
  chillPrice2->SetText("");
  chillPrice->visible = true;
  chillIcon->ShowCurrency(true);
  banePrice2->SetText("");
  banePrice->visible = true;
  baneIcon->ShowCurrency(true);
  blastPrice2->SetText("");
  blastPrice->visible = true;
  blastIcon->ShowCurrency(true);
  weakenPrice2->SetText("");
  weakenPrice->visible = true;
  weakenIcon->ShowCurrency(true);
}
void CBossAbilitiesContainer::Draw(bool pass) { CBasePositionableObject::Draw(pass); }
void CBossAbilitiesContainer::Show(bool show, bool force) {
  if (shown == show) return;
  if ((systems->transitions->IsRunning(moveX) || systems->transitions->IsRunning(moveY)) && !force) return;
  if (show) {
    systems->transitions->Set(moveX, GetX(), shownAt.x, 0.3f, TRANSITION_ELASTIC_OUT, 0, true);
    systems->transitions->Set(moveY, GetY(), shownAt.y, 0.3f, TRANSITION_ELASTIC_OUT, 0, true);
  } else {
    systems->transitions->Set(moveX, GetX(), hiddenAt.x, 0.3f, TRANSITION_ELASTIC_IN, 0, true);
    systems->transitions->Set(moveY, GetY(), hiddenAt.y, 0.3f, TRANSITION_ELASTIC_IN, 0, true);
  }
  shown = show;
}
void CBossAbilitiesContainer::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (screen) {
    CTowerSelectionScreen *selection = static_cast<CTowerSelectionScreen *>(systems->screens->Find("TowerSelectionScreen"));
    if (button == chill) {
      if (selection->TryActivate(chillWeapon.get(), screen, systems, chill->GetScreenPosition() + Vec2(7, -20))) {
        prices[0]->Hide();
        baneWeapon->ResetCooldown();
        blastWeapon->ResetCooldown();
        weakenWeapon->ResetCooldown();
      }
    } else if (button == bane) {
      if (selection->TryActivate(baneWeapon.get(), screen, systems, bane->GetScreenPosition() + Vec2(7, -20))) {
        prices[1]->Hide();
        chillWeapon->ResetCooldown();
        blastWeapon->ResetCooldown();
        weakenWeapon->ResetCooldown();
      }
    } else if (button == blast) {
      if (selection->TryActivate(blastWeapon.get(), screen, systems, blast->GetScreenPosition() + Vec2(7, -20))) {
        prices[2]->Hide();
        chillWeapon->ResetCooldown();
        baneWeapon->ResetCooldown();
        weakenWeapon->ResetCooldown();
      }
    } else if (button == weaken) {
      if (selection->TryActivate(weakenWeapon.get(), screen, systems, weaken->GetScreenPosition() + Vec2(7, -20))) {
        prices[3]->Hide();
        chillWeapon->ResetCooldown();
        baneWeapon->ResetCooldown();
        blastWeapon->ResetCooldown();
      }
    }
  }
  if (button == infoButton) ShowInfo(!infoShown);
}
