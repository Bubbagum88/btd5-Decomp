// Effects that change a bloon's speed.
// MATCH 0x547850 _GLOBAL__sub_I_ModifySpeedStatusEffect.cpp
// MATCH 0x547d94 _ZN24CModifySpeedStatusEffectC2Ejffi
// MATCH 0x547de4 _ZN24CModifySpeedStatusEffectD2Ev
// MATCH 0x547de8 _ZN24CModifySpeedStatusEffectD0Ev
// MATCH 0x547e00 _ZN24CModifySpeedStatusEffect7OnApplyEv
// MATCH 0x547e04 _ZNK24CModifySpeedStatusEffect11ModifySpeedEf
// MATCH 0x547e10 _ZN24CModifySpeedStatusEffect4DrawEv
// MATCH 0x547e14 _ZNK24CModifySpeedStatusEffect5CloneEv
// MATCH 0x547e90 _ZNK24CModifySpeedStatusEffect10CopyLayersEP13CStatusEffect
// MATCH 0x547ea8 _ZN24CModifySpeedStatusEffect6UpdateERKf
// MATCH 0x547ed8 _ZN24CModifySpeedStatusEffect8OnRemoveEv
// MATCH 0x547edc _ZN28CBossModifySpeedStatusEffectC2Ejffi
// MATCH 0x547f40 _ZN28CBossModifySpeedStatusEffectD2Ev
// MATCH 0x547fd4 _ZN28CBossModifySpeedStatusEffectD0Ev
// MATCH 0x548070 _ZN28CBossModifySpeedStatusEffect7OnApplyEv
// MATCH 0x548344 _ZNK28CBossModifySpeedStatusEffect11ModifySpeedEf
// MATCH 0x548358 _ZN28CBossModifySpeedStatusEffect4DrawEv
// MATCH 0x5483a4 _ZN28CBossModifySpeedStatusEffect6UpdateERKf
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "status_effect.h"

CModifySpeedStatusEffect::CModifySpeedStatusEffect(unsigned f, float s, float d, int n)
    : CStatusEffect(n), flag(f), speed(s), time(0) {
  duration = d;
}

CModifySpeedStatusEffect::~CModifySpeedStatusEffect() {}

CStatusEffect *CModifySpeedStatusEffect::Clone() const {
  CModifySpeedStatusEffect *e = new CModifySpeedStatusEffect(flag, speed, duration, layers);
  CopyLayers(e);
  return e;
}

void CModifySpeedStatusEffect::CopyLayers(CStatusEffect *to) const {
  if (!to) return;
  to->SetLayers(layers);
  to->layersLeft = layersLeft;
}

void CModifySpeedStatusEffect::Update(const float &dt) {
  if (duration >= 0) {
    time += dt;
    if (time >= duration) expired = true;
  }
}

const float kSpriteInterval = 0.075f;

CBossModifySpeedStatusEffect::CBossModifySpeedStatusEffect(unsigned f, float s, float d, int n)
    : CModifySpeedStatusEffect(f, s, d, n), playing(0), spriteTime(0), defs() {}

CBossModifySpeedStatusEffect::~CBossModifySpeedStatusEffect() {
  for (size_t i = 0; i < sprites.size(); ++i) delete sprites[i];
}

void CBossModifySpeedStatusEffect::OnApply() {
  spriteTime = 0;
  CTextureManager *textures = tower->systems->textures;
  defs[0] = textures->GetCompoundSprite("Assets/JSON/BloonAbilitySprites/", "blast_fx_dust.json", true);
  defs[1] = textures->GetCompoundSprite("Assets/JSON/BloonAbilitySprites/", "blast_fx_wind.json", true);
  defs[2] = textures->GetCompoundSprite("Assets/JSON/BloonAbilitySprites/", "blast_fx_green_leaf.json", true);
  defs[3] = textures->GetCompoundSprite("Assets/JSON/BloonAbilitySprites/", "blast_fx_green_red.json", true);
}

// Sets the speed, where the plain effect multiplies it.
float CBossModifySpeedStatusEffect::ModifySpeed(float s) const { return time >= duration ? s : speed; }

void CBossModifySpeedStatusEffect::Draw() {
  for (size_t i = 0; i < playing; ++i) sprites[i]->Draw(1);
}

void CBossModifySpeedStatusEffect::Update(const float &dt) {
  if (duration >= 0) {
    time += dt;
    if (time >= duration) {
      speed = 1;
      if (playing == 0) expired = true;
    }
  }
  for (size_t i = 0; i < playing;) {
    CCompoundSprite *s = sprites[i];
    s->Update(dt);
    s->MoveTo(s->GetPosition() + directions[i] * dt * 50);
    if (s->timeline->state == 0) {
      std::swap(sprites[i], sprites[playing - 1]);
      std::swap(directions[i], directions[playing - 1]);
      --playing;
    } else {
      ++i;
    }
  }
  if (time < duration) {
    spriteTime += dt;
    Vec2 at = bloon->GetPosition();
    while (spriteTime >= kSpriteInterval) {
      spriteTime -= kSpriteInterval;
      for (size_t i = 0; i < 4; ++i) {
        if (playing == sprites.size()) {
          sprites.push_back(new CCompoundSprite(Vec2(0, 0), defs[i], 0));
          directions.push_back(Vec2(0, 0));
        }
        Vec2 &direction = directions[playing];
        direction = Vec2(1, 0);
        direction.SetAngle(ToRadians(bloon->angle + 180));
        CCompoundSprite *s = sprites[playing];
        const float range = 50;
        s->MoveTo(at + Vec2(Lerp(-range, range, RandomUnit()), Lerp(-range, range, RandomUnit())));
        s->timeline->SetTime(0, false);
        s->timeline->Play(false);
        ++playing;
      }
    }
  }
}
