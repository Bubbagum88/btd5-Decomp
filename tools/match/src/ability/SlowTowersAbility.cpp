// Vortex: every 7 seconds a pulse slows the towers around it.
// MATCH 0x538110 _GLOBAL__sub_I_SlowTowersAbility.cpp
// MATCH 0x538678 _ZN18CSlowTowersAbilityC2EP19CGameSystemPointersP6CBloonjiNSt6__ndk16vectorIfNS4_9allocatorIfEEEENS5_IiNS6_IiEEEE
// MATCH 0x538b6c _ZN18CSlowTowersAbilityD2Ev
// MATCH 0x538c64 _ZThn32_N18CSlowTowersAbilityD1Ev
// MATCH 0x538c6c _ZN18CSlowTowersAbilityD0Ev
// MATCH 0x538c84 _ZThn32_N18CSlowTowersAbilityD0Ev
// MATCH 0x538ca0 _ZN18CSlowTowersAbility6UpdateERKf
// MATCH 0x538d2c _ZN18CSlowTowersAbility11UpdateLevelEv
// MATCH 0x538e24 _ZN18CSlowTowersAbility12UpdateSlowedERKf
// MATCH 0x538f4c _ZN18CSlowTowersAbility5PulseEv
// MATCH 0x5390c0 _ZN18CSlowTowersAbility10DrawTowersEv
// MATCH 0x539118 _ZN18CSlowTowersAbility4DrawEv
// MATCH 0x53912c _ZN18CSlowTowersAbility4SlowEP10CBaseTower
// MATCH 0x5393c4 _ZN18CSlowTowersAbility2OnEP18CTowerRemovedEventPb
// MATCH 0x539478 _ZThn32_N18CSlowTowersAbility2OnEP18CTowerRemovedEventPb
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "bloon_ability.h"
#include "weapon_task.h"
#include "tower_manager.h"

typedef size_t CShader;                                              // hash of its name
void LoadShader(const std::string &name, const std::string &vertex, const std::string &fragment);  // 0xc6da64
struct Shaders {
  void *unknown0[4];
  CShader cutout;              // +0x20
};
extern __attribute__((visibility("hidden"))) Shaders shaders;        // 0xba6d50

// FNV-1a, with its start and its prime as arguments. Nothing in this file reads the value.
unsigned long HashText(const char *text, unsigned start = 0x811c9dc5, unsigned prime = 0x1000193);  // 0x83d424
static const unsigned long kCutoutHash = HashText("default_cutout");

static inline void Free(AffectedTower t) {
  t.tower->modifiers.Remove(1, t.modifier);
  t.effect->UseMatrixOf(0);
  delete t.effect;
}

const float kSlowTime = 6;
const float kPulseTime = 7;

// The higher the boss level, the weaker the slowdown: every level adds 0.01 to the factor.
CSlowTowersAbility::CSlowTowersAbility(CGameSystemPointers *s, CBloon *b, unsigned t, int c, std::vector<float> v,
                                       std::vector<int> r)
    : CBloonAbility(s, b, t), health(b->health), levels(c), level(0), radii(r), scales(v), left(0) {
  CObserver<CTowerRemovedEvent>::Observe(s->events);
  maxHealth = systems->boss->health;
  level = levels - health / maxHealth * levels;
  int round = systems->boss->level;
  for (size_t i = 0; i < scales.size(); ++i) scales[i] += round / 100.f;
  LoadShader("default_cutout", "", "");
  sprite.reset(new CCompoundSprite(
      Vec2(0, 0), s->textures->GetCompoundSprite("Assets/JSON/WeaponSprites/", "SupplyDropAbility.json", true), 0));
  sprite->visible = false;
  sprite->SetScale(Vec2(2, 2));
  CShader shader = shaders.cutout;
  sprite->SetShader(shader);
}

// Doesn't take the slowdown off the towers.
CSlowTowersAbility::~CSlowTowersAbility() {
  for (size_t i = 0; i < slowed.size(); ++i) delete slowed[i].effect;
}

void CSlowTowersAbility::Update(const float &dt) {
  UpdateLevel();
  UpdateSlowed(dt);
  left -= dt;
  if (left <= 0) {
    Pulse();
    left = kPulseTime;
  }
  if (sprite) {
    sprite->Update(dt);
    if (sprite->timeline->state == 0) sprite->visible = false;
  }
}

// A new level frees all towers.
void CSlowTowersAbility::UpdateLevel() {
  float h = Positive(bloon->health);
  int now = levels - h / maxHealth * levels;
  if (level != now) {
    level = now;
    if (slowed.size())
      for (size_t i = 0; i < slowed.size(); ++i) Free(slowed[i]);
    slowed.clear();
  }
  if (level == levels) --level;
}

void CSlowTowersAbility::UpdateSlowed(const float &dt) {
  for (size_t i = 0; i < slowed.size(); ++i) {
    slowed[i].left -= dt;
    slowed[i].effect->MoveTo(slowed[i].tower->GetPosition());
    slowed[i].effect->Update(dt);
  }
  for (std::vector<AffectedTower>::iterator i = slowed.begin(); i != slowed.end();) {
    if (i->left <= 0) {
      Free(*i);
      i = slowed.erase(i);
    } else {
      ++i;
    }
  }
}

// Towers that are slowed already don't get more time.
void CSlowTowersAbility::Pulse() {
  sprite->MoveTo(bloon->GetPosition());
  sprite->visible = true;
  sprite->timeline->SetTime(0, false);
  sprite->timeline->Play(false);
  float radius = bloon->GetRadius() + radii[level];
  std::vector<CBaseTower *> towers;
  systems->towers->GetInRange(bloon->GetPosition(), radius, towers);
  for (size_t i = 0; i < towers.size(); ++i) {
    bool isNew = true;
    for (size_t j = 0; j < slowed.size(); ++j)
      if (towers.at(i) == slowed[j].tower) {
        isNew = false;
        break;
      }
    if (isNew) Slow(towers.at(i));
  }
}

void CSlowTowersAbility::DrawTowers() {
  for (size_t i = 0; i < slowed.size(); ++i) slowed[i].effect->Draw(1);
}
void CSlowTowersAbility::Draw() { sprite->Draw(1); }

void CSlowTowersAbility::Slow(CBaseTower *tower) {
  CTowerStatModifier m;
  m.fireDelay = StatChange(scales.at(level), 0);
  m.cooldown = StatChange(scales.at(level), 0);
  AffectedTower t;
  t.tower = tower;
  t.modifier = tower->modifiers.Add(m, 1);
  t.left = kSlowTime;
  t.effect = new CCompoundSprite(
      Vec2(0, 0), systems->textures->GetCompoundSprite("Assets/JSON/BloonAbilitySprites/", "slow_fx.json", true), 0);
  t.effect->timeline->Loop(false);
  t.effect->MoveTo(tower->GetPosition());
  slowed.push_back(t);
}

void CSlowTowersAbility::On(CTowerRemovedEvent *event, bool *stop) {
  for (std::vector<AffectedTower>::iterator i = slowed.begin(); i != slowed.end(); ++i)
    if (i->tower == event->tower) {
      int id = i->modifier;
      CCompoundSprite *effect = i->effect;
      event->tower->modifiers.Remove(1, id);
      effect->UseMatrixOf(0);
      delete effect;
      slowed.erase(i);
      break;
    }
}
