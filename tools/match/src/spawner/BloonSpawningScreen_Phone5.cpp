// The bloon spawner on wide phones: two columns at the side.
// MATCH 0x7197f0 _GLOBAL__sub_I_BloonSpawningScreen_Phone5.cpp
// MATCH 0x719dbc _ZN27CBloonSpawningScreen_Phone5C2EP19CGameSystemPointers
// MATCH 0x719dec _ZN27CBloonSpawningScreen_Phone5D2Ev
// MATCH 0x719df0 _ZThn392_N27CBloonSpawningScreen_Phone5D1Ev
// MATCH 0x719df8 _ZN27CBloonSpawningScreen_Phone5D0Ev
// MATCH 0x719e10 _ZThn392_N27CBloonSpawningScreen_Phone5D0Ev
// MATCH 0x719e2c _ZN27CBloonSpawningScreen_Phone54InitEP11IScreenData
// MATCH 0x71a6fc _ZN27CBloonSpawningScreen_Phone513CreateButtonsEv
// MATCH 0x71acfc _ZN27CBloonSpawningScreen_Phone511UpdateInputERKf
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "../constants/effect_names.h"
#include "spawner.h"

CBloonSpawningScreen_Phone5::CBloonSpawningScreen_Phone5(CGameSystemPointers *s) : CBloonSpawningScreen(s) {
  columns[0] = 0;
  columns[1] = 0;
}
CBloonSpawningScreen_Phone5::~CBloonSpawningScreen_Phone5() {}
void CBloonSpawningScreen_Phone5::Init(IScreenData *data) {
  CBaseScreen::Init(data);
  StartUsingAsset(CAssetBag::TEXTURE, "InGame");
  StartUsingAsset(CAssetBag::TEXTURE, "in_game_hud");
  background = new CBasePositionableObject;
  SSpriteInfo *side = textures->GetSpriteInfoPtr("in_game_hud", "side_hud_bg");
  background->SetSize(Vec2(side->width, side->height));
  background->MoveTo(Vec2(CScreen::Instance()->width - background->halfSize.x + GetSideMargin(), background->halfSize.y));
  float width = background->GetWidth() - GetSideMargin();
  float centre = CScreen::Instance()->width - background->halfSize.x + GetSideMargin();
  columns[0] = centre + width * -0.22 - GetSideMargin() * 0.5f;
  columns[1] = centre + width * 0.24 - GetSideMargin() * 0.5f;
  camoButton = new CSpriteButton(touch, "Camo", 0, 0, textures->GetSpriteInfoPtr("in_game_hud", "tower_thumbs_box"), true);
  camoButton->MoveTo(Vec2(columns[0], CScreen::Instance()->height - camoButton->halfSize.y - 3));
  camoButton->AddDelegate(SButtonDelegate(0xf, BUTTON_CLICKED, this));
  camoTick = new CSprite(0, 0, textures->GetSpriteInfoPtr("in_game_hud", "bloon_type_toggle"), false);
  camoTick->UseMatrixOf(camoButton);
  camoTick->SetVisible(camo);
  camoIcon = new CSprite(0, 0, textures->GetSpriteInfoPtr("in_game_hud", "sandbox_camo"), false);
  camoIcon->MoveTo(Vec2(camoButton->GetX(), camoButton->GetY() - camoIcon->GetHeight() + 4));
  regrowButton = new CSpriteButton(touch, "Regen", 0, 0, textures->GetSpriteInfoPtr("in_game_hud", "tower_thumbs_box"), true);
  regrowButton->MoveTo(Vec2(columns[1], CScreen::Instance()->height - regrowButton->halfSize.y - 3));
  regrowButton->AddDelegate(SButtonDelegate(0xf, BUTTON_CLICKED, this));
  regrowTick = new CSprite(0, 0, textures->GetSpriteInfoPtr("in_game_hud", "bloon_type_toggle"), false);
  regrowTick->UseMatrixOf(regrowButton);
  regrowTick->SetVisible(regrow);
  regrowIcon = new CSprite(0, 0, textures->GetSpriteInfoPtr("in_game_hud", "sandbox_regen"), false);
  regrowIcon->MoveTo(Vec2(regrowButton->GetX(), camoIcon->GetY()));
  CreateButtons();
  SetCamo(camo);
  SetRegrow(regrow);
}
void CBloonSpawningScreen_Phone5::CreateButtons() {
  SSpriteInfo *box = textures->GetSpriteInfoPtr("in_game_hud", "tower_thumbs_box");
  CBloonFactory *types = systems->bloonTypes;
  std::vector<std::string> names;
  types->GetNames(0, names);
  SSpriteInfo *inside = textures->GetSpriteInfoPtr("in_game_hud", "tower_thumbs_box");
  float half = box->height * 0.5f;
  unsigned x = columns[0];
  unsigned y = half + 3;
  float least = inside->height * 0.5f;
  float most = inside->height * 1.1f;
  int count = 0;
  for (size_t i = 0; names.size() > i; ++i) {
    if (!IsShown(names[i])) continue;
    CBloonSelectionButton *button =
        new CBloonSelectionButton(touch, box, names[i], types->Make(names[i] + ".bloon", 0), x, y, least, most);
    button->AddDelegate(SButtonDelegate(0xf, BUTTON_CLICKED, this));
    buttons.push_back(button);
    ++count;
    if (count % 2 == 0) {
      y = box->height + 3 + y;
      x = columns[0];
    } else {
      x = columns[1];
    }
  }
}
void CBloonSpawningScreen_Phone5::UpdateInput(const float &dt) {
  if (closeButton) closeButton->UpdateTouches(dt);
  if (regrowButton) regrowButton->UpdateTouches(dt);
  if (camoButton) camoButton->UpdateTouches(dt);
  for (size_t i = 0; i < buttons.size(); ++i) buttons[i]->UpdateTouches(dt);
}
