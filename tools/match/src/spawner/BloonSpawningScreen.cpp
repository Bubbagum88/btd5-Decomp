// CBloonSpawningScreen: the game's own bloon spawner.
// MATCH 0x5a22e0 _GLOBAL__sub_I_BloonSpawningScreen.cpp
// MATCH 0x5a2824 _ZN20CBloonSpawningScreenC2EP19CGameSystemPointers
// MATCH 0x5a2910 _ZN20CBloonSpawningScreenD2Ev
// MATCH 0x5a29d0 _ZThn392_N20CBloonSpawningScreenD1Ev
// MATCH 0x5a29d8 _ZN20CBloonSpawningScreenD0Ev
// MATCH 0x5a29f0 _ZThn392_N20CBloonSpawningScreenD0Ev
// MATCH 0x5a2a0c _ZN20CBloonSpawningScreen4InitEP11IScreenData
// MATCH 0x5a3364 _ZN20CBloonSpawningScreen7SetCamoEb
// MATCH 0x5a3434 _ZN20CBloonSpawningScreen9SetRegrowEb
// MATCH 0x5a3504 _ZN20CBloonSpawningScreen6UninitEv
// MATCH 0x5a3638 _ZN20CBloonSpawningScreen4DrawEv
// MATCH 0x5a3750 _ZN20CBloonSpawningScreen11UpdateInputERKf
// MATCH 0x5a38bc _ZN20CBloonSpawningScreen6UpdateERKf
// MATCH 0x5a396c _ZN20CBloonSpawningScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x5a3c5c _ZThn392_N20CBloonSpawningScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x5a3c64 _ZN20CBloonSpawningScreen5LeaveEv
// MATCH 0x5a3c6c _ZN20CBloonSpawningScreen13CreateButtonsEv
// MATCH 0x5a4260 _ZN20CBloonSpawningScreen7IsShownENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x5a4414 _ZNSt6__ndk16vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEE6insertINS_11__wrap_iterIPKS6_EEEENS_9enable_ifIXaasr27__is_cpp17_forward_iteratorIT_EE5valuesr16is_constructibleIS6_NS_15iterator_traitsISF_E9referenceEEE5valueENSA_IPS6_EEE4typeESD_SF_SF_
// MATCH 0x3638ec _ZN17CBloonsBaseScreenD2Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "../ability/bloon.h"
#include "../ability/status_effect.h"
#include "spawner.h"

bool CBloonSpawningScreen::regrow = false;
bool CBloonSpawningScreen::camo = false;

CBloonSpawningScreen::CBloonSpawningScreen(CGameSystemPointers *s)
    : CBloonsBaseScreen("BloonSpawningScreen", s), background(0), closeButton(0), regrowButton(0), camoButton(0), regrowTick(0),
      camoTick(0), camoIcon(0), regrowIcon(0) {}
