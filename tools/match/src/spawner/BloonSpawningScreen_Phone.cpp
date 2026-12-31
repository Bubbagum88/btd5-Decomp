// The bloon spawner on phones: slides in from above.
// MATCH 0x717ee0 _GLOBAL__sub_I_BloonSpawningScreen_Phone.cpp
// MATCH 0x718424 _ZN26CBloonSpawningScreen_PhoneC2EP19CGameSystemPointers
// MATCH 0x718464 _ZN26CBloonSpawningScreen_PhoneD2Ev
// MATCH 0x718468 _ZThn392_N26CBloonSpawningScreen_PhoneD1Ev
// MATCH 0x718470 _ZN26CBloonSpawningScreen_PhoneD0Ev
// MATCH 0x718488 _ZThn392_N26CBloonSpawningScreen_PhoneD0Ev
// MATCH 0x7184a4 _ZN26CBloonSpawningScreen_Phone4InitEP11IScreenData
// MATCH 0x719024 _ZN26CBloonSpawningScreen_Phone11UpdateInputERKf
// MATCH 0x7190ac _ZN26CBloonSpawningScreen_Phone6UpdateERKf
// MATCH 0x719204 _ZN26CBloonSpawningScreen_Phone4ShowEv
// MATCH 0x719220 _ZN26CBloonSpawningScreen_Phone6UninitEv
// MATCH 0x719258 _ZN26CBloonSpawningScreen_Phone5LeaveEv
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "spawner.h"

CBloonSpawningScreen_Phone::CBloonSpawningScreen_Phone(CGameSystemPointers *s) : CBloonSpawningScreen(s), slide(-1), root(0) {
  flags |= STOPS_INPUT;
}
CBloonSpawningScreen_Phone::~CBloonSpawningScreen_Phone() {}
void CBloonSpawningScreen_Phone::Init(IScreenData *data) {
  CBaseScreen::Init(data);
  StartUsingAsset(CAssetBag::TEXTURE, "InGame");
  StartUsingAsset(CAssetBag::TEXTURE, "in_game_hud");
  root = new CBasePositionableObject;
  root->SetY(-CScreen::Instance()->height);
  float centre = CScreen::Instance()->width / 2;
  background = new CSprite(0, 0, textures->GetSpriteInfoPtr("in_game_hud", "lower_hud_bg"), false);
  background->MoveTo(background->halfSize);
  background->SetScaleY(-1);
  background->UseMatrixOf(root);
  root->MoveTo(centre - background->halfSize.x, -CScreen::Instance()->height);
  closeButton = new CSpriteButton(touch, "Close", 0, 0, textures->GetSpriteInfoPtr("in_game_hud", "close_button"), true);
  closeButton->MoveTo(background->GetPosition() +
                      Vec2(closeButton->halfSize.x - background->halfSize.x, background->halfSize.y));
  closeButton->AddDelegate(SButtonDelegate(0xf, BUTTON_CLICKED, this));
  closeButton->UseMatrixOf(root);
  if (background->GetWidth() > CScreen::Instance()->width) {
    closeButton->MoveTo(background->GetPosition() +
                        Vec2(-(CScreen::Instance()->width / 2) + closeButton->halfSize.x, background->halfSize.y));
  }
  camoButton = new CSpriteButton(touch, "Camo", 0, 0, textures->GetSpriteInfoPtr("in_game_hud", "tower_thumbs_box"), true);
  camoButton->MoveTo(background->GetPosition() +
                     Vec2(background->halfSize.x - camoButton->halfSize.x - 8, -6 - camoButton->halfSize.y));
  camoButton->AddDelegate(SButtonDelegate(0xf, BUTTON_CLICKED, this));
  camoButton->UseMatrixOf(root);
  camoTick = new CSprite(0, 0, textures->GetSpriteInfoPtr("in_game_hud", "bloon_type_toggle"), false);
  camoTick->UseMatrixOf(camoButton);
  camoTick->SetVisible(camo);
  camoIcon = new CSprite(0, 0, textures->GetSpriteInfoPtr("in_game_hud", "sandbox_camo"), false);
  camoIcon->MoveTo(Vec2(camoButton->GetX() - camoIcon->GetWidth() - 7, camoButton->GetY()));
  camoIcon->UseMatrixOf(root);
  regrowButton = new CSpriteButton(touch, "Regen", 0, 0, textures->GetSpriteInfoPtr("in_game_hud", "tower_thumbs_box"), true);
  regrowButton->MoveTo(background->GetPosition() +
                       Vec2(background->halfSize.x - regrowButton->halfSize.x - 8, regrowButton->halfSize.y - 2));
  regrowButton->AddDelegate(SButtonDelegate(0xf, BUTTON_CLICKED, this));
  regrowButton->UseMatrixOf(root);
  regrowTick = new CSprite(0, 0, textures->GetSpriteInfoPtr("in_game_hud", "bloon_type_toggle"), false);
  regrowTick->UseMatrixOf(regrowButton);
  regrowTick->SetVisible(regrow);
  regrowIcon = new CSprite(0, 0, textures->GetSpriteInfoPtr("in_game_hud", "sandbox_regen"), false);
  regrowIcon->MoveTo(Vec2(camoIcon->GetX(), regrowButton->GetY()));
  regrowIcon->UseMatrixOf(root);
  CreateButtons();
  for (size_t i = 0; i < buttons.size(); ++i) buttons[i]->UseMatrixOf(root);
  SetCamo(camo);
  SetRegrow(regrow);
  slide = transitions->Create(0, 1, 1, 0.2f, TRANSITION_LINEAR, 0, true);
  transitions->Restart(slide);
  transitions->Pause(slide);
  root->UpdateMatrix(0);
}
void CBloonSpawningScreen_Phone::UpdateInput(const float &dt) {
  if (transitions->IsPaused(slide)) CBloonSpawningScreen::UpdateInput(dt);
}
void CBloonSpawningScreen_Phone::Update(const float &dt) {
  CBloonSpawningScreen::Update(dt);
  if (!transitions->IsPaused(slide)) {
    root->SetY(Math::Lerp(-CScreen::Instance()->height, 0, transitions->GetValue(slide)));
    if (transitions->IsOver(slide)) {
      transitions->Pause(slide);
      if (root->GetY() < 0) CBaseScreen::Close(this);
    }
  }
}
void CBloonSpawningScreen_Phone::Show() {
  CBaseScreen::Show();
  transitions->Resume(slide);
}
void CBloonSpawningScreen_Phone::Uninit() {
  CBloonSpawningScreen::Uninit();
  transitions->DeleteTransition(slide);
  if (root) {
    delete root;
    root = 0;
  }
}
void CBloonSpawningScreen_Phone::Leave() {
  transitions->Set(slide, 1, 0, 1, 0.2f, TRANSITION_LINEAR, 0, true);
  transitions->Restart(slide);
  transitions->Resume(slide);
}
