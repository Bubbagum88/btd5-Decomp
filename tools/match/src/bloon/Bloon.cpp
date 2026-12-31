// CBloon, a bloon in play. The class name is in the binary, method names are ours.
// MATCH 0x447a30 _GLOBAL__sub_I_Bloon.cpp
// MATCH 0x4485b8 _ZN6CBloonC2EP18SCompoundSpriteDef4Vec2
// MATCH 0x4487b8 _ZNSt6__ndk13mapIjP13CStatusEffectNS_4lessIjEENS_9allocatorINS_4pairIKjS2_EEEEED2Ev
// MATCH 0x4487c0 _ZNSt6__ndk13mapIiP15CCompoundSpriteNS_4lessIiEENS_9allocatorINS_4pairIKiS2_EEEEED2Ev
// MATCH 0x4487c8 _ZNSt6__ndk13mapIifNS_4lessIiEENS_9allocatorINS_4pairIKifEEEEED2Ev
// MATCH 0x4487d0 _ZN5boost9intrusive12generic_hookILNS0_10algo_typesE0ENS0_16list_node_traitsIPvEE18SByStrengthListTagLNS0_14link_mode_typeE2ELNS0_14base_hook_typeE1EED2Ev
// MATCH 0x4487ec _ZN5boost9intrusive12generic_hookILNS0_10algo_typesE0ENS0_16list_node_traitsIPvEE18SByDistanceListTagLNS0_14link_mode_typeE2ELNS0_14base_hook_typeE1EED2Ev
// MATCH 0x448808 _ZN6CBloonD2Ev
// MATCH 0x4488fc _ZN6CBloon8PopLayerEb
// MATCH 0x448c1c _ZN6CBloonD0Ev
// MATCH 0x448c34 _ZNK6CBloon11GetTypeFlagEv
// MATCH 0x448c40 _ZNK6CBloon6GetRBEEv
// MATCH 0x448c4c _ZNK6CBloon9GetRadiusEv
// MATCH 0x448c58 _ZNK6CBloon15GetTargetRadiusEv
// MATCH 0x448c64 _ZNK6CBloon8GetSpeedEv
// MATCH 0x448c9c _ZN6CBloon11ApplyStatusEP13CStatusEffectRKb
// MATCH 0x448e6c _ZN6CBloon12RemoveStatusEj
// MATCH 0x449010 _ZN6CBloon4DrawEv
// MATCH 0x449144 _ZN6CBloon6UpdateERKf
// MATCH 0x449408 _ZN6CBloon13MoveAlongPathEff
// MATCH 0x4496c8 _ZNK6CBloon20IsUndergroundNonMOABEv
// MATCH 0x4496e8 _ZNK6CBloon8IsHiddenEv
// MATCH 0x449718 _ZN6CBloon7SetCashERK11CTowerStats
// MATCH 0x449af4 _ZNK6CBloon8WasHitByERK10Projectile
// MATCH 0x449b34 _ZNK6CBloon8WasHitByEj
// MATCH 0x449b90 _ZNK6CBloon13HasReachedEndEv
// MATCH 0x449bb8 _ZN6CBloon13SetPropertiesEj
// MATCH 0x449ca8 _ZN6CBloon11AddFollowerEP23CBasePositionableObject
// MATCH 0x449cb0 _ZN15CCompoundSprite9SetAnchorEi
// MATCH 0x449cc0 _ZN15CCompoundSprite4vf30Ei
// MATCH 0x449cd0 _ZN15CCompoundSprite4vf31Eii
// MATCH 0x449ce0 _ZN15CCompoundSprite7GetLeftEv
// MATCH 0x449d20 _ZN15CCompoundSprite6GetTopEv
// MATCH 0x449d60 _ZN15CCompoundSprite8GetRightEv
// MATCH 0x449da0 _ZN15CCompoundSprite9GetBottomEv
// MATCH 0x449de0 _ZN15CCompoundSprite10GetTopLeftEv
// MATCH 0x449e28 _ZN15CCompoundSprite14GetBottomRightEv
// MATCH 0x449e70 _ZN18CBloonDamagedEventD0Ev
// MATCH 0x449e74 _ZNSt6__ndk16__treeINS_12__value_typeIjP13CStatusEffectEENS_19__map_value_compareIjS4_NS_4lessIjEELb1EEENS_9allocatorIS4_EEE7destroyEPNS_11__tree_nodeIS4_PvEE
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../constants/sound_names.h"
#include "bloon.h"
#include "round_manager.h"
#include "status_effect.h"

const unsigned kGolden = 0x1000, kMOAB = 0x2000;

struct Projectile {
  bool HasHit(const CBloon &bloon) const;
  char pad0[0x1c0];
  unsigned id;                 // +0x1c0
};

unsigned CBloon::GetTypeFlag() const { return def->type; }

int CBloon::GetRBE() const { return def->rbe; }

float CBloon::GetRadius() const { return def->radius; }

float CBloon::GetTargetRadius() const { return def->targetRadius; }

float CBloon::GetSpeed() const {
  const CGameRules &rules = *systems->rules;
  return def->speed * (def->speedScale + rules.RoundSpeedBonus(systems->rounds->round));
}

bool CBloon::WasHitBy(const Projectile &p) const {
  for (unsigned i = 0; i < hitBy.used.a; ++i)
    if (hitBy.ids[i] == p.id) return true;
  return p.HasHit(*this);
}

