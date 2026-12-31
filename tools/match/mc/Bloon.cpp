// Bloon queries. The class name is in the binary, method names are ours.
// MATCH 0x779c60 _ZNK6CBloon11GetTypeFlagEv
// MATCH 0x779c6c _ZNK6CBloon6GetRBEEv
// MATCH 0x779c90 _ZNK6CBloon8GetSpeedEv
// MATCH 0x77ab10 _ZNK6CBloon8WasHitByERK10Projectile
// MATCH 0x77ab94 _ZNK6CBloon13HasReachedEndEv
// MATCH 0x779654 _ZN6CBloonC2EP18SCompoundSpriteDef5CVec2
// MATCH 0x77982c _ZN6CBloonD2Ev
// MATCH 0x779c3c _ZN6CBloonD0Ev
// MATCH 0x779944 _ZN6CBloon8PopLayerEb
// NEAR  0x779d08 _ZN6CBloon11ApplyStatusEP13CStatusEffectRKb
// MATCH 0x779ef8 _ZN6CBloon12RemoveStatusEj
// MATCH 0x77a060 _ZN6CBloon4DrawEv
// NEAR  0x77a148 _ZN6CBloon6UpdateERKf
// NEAR  0x77a3e8 _ZN6CBloon13MoveAlongPathEff
// MATCH 0x77a624 _ZNK6CBloon8IsHiddenEv
// MATCH 0x77a648 _ZNK6CBloon13IsUnderBridgeEv
// MATCH 0x77a66c _ZN6CBloon7SetCashERK14TowerModifiers
// NEAR  0x77a6d0 _ZN6CBloon10TakeDamageEfjb
// MATCH 0x77ab54 _ZNK6CBloon8WasHitByEj
// MATCH 0x77abc0 _ZN6CBloon13SetPropertiesEj
// MATCH 0x69ab94 _ZNSt6__ndk16__treeINS_12__value_typeIiP15CCompoundSpriteEENS_19__map_value_compareIiS4_NS_4lessIiEELb1EEENS_9allocatorIS4_EEE7destroyEPNS_11__tree_nodeIS4_PvEE
// MATCH 0x69abe0 _ZNSt6__ndk16__treeINS_12__value_typeIifEENS_19__map_value_compareIiS2_NS_4lessIiEELb1EEENS_9allocatorIS2_EEE7destroyEPNS_11__tree_nodeIS2_PvEE
// MATCH 0x77aec4 _ZNSt6__ndk16__treeINS_12__value_typeIjP13CStatusEffectEENS_19__map_value_compareIjS4_NS_4lessIjEELb1EEENS_9allocatorIS4_EEE7destroyEPNS_11__tree_nodeIS4_PvEE
// MATCH 0x77af10 _ZN18CBloonDamagedEventD0Ev
#include "bloon.h"
#include "status_effect.h"

const unsigned kMOAB = 0x1000;

struct Projectile {
  bool HasHit(const CBloon &bloon) const;  // 0xa3dcf8
  char pad0[0x1b0];
  unsigned id;                 // +0x1b0
};

unsigned CBloon::GetTypeFlag() const { return def->type; }

int CBloon::GetRBE() const { return def->rbe; }

float CBloon::GetSpeed() const {
  const CGameRules &rules = *systems->rules;
  float speed = def->speed * (def->speedScale + rules.RoundSpeedBonus(systems->rounds->round.Get()));
  speed *= rules.GetSpeedMultiplier();
  if (GetTypeFlag() >= kMOAB) speed *= rules.moabSpeed;
  return speed;
}

bool CBloon::WasHitBy(const Projectile &p) const {
  for (unsigned i = 0; i < hitBy.used.a; ++i)
    if (hitBy.ids[i] == p.id) return true;
  return p.HasHit(*this);
}

bool CBloon::HasReachedEnd() const { return distance >= path->Length(); }

static int bloonCount;  // 0x15a19a0

