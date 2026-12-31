// Vortex: every 7 seconds a pulse slows the towers around it.
// MATCH 0x8fe3c0 _ZN18CSlowTowersAbilityC2EP13BattleSystemsP6CBloonjiNSt6__ndk16vectorIfNS4_9allocatorIfEEEENS5_IiNS6_IiEEEE
// MATCH 0x8fe950 _ZN18CSlowTowersAbilityD2Ev
// MATCH 0x8feaa8 _ZThn32_N18CSlowTowersAbilityD1Ev
// MATCH 0x8feab0 _ZN18CSlowTowersAbilityD0Ev
// MATCH 0x8fead4 _ZThn32_N18CSlowTowersAbilityD0Ev
// MATCH 0x8feafc _ZN18CSlowTowersAbility6UpdateERKf
// MATCH 0x8feb80 _ZN18CSlowTowersAbility11UpdateLevelEv
// MATCH 0x8fec74 _ZN18CSlowTowersAbility12UpdateSlowedERKf
// MATCH 0x8fedcc _ZN18CSlowTowersAbility5PulseEv
// MATCH 0x8fefac _ZN18CSlowTowersAbility10DrawTowersEv
// MATCH 0x8ff010 _ZN18CSlowTowersAbility4DrawEv
// MATCH 0x8ff024 _ZN18CSlowTowersAbility4SlowEP10CBaseTower
// MATCH 0x8ff244 _ZN18CSlowTowersAbility11HandleEventEP18CTowerRemovedEventRb
// MATCH 0x8ff30c _ZThn32_N18CSlowTowersAbility11HandleEventEP18CTowerRemovedEventRb
// MATCH 0x8ff3d4 _ZNSt6__ndk16vectorI13AffectedTowerNS_9allocatorIS1_EEE21__push_back_slow_pathIRKS1_EEvOT_
#include "bloon_ability.h"
#include "profile.h"
#include "weapon_task.h"
#include "tower_manager.h"

struct CShader;
CShader *LoadShader(const std::string &name, const std::string &vertex, const std::string &fragment);  // 0xc6da64
struct Shaders {
  void *unknown0[4];
  CShader *cutout;             // +0x20
};
extern Shaders shaders;        // 0x15f4350

static inline void Free(AffectedTower t) {
  t.tower->modifiers.Remove(1, t.modifier);
  t.effect->UseMatrixOf(0);
  delete t.effect;
}

const float kSlowTime = 6;
const float kPulseTime = 7;

// The higher the boss level, the weaker the slowdown: every level adds 0.01 to the factor.
CSlowTowersAbility::CSlowTowersAbility(BattleSystems *s, CBloon *b, unsigned t, int c, std::vector<float> v,
                                       std::vector<int> r)
    : CBloonAbility(s, b, t), health(b->health), levels(c), level(0), radii(r), scales(v), left(0) {
  CObserver<CTowerRemovedEvent>::Observe(s->events);
  maxHealth = BossHealth(systems->profile->bossRound.Get(), b->GetTypeFlag());
  level = levels - levels * (health / maxHealth);
  int round = systems->profile->bossRound.Get();
  for (size_t i = 0; i < scales.size(); ++i) scales[i] += round / 100.f;
  LoadShader("default_cutout", "", "");
  sprite.reset(new CCompoundSprite(
      CVec2(0, 0), s->textures->GetCompoundSprite("Assets/JSON/WeaponSprites/", "SupplyDropAbility.json", true), 0));
  sprite->visible = false;
  sprite->SetScale(CVec2(2, 2));
  sprite->SetShader(shaders.cutout);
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
  int now = levels - levels * (h / maxHealth);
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
  TowerModifier m;
  m.fireDelay = StatChange(scales.at(level), 0);
  m.cooldown = StatChange(scales.at(level), 0);
  AffectedTower t;
  t.tower = tower;
  t.modifier = tower->modifiers.Add(m, 1);
  t.left = kSlowTime;
  t.effect = new CCompoundSprite(
      CVec2(0, 0), systems->textures->GetCompoundSprite("Assets/JSON/BloonAbilitySprites/", "slow_fx.json", true), 0);
  t.effect->timeline->Loop(false);
  t.effect->MoveTo(tower->GetPosition());
  slowed.push_back(t);
}

void CSlowTowersAbility::HandleEvent(CTowerRemovedEvent *event, bool &stop) {
  for (std::vector<AffectedTower>::iterator i = slowed.begin(); i != slowed.end(); ++i)
    if (i->tower == event->tower) {
      CCompoundSprite *effect = i->effect;
      event->tower->modifiers.Remove(1, i->modifier);
      effect->UseMatrixOf(0);
      delete effect;
      slowed.erase(i);
      break;
    }
}
