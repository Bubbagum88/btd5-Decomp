// Effects that change a bloon's speed.
// MATCH 0x903d44 _ZN24CModifySpeedStatusEffectC2Ejffi
// MATCH 0x903d9c _ZN24CModifySpeedStatusEffectD2Ev
// MATCH 0x903da0 _ZN24CModifySpeedStatusEffectD0Ev
// MATCH 0x903dc4 _ZN24CModifySpeedStatusEffect7OnApplyEv
// MATCH 0x903dc8 _ZNK24CModifySpeedStatusEffect11ModifySpeedEf
// MATCH 0x903dd4 _ZN24CModifySpeedStatusEffect4DrawEv
// MATCH 0x903dd8 _ZNK24CModifySpeedStatusEffect5CloneEv
// MATCH 0x902c50 _ZNK24CModifySpeedStatusEffect7GetFlagEv
// MATCH 0x903e64 _ZNK24CModifySpeedStatusEffect10CopyLayersEP13CStatusEffect
// MATCH 0x903e7c _ZN24CModifySpeedStatusEffect6UpdateERKf
// MATCH 0x903eac _ZN24CModifySpeedStatusEffect8OnRemoveEv
// MATCH 0x903eb0 _ZN28CBossModifySpeedStatusEffectC2Ejffi
// MATCH 0x903f24 _ZN28CBossModifySpeedStatusEffectD2Ev
// MATCH 0x903ff4 _ZN28CBossModifySpeedStatusEffectD0Ev
// MATCH 0x904018 _ZN28CBossModifySpeedStatusEffect7OnApplyEv
// MATCH 0x90437c _ZNK28CBossModifySpeedStatusEffect11ModifySpeedEf
// MATCH 0x904394 _ZN28CBossModifySpeedStatusEffect4DrawEv
// MATCH 0x9043e4 _ZN28CBossModifySpeedStatusEffect6UpdateERKf
// MATCH 0x66b26c _ZNSt6__ndk16vectorI5CVec2NS_9allocatorIS1_EEE21__push_back_slow_pathIS1_EEvOT_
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
    CVec2 at = bloon->GetPosition();
    while (spriteTime >= kSpriteInterval) {
      spriteTime -= kSpriteInterval;
      for (size_t i = 0; i < 4; ++i) {
        if (playing == sprites.size()) {
          sprites.push_back(new CCompoundSprite(CVec2(0, 0), defs[i], 0));
          directions.push_back(CVec2(0, 0));
        }
        CVec2 &direction = directions[playing];
        direction = CVec2(1, 0);
        direction.SetAngle(ToRadians(bloon->angle + 180));
        CCompoundSprite *s = sprites[playing];
        const float range = 50;
        s->MoveTo(at + CVec2(Lerp(-range, range, RandomUnit()), Lerp(-range, range, RandomUnit())));
        s->timeline->SetTime(0, false);
        s->timeline->Play(false);
        ++playing;
      }
    }
  }
}