CBloon::CBloon(SCompoundSpriteDef *d, CVec2 at)
    : CCompoundSprite(at, d, 0), def(0), regrowType(0), statusFlags(0),
      statusImmunity(0), damageImmunity(0), abilities(0), layer(1), properties(0),
      offTrack(false), flag297(false), popped(false), givesCash(true), flag29a(true), health(1),
      damageTaken(1), age(0), boss(false), cash(1), cashWithBonus(1), lastDamageTypes(0), path(0), distance(0),
      pathFlags(0), systems(0) {
  id = ++bloonCount;
}

CBloon::~CBloon() {
  systems->abilities->RemoveForBloon(this);
  PopLayer(false);
}

// Takes a layer off the effects and removes them, all or only those that are used up.
void CBloon::PopLayer(bool onlyUsedUp) {
  std::vector<unsigned> remove;
  for (std::map<unsigned, CStatusEffect *>::iterator i = statuses.begin(); i != statuses.end(); ++i) {
    if (i->second->layers != -1) --i->second->layersLeft;
    if ((i->second->layers != -1 && i->second->layersLeft == 0) || !onlyUsedUp) remove.push_back(i->first);
  }
  for (std::vector<unsigned>::iterator f = remove.begin(); f != remove.end(); ++f) {
    std::map<unsigned, CStatusEffect *>::iterator i = statuses.find(*f);
    if (i != statuses.end()) {
      i->second->OnRemove();
      if (i->second) {
        delete i->second;
        i->second = 0;
      }
      statuses.erase(i);
    }
    statusFlags &= ~*f;
  }
}

// A bloon has an effect once. A second one of the same kind is dropped, whatever its duration.
void CBloon::ApplyStatus(CStatusEffect *effect, const bool &force) {
  if (!effect) return;
  if (statuses.find(effect->GetFlag()) == statuses.end()) {
    unsigned flag = effect->GetFlag();
    if (force || !(statusImmunity & flag)) {
      statuses[effect->GetFlag()] = effect;
      effect->bloon = this;
      effect->OnApply();
      statusFlags |= effect->GetFlag();
      return;
    }
  }
  delete effect;
}

void CBloon::RemoveStatus(unsigned flags) {
  for (std::map<unsigned, CStatusEffect *>::iterator i = statuses.begin(); i != statuses.end();) {
    if (i->second->GetFlag() & flags) {
      i->second->OnRemove();
      statusFlags &= ~i->second->GetFlag();
      if (i->second) {
        delete i->second;
        i->second = 0;
      }
      statuses.erase(i++);
    } else {
      ++i;
    }
  }
}

void CBloon::Draw() {
  for (std::map<unsigned, CStatusEffect *>::iterator i = statuses.begin(); i != statuses.end(); ++i)
    if (i->second->unknown30 == 1) i->second->Draw();
  CCompoundSprite::Draw(1);
  for (std::map<unsigned, CStatusEffect *>::iterator i = statuses.begin(); i != statuses.end(); ++i)
    if (i->second->unknown30 == 0) i->second->Draw();
}

// Effects act in the order of their flags. The speed goes through all of them; one that ends in
// this update still changes it.
void CBloon::Update(const float &dt) {
  CCompoundSprite::Update(dt);
  if (boss && (def->type == 0x80000 || def->type == 0x20000 || def->type == 0x10000) && scale.x != 0.9f)
    SetScale(0.9f, 0.9f);
  if (state.frozen) return;
  bool stopped = flag297;
  age += dt;
  float speed = GetSpeed();
  for (std::map<unsigned, CStatusEffect *>::iterator i = statuses.begin(); i != statuses.end();) {
    CStatusEffect *e = i->second;
    e->Update(dt);
    speed = e->ModifySpeed(speed);
    if (e->expired) {
      i->second->OnRemove();
      if (i->second) {
        delete i->second;
        i->second = 0;
      }
      statusFlags &= ~i->first;
      statuses.erase(i++);
    } else {
      if (e->stopsBloon) stopped = true;
      ++i;
    }
  }
  if (!stopped && !offTrack) MoveAlongPath(dt, speed);
}