CBloonSpawningScreen::~CBloonSpawningScreen() {}
void CBloonSpawningScreen::Init(IScreenData *data) {
  CBaseScreen::Init(data);
  StartUsingAsset(CAssetBag::TEXTURE, "InGame");
  StartUsingAsset(CAssetBag::TEXTURE, "in_game_hud");
  background = new CSprite(0, 0, textures->GetSpriteInfoPtr("in_game_hud", "lower_hud_bg"), false);
  background->MoveTo(background->halfSize);
  closeButton = new CSpriteButton(touch, "Close", 0, 0, textures->GetSpriteInfoPtr("in_game_hud", "close_button"), true);
  closeButton->MoveTo(Vec2(closeButton->halfSize.x - background->halfSize.x, background->halfSize.y + closeButton->halfSize.y));
  closeButton->UseMatrixOf(background);
  closeButton->AddDelegate(SButtonDelegate(0xf, BUTTON_CLICKED, this));
  camoButton = new CSpriteButton(touch, "Camo", 0, 0, textures->GetSpriteInfoPtr("in_game_hud", "tower_thumbs_box"), false);
  camoButton->MoveTo(Vec2(background->halfSize.x - camoButton->halfSize.x - 8, -2 - camoButton->halfSize.y));
  camoButton->UseMatrixOf(background);
  camoButton->AddDelegate(SButtonDelegate(0xf, BUTTON_CLICKED, this));
  camoTick = new CSprite(0, 0, textures->GetSpriteInfoPtr("in_game_hud", "bloon_type_toggle"), false);
  camoTick->UseMatrixOf(camoButton);
  camoTick->SetVisible(camo);
  camoIcon = new CSprite(0, 0, textures->GetSpriteInfoPtr("in_game_hud", "camo_regen"), false);
  camoIcon->UseMatrixOf(background);
  camoIcon->MoveTo(Vec2(camoButton->GetX() - camoIcon->halfSize.x - 5, camoButton->GetY()));
  regrowButton = new CSpriteButton(touch, "Regen", 0, 0, textures->GetSpriteInfoPtr("in_game_hud", "tower_thumbs_box"), false);
  regrowButton->MoveTo(Vec2(background->halfSize.x - regrowButton->halfSize.x - 8, regrowButton->halfSize.y + 2));
  regrowButton->UseMatrixOf(background);
  regrowButton->AddDelegate(SButtonDelegate(0xf, BUTTON_CLICKED, this));
  regrowTick = new CSprite(0, 0, textures->GetSpriteInfoPtr("in_game_hud", "bloon_type_toggle"), false);
  regrowTick->UseMatrixOf(regrowButton);
  regrowTick->SetVisible(regrow);
  regrowIcon = new CSprite(0, 0, textures->GetSpriteInfoPtr("in_game_hud", "sandbox_regen"), false);
  regrowIcon->UseMatrixOf(background);
  regrowIcon->MoveTo(Vec2(regrowButton->GetX() - regrowIcon->halfSize.x - 5, regrowButton->GetY()));
  CreateButtons();
  SetCamo(camo);
  SetRegrow(regrow);
}
void CBloonSpawningScreen::SetCamo(bool on) {
  if (!camoTick) return;
  camoTick->visible = on;
  camo = on;
  for (size_t i = 0; i < buttons.size(); ++i) {
    if (!buttons[i]) continue;
    CBloon *bloon = buttons[i]->bloon;
    if (!bloon) continue;
    if (camo)
      bloon->ApplyStatus(new CCamoStatusEffect, false);
    else
      bloon->RemoveStatus(kCamo);
  }
}
void CBloonSpawningScreen::SetRegrow(bool on) {
  if (!regrowTick) return;
  regrowTick->visible = on;
  regrow = on;
  for (size_t i = 0; i < buttons.size(); ++i) {
    if (!buttons[i]) continue;
    CBloon *bloon = buttons[i]->bloon;
    if (!bloon) continue;
    if (regrow)
      bloon->ApplyStatus(new CRegenStatusEffect, false);
    else
      bloon->RemoveStatus(kRegen);
  }
}
void CBloonSpawningScreen::Uninit() {
  CBloonsBaseScreen::Uninit();
  if (camoTick) {
    delete camoTick;
    camoTick = 0;
  }
  if (regrowTick) {
    delete regrowTick;
    regrowTick = 0;
  }
  if (camoButton) {
    delete camoButton;
    camoButton = 0;
  }
  if (regrowButton) {
    delete regrowButton;
    regrowButton = 0;
  }
  if (closeButton) {
    delete closeButton;
    closeButton = 0;
  }
  if (background) {
    delete background;
    background = 0;
  }
  if (camoIcon) {
    delete camoIcon;
    camoIcon = 0;
  }
  if (regrowIcon) {
    delete regrowIcon;
    regrowIcon = 0;
  }
  for (size_t i = 0; i < buttons.size(); ++i) {
    if (buttons[i]) {
      delete buttons[i];
      buttons[i] = 0;
    }
  }
  buttons.clear();
}
void CBloonSpawningScreen::Draw() {
  if (background) background->Draw(false);
  if (closeButton) closeButton->Draw(false);
  if (regrowButton) regrowButton->Draw(false);
  if (camoButton) camoButton->Draw(false);
  if (regrowTick) regrowTick->Draw(false);
  if (camoTick) camoTick->Draw(false);
  if (regrowIcon) regrowIcon->Draw(true);
  if (camoIcon) camoIcon->Draw(true);
  for (size_t i = 0; i < buttons.size(); ++i) buttons[i]->Draw(false);
}
void CBloonSpawningScreen::UpdateInput(const float &dt) {
  if (closeButton) closeButton->UpdateTouches(dt);
  if (regrowButton) regrowButton->UpdateTouches(dt);
  if (camoButton) camoButton->UpdateTouches(dt);
  for (size_t i = 0; i < buttons.size(); ++i) buttons[i]->UpdateTouches(dt);
  if (!IsClosed() && touch->IsState(0, 8)) {
    Vec2 at = touch->GetPosition(0, 0);
    Vec2 start = touch->GetPosition(0, 3);
    if (background && !background->HitTest(at, 1) && !background->HitTest(start, 1)) Leave();
  }
}
void CBloonSpawningScreen::Update(const float &dt) {
  if (closeButton) closeButton->Update(dt);
  if (regrowButton) regrowButton->Update(dt);
  if (camoButton) camoButton->Update(dt);
  for (size_t i = 0; i < buttons.size(); ++i) buttons[i]->Update(dt);
}
void CBloonSpawningScreen::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (button == closeButton) {
    Leave();
  } else if (button == regrowButton) {
    SetRegrow(!regrow);
  } else if (button == camoButton) {
    SetCamo(!camo);
  } else {
    CBloonSelectionButton *chosen = dynamic_cast<CBloonSelectionButton *>(button);
    if (chosen) {
      CBloonFactory *types = systems->bloonTypes;
      CBloonManager *bloons = systems->bloons;
      CBloon *bloon = types->Make(chosen->type + ".bloon", 0);
      if (bloon) {
        if (camoTick && camoTick->visible) bloon->ApplyStatus(new CCamoStatusEffect, false);
        if (regrowTick && regrowTick->visible) bloon->ApplyStatus(new CRegenStatusEffect, false);
        bloons->Add(bloon);
      }
    }
  }
}
void CBloonSpawningScreen::Leave() { CBaseScreen::Close(this); }
void CBloonSpawningScreen::CreateButtons() {
  SSpriteInfo *box = textures->GetSpriteInfoPtr("in_game_hud", "tower_thumbs_box");
  CBloonFactory *types = systems->bloonTypes;
  std::vector<std::string> names;
  types->GetNames(0, names);
  SSpriteInfo *inside = textures->GetSpriteInfoPtr("in_game_hud", "tower_thumbs_box");
  unsigned x = box->width + 20;
  float half = box->height * 0.5f;
  unsigned y = half + 2;
  float least = inside->height * 0.5f;
  float most = inside->height * 1.1f;
  for (size_t i = 0; names.size() > i; ++i) {
    if (!IsShown(names[i])) continue;
    CBloonSelectionButton *button =
        new CBloonSelectionButton(touch, box, names[i], types->Make(names[i] + ".bloon", 0), x, y, least, most);
    button->AddDelegate(SButtonDelegate(0xf, BUTTON_CLICKED, this));
    buttons.push_back(button);
    if (i == 7) {
      y = box->height + 5 + y;
      x = box->width + 20;
    } else {
      x = box->width + 15 + x;
    }
  }
}
bool CBloonSpawningScreen::IsShown(std::string type) {
  return !(type == "TestBloon" || type == "Bloonarius" || type == "Blastapopoulos" || type == "Vortex" || type == "Dreadbloon" ||
           type == "Golden");
}
