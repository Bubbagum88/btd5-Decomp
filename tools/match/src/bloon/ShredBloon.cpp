// The Bloonchipper's hold.
// MATCH 0x54eb28 _GLOBAL__sub_I_ShredBloon.cpp
// MATCH 0x54f06c _ZN11CShredBloonC2Effjb
// MATCH 0x54f0d0 _ZN11CShredBloonD2Ev
// MATCH 0x54f108 _ZN11CShredBloonD0Ev
// MATCH 0x54f148 _ZN11CShredBloon7OnApplyEv
// MATCH 0x54f618 _ZNK11CShredBloon5CloneEv
// MATCH 0x54f6c0 _ZNK11CShredBloon7GetFlagEv
// MATCH 0x54f6c8 _ZN11CShredBloon6UpdateERKf
// MATCH 0x54f8b8 _ZN11CShredBloon4DrawEv
// MATCH 0x54f8bc _ZN11CShredBloon8OnRemoveEv
// MATCH 0x54f9a4 _ZN20CBloonLeftStoreEventD0Ev
#include "../constants/pixel_formats.h"
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "status_effect.h"

CShredBloon::CShredBloon(float d, float i, unsigned dmg, bool all)
    : CStatusEffect(-1), baseInterval(i), interval(i), time(0), hits(0), damage(dmg), allLayers(all), sprite(0) {
  duration = d;
  left = d;
}

CShredBloon::~CShredBloon() {
  if (sprite) {
    delete sprite;
    sprite = 0;
  }
}

void CShredBloon::OnApply() {
  bloon->RemoveStatus(kBloonChipperSuck | kVac | kMoveToPath | kIce);
  if (tower) {
    std::string folder = "Assets/JSON/WeaponSprites/";
    SCompoundSpriteDef *def;
    if (bloon->GetTypeFlag() == 0x2000) {
      def = tower->systems->textures->GetCompoundSprite(folder, "moab_destruction.json", true);
      sprite = new CCompoundSprite(Vec2(0, 0), def, 0);
    } else if (bloon->GetTypeFlag() == 0x4000) {
      def = tower->systems->textures->GetCompoundSprite(folder, "bfb_destruction.json", true);
      sprite = new CCompoundSprite(Vec2(0, 0), def, 0);
    } else if (bloon->GetTypeFlag() == 0x8000) {
      def = tower->systems->textures->GetCompoundSprite(folder, "zomg_destruction.json", true);
      sprite = new CCompoundSprite(Vec2(0, 0), def, 0);
    }
    if (sprite) {
      sprite->UseMatrixOf(tower->sprite->GetPart(1));
      sprite->timeline->state = 0;
      for (unsigned i = 0; i < sprite->parts.size(); ++i) {
        CSprite *part = sprite->parts[i];
        if (part && part->kind == 2) dynamic_cast<CCompoundSprite *>(part)->timeline->Loop(false);
      }
    }
  }
  bloon->visible = false;
  bloon->offTrack = true;
  bloon->flag297 = false;
  bloon->state.frozen = false;
  bloon->state.canBeHit = false;
  if (tower) bloon->MoveTo(tower->GetPosition());
  if (left < baseInterval) {
    hits = 0;
  } else if (bloon->GetTypeFlag() == 0x800) {
    left = baseInterval;
    hits = bloon->health;
    left = baseInterval * hits;
    damage = 1;
  } else if (bloon->GetTypeFlag() == 0x2000) {
    left = baseInterval;
    if (baseInterval < 1) left = interval = 0.8f;
    hits = 2;
    left = left * hits;
    damage = 100;
  } else {
    bool big = bloon->GetTypeFlag() >= 0x4000;
    left = baseInterval;
    if (big) {
      if (baseInterval < 1) left = interval = 0.8f;
      hits = 6;
      left = left * hits;
      damage = 100;
    } else {
      hits = 1;
    }
  }
}

void CShredBloon::OnRemove() {
  if (!bloon->popped) {
    tower->systems->events->Send(new CBloonLeftStoreEvent(bloon));
    bloon->visible = true;
    bloon->flag297 = false;
    bloon->state.frozen = false;
    bloon->state.canBeHit = true;
    CStatusEffect *e = new CMoveOnCurveStatusEffect(0.8f);
    e->SetTower(tower);
    bloon->RemoveStatus(kBloonChipperSuck);
    bloon->ApplyStatus(e, false);
  }
}

void CShredBloon::Update(const float &dt) {
  if (sprite) sprite->Update(dt);
  left -= dt;
  if (left < 0 && hits == 0) expired = true;
  if (interval >= 0 && !expired && hits) {
    time += dt;
    if (sprite && time >= interval * hits - sprite->timeline->length && sprite->timeline->state == 0 &&
        sprite->timeline->time <= 0.001f)
      sprite->timeline->Play(false);
    if (time >= interval - 0.0001f) {
      time -= interval;
      --hits;
      if (allLayers && bloon->GetTypeFlag() < 0x2000) {
        CStatusEffect *e = new CMultiLayerDamageEffect(false);
        e->SetLayers(1000);
        if (tower) e->SetTower(tower);
        bloon->ApplyStatus(e, false);
      }
      bloon->TakeDamage(damage, 8, false);
      if (tower && bloon->popped) {
        if (bloon->GetTypeFlag() >= 0x2000) {
          hits = 0;
          left = 0;
        }
        tower->AddPops(1, bloon);
      }
    }
  }
}

CStatusEffect *CShredBloon::Clone() const {
  CShredBloon *e = new CShredBloon(duration, baseInterval, damage, allLayers);
  e->layers = layers;
  e->layersLeft = layersLeft;
  e->left = left;
  e->SetTower(tower);
  return e;
}