// From about round 103 on bloons get faster: speed x (round - 85) / 115 x 6.6, at least x 1.
void CBloon::MoveAlongPath(float dt, float speed) {
  if (!path) return;
  float round = systems->rounds->round.Get();
  float late = Max(1.0f, (round - 85) / 115 * 6.6f);
  distance = Max(0.0f, distance + late * speed * dt);
  bool wasOutside = false;
  if (!(position.flags & 0x400)) wasOutside = !(position.flags & 0x200) || !(position.kind & 8);
  position = path->GetPosition(distance, position);
  distance = position.distance;
  pathFlags = position.flags;
  bool shown = true;
  if ((position.flags & 0xe00) == 0x400 && def->hidesInTunnels) {
    shown = false;
    layer = position.kind;
    if (!wasOutside && position.flags & 0x200) {
      layer = 8;
      position.kind |= 8;
    }
  }
  visible = shown;
  MoveTo(position.position.x, position.position.y);
  if (def->turns) {
    SetAngle(boss ? ToDegrees(position.step.Angle()) : ToDegrees(position.step.Angle()) + 90);
  }
}

bool CBloon::IsHidden() const { return def->type < kMOAB && pathFlags >> 10 & 1; }

bool CBloon::IsUnderBridge() const { return def->type < kMOAB && pathFlags >> 11 & 1; }

void CBloon::SetCash(const TowerModifiers &m) {
  const CGameRules &rules = *systems->rules;
  cashWithBonus = m.CashPerPop(cash) * rules.GetCashMultiplier();
}

template <class T> static typename std::map<int, T>::const_iterator Closest(const std::map<int, T> &m, float health) {
  typename std::map<int, T>::const_iterator best = m.begin();
  for (typename std::map<int, T>::const_iterator i = m.begin(); i != m.end(); ++i) {
    int over = (int)health - i->first;
    if (over >= 0 && over < (int)health - best->first) best = i;
  }
  return best;
}

void PlaySound(int id);  // 0x768c0c

void CBloon::TakeDamage(float damage, unsigned types, bool force) {
  float d = damageTaken * damage;
  if (damageImmunity & types && !force) {
    if (boss) systems->events->Send(new CBloonDamagedEvent(this, false, damage));
    return;
  }
  lastDamageTypes = types;
  health -= d;
  if (health <= 0) popped = true;
  if (boss) {
    bool unshielded = true;
    if (def->type == 0x80000) {
      std::vector<BloonAbility *> shields = systems->abilities->Get(8);
      if (shields.size() > 0 && shields[0])
        unshielded = !(shields[0]->ShieldLeft() > 0);
    }
    systems->events->Send(new CBloonDamagedEvent(this, unshielded, damage));
  }
  if (!def->healthTimes.empty()) {
    float time = Closest(def->healthTimes, health)->second + properties * def->healthTimes.size() * 0.05f;
    SetTime(time);
    if (d > 0 && def->type == 0x800) PlaySound(3);
  } else if (!def->damageSprites.empty()) {
    CCompoundSprite *s = Closest(def->damageSprites, health)->second;
    if (s->CCompoundSprite::def != CCompoundSprite::def) {
      SetSprite(s->CCompoundSprite::def, false, true);
      topLeft = s->GetTopLeft();
      bottomRight = s->GetBottomRight();
      timeline->SetTime(0.001f, false);
      timeline->Loop(false);
      for (std::vector<CSprite *>::iterator i = parts.begin(); i != parts.end(); ++i) {
        if ((*i)->kind == 2 && static_cast<CCompoundSprite *>(*i)->timeline) {
          static_cast<CCompoundSprite *>(*i)->timeline->SetTime(0.001f, false);
          static_cast<CCompoundSprite *>(*i)->timeline->Loop(false);
        }
      }
    }
    if (def->type >= kMOAB) PlaySound(5);
  }
}

bool CBloon::WasHitBy(unsigned id) const {
  for (unsigned i = 0; i < hitBy.used.a; ++i)
    if (hitBy.ids[i] == id) return true;
  return false;
}

void CBloon::SetProperties(unsigned p) {
  properties = p;
  if (!def->damageSprites.empty()) return;
  float time = 0;
  if (!def->healthTimes.empty()) time = Closest(def->healthTimes, health)->second;
  size_t n = def->healthTimes.size();
  if (n == 0) n = 1;
  SetTime(time + properties * n * 0.05f);
}