bool CBloon::HasReachedEnd() const { return distance >= path->Length(); }

static int bloonCount;

CBloon::CBloon(SCompoundSpriteDef *d, Vec2 at)
    : CCompoundSprite(at, d, 0), def(0), regrowType(0), statusFlags(0),
      statusImmunity(0), damageImmunity(0), abilities(0), layer(1), properties(0),
      offTrack(false), flag297(false), popped(false), givesCash(true), flag29a(true), health(1),
      damageTaken(1), effectScale(1), age(0), boss(false), cash(1), cashWithBonus(1), unknown2e8(0), unknown2f0(0), lastDamageTypes(0), path(0), distance(0),
      pathFlags(0), follower(0), systems(0) {
  id = ++bloonCount;
  follower = new CBasePositionableObject;
}

CBloon::~CBloon() {
  if (follower) {
    delete follower;
    follower = 0;
  }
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
  if (statuses.find(effect->GetFlag()) != statuses.end()) {
    delete effect;
    return;
  }
  unsigned flag = effect->GetFlag();
  if (!(statusImmunity & flag) || force) {
    statuses[effect->GetFlag()] = effect;
    effect->bloon = this;
    effect->OnApply();
    statusFlags |= effect->GetFlag();
  } else {
    delete effect;
  }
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
  follower->Draw(1);
  CCompoundSprite::Draw(1);
  for (std::map<unsigned, CStatusEffect *>::iterator i = statuses.begin(); i != statuses.end(); ++i)
    if (i->second->unknown30 == 0) i->second->Draw();
}

// Effects act in the order of their flags. The speed goes through all of them; one that ends in
// this update still changes it.
void CBloon::Update(const float &dt) {
  CCompoundSprite::Update(dt);
  if (boss) {
    if (def->type == 0x80000 || def->type == 0x10000) {
      if (scale.x != 0.9) SetScale(0.9f, 0.9f);
    } else if (def->type == 0x20000) {
      if (scale.x != 0.9) SetScale(0.9f, 0.9f);
    }
  }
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
  float round = systems->rounds->round;
  float late = Max(1.0f, (round - 85) / 115 * 6.6f);
  float own = position.flags & 0x20 ? position.speed : 1.0f;
  distance = Max(0.0f, distance + late * speed * own * dt);
  bool wasOutside = false;
  if (!(position.flags & 8)) {
    if (position.flags & 4) wasOutside = !(position.kind & 8);
    else wasOutside = true;
  }
  position = path->GetPosition(distance, position);
  distance = position.distance;
  pathFlags = position.flags;
  bool shown = true;
  if (def->hidesInTunnels) {
    if (position.flags & 8) {
      shown = position.flags & 4;
      layer = position.kind;
      if (position.flags & 4) {
        layer = 8;
        position.kind |= 8;
      }
    } else {
      layer = position.kind;
      if (position.flags & 4 && !wasOutside) {
        layer = 8;
        position.kind |= 8;
      }
    }
  }
  visible = shown;
  MoveTo(position.position.x, position.position.y);
  if (def->turns) {
    if (boss) SetAngle(ToDegrees(position.step.Angle()));
    else SetAngle(ToDegrees(position.step.Angle()) + 90);
  } else {
    follower->MoveTo(position.position.x, position.position.y);
    follower->SetAngle(ToDegrees(position.step.Angle()));
  }
}

bool CBloon::IsUndergroundNonMOAB() const { return def->type < kMOAB && pathFlags & 8; }

bool CBloon::IsHidden() const {
  if (def->type < kGolden) {
    if (pathFlags & 0x10) return true;
    return pathFlags & 8;
  }
  return false;
}

void CBloon::SetCash(const CTowerStats &m) { cashWithBonus = m.CashPerPop(cash); }

template <class T> static typename std::map<int, T>::const_iterator Closest(const std::map<int, T> &m, float health) {
  typename std::map<int, T>::const_iterator best = m.begin();
  for (typename std::map<int, T>::const_iterator i = m.begin(); i != m.end(); ++i) {
    int over = (int)health - i->first;
    if (over >= 0 && over < (int)health - best->first) best = i;
  }
  return best;
}

void PlaySound(int id);

void CBloon::TakeDamage(float damage, unsigned types, bool force) {
  float d = damageTaken * damage;
  if (damageImmunity & types && !force) {
    if (boss) systems->events->Send(new CBloonDamagedEvent(this, false, damage));
    return;
  }
  lastDamageTypes = types;
  health -= d;
  if (health <= 0) popped = true;
  if (boss) systems->events->Send(new CBloonDamagedEvent(this, true, damage));
  else if (def->type == kGolden && !popped && d > 0) systems->events->Send(new CBloonDamagedEvent(this, true, d));
  if (!def->healthTimes.empty()) {
    float time = Closest(def->healthTimes, health)->second + properties * (unsigned)def->healthTimes.size() * 0.05f;
    SetTime(time);
    if (def->type == 0x800 && d > 0) PlaySound(3);
    return;
  }
  if (!def->damageSprites.empty()) {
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
    else if (def->type == kGolden && d > 0) PlaySound(3);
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
  SetTime(time + properties * (unsigned)n * 0.05f);
}

void CBloon::AddFollower(CBasePositionableObject *o) { follower->AddChild(o); }
