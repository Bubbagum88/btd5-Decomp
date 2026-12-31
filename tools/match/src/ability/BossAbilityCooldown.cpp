// CBossAbilityCooldown: grey icon that fills up.
// MATCH 0x4c9bf4 _GLOBAL__sub_I_BossAbilityCooldown.cpp
// MATCH 0x4ca164 _ZN20CBossAbilityCooldownC2EP19CGameSystemPointersP11SSpriteInfoib
// MATCH 0x4ca5b4 _ZN20CBossAbilityCooldownD2Ev
// MATCH 0x4ca604 _ZN20CBossAbilityCooldownD0Ev
// MATCH 0x4ca65c _ZN20CBossAbilityCooldown4DrawEb
// MATCH 0x4ca708 _ZN20CBossAbilityCooldown6UpdateERKf
// MATCH 0x4ca70c _ZN20CBossAbilityCooldown11SetProgressEf
// MATCH 0x4ca770 _ZN20CBossAbilityCooldown12ShowCurrencyEb
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/easing_names.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "boss_display.h"

static ShaderId gSaturationShader = HashName("saturation_default_alpha");

CBossAbilityCooldown::CBossAbilityCooldown(CGameSystemPointers *s, SSpriteInfo *info, int reward, bool small)
    : systems(s), icon(0), currency(0), clip(0) {
  LoadShader("saturation_default_alpha");
  clip = new BTD5::CScissorObject;
  clip->SetSize(Vec2(50, 0));
  clip->UseMatrixOf(this);
  clip->SetAnchorY(3);
  icon = new CSprite(0, 0, info, false);
  icon->SetShader(gSaturationShader);
  icon->UseMatrixOf(clip);
  if (reward > 0) {
    currency = new CSprite(0, 0, systems->textures->GetSpriteInfoPtr("in_game_hud", "boss_currency_icon"), false);
    currency->UseMatrixOf(icon);
    currency->MoveTo(-10, -10);
    currency->SetShader(gSaturationShader);
    height = icon->GetScaledHeight() + 10 + currency->GetScaledHeight();
  } else {
    height = icon->GetScaledHeight() + 10;
  }
  if (small) {
    clip->SetY(-2 - GetHalfHeight());
    icon->SetY(GetHalfHeight() + 2);
    height += 2;
  } else {
    clip->SetY(-4 - GetHalfHeight());
    icon->SetY(GetHalfHeight() + 4);
    height += 4;
  }
  transition = systems->transitions->Create(0, true);
}
CBossAbilityCooldown::~CBossAbilityCooldown() {
  DeleteChildren();
  systems->transitions->DeleteTransition(transition);
}
void CBossAbilityCooldown::Draw(bool pass) {
  SetUniform(gSaturationShader, "saturation", new float(0), 4, 0);
  CBasePositionableObject::Draw(pass);
}
void CBossAbilityCooldown::Update(const float &) {}
void CBossAbilityCooldown::SetProgress(float progress) {
  clip->SetHeight((1 - progress) * height);
  if (progress == 0) clip->SetHeight(height * progress);
}
void CBossAbilityCooldown::ShowCurrency(bool show) {
  if (currency) currency->visible = show;
}
