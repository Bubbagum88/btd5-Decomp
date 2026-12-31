// A weapon of a tower: when it fires, its ammunition, its bank.
// MATCH 0x8e8ed8 _ZN7CWeaponC2EP13BattleSystems
// MATCH 0x8e9494 _ZN7CWeaponD2Ev
// MATCH 0x8e9824 _ZN7CWeaponD0Ev
// MATCH 0x8e9898 _ZN7CWeapon11HandleEventEP18CRoundStartedEventRb
// MATCH 0x8e9964 _ZNK7CWeapon11GetMostAmmoEv
// MATCH 0x8e99c0 _ZN7CWeapon13ResetCooldownEv
// MATCH 0x8e9a10 _ZN7CWeapon11HandleEventEP16CRoundEndedEventRb
// MATCH 0x8e9cd0 _ZN7CWeapon11HandleEventEP18CTowerSpawnedEventRb
// MATCH 0x8e9dc4 _ZNK7CWeapon6IsHeldEv
// MATCH 0x8e9ddc _ZN7CWeapon8SetTowerEP10CBaseTowerb
// MATCH 0x8e9edc _ZN7CWeapon8AnnounceEv
// MATCH 0x8e9f58 _ZN7CWeapon11AimAtTargetEv
// MATCH 0x8ea040 _ZN7CWeapon6UpdateERKf
// MATCH 0x8ea354 _ZN7CWeapon11StartReloadEv
// MATCH 0x8ea444 _ZN7CWeapon12UpdateSpriteERKf
// MATCH 0x8ea51c _ZN7CWeapon7CanFireEP6CBloon
// MATCH 0x8ea754 _ZN7CWeapon10PlaySpriteEv
// MATCH 0x8ea7f4 _ZNK7CWeapon11GetCooldownEv
// MATCH 0x8ea880 _ZN7CWeapon4DrawEv
// MATCH 0x8eabc8 _ZN7CWeapon7AddTaskEP11CWeaponTask
// MATCH 0x8eac1c _ZN7CWeapon8GetTasksEiRNSt6__ndk16vectorIP11CWeaponTaskNS0_9allocatorIS3_EEEE
// MATCH 0x8eaca4 _ZN7CWeapon10RemoveTaskEP11CWeaponTask
// MATCH 0x8eacf8 _ZN7CWeapon13EnableSubtaskEj
// MATCH 0x8ead38 _ZN7CWeapon14DisableSubtaskEj
// NEAR  0x8ead78 _ZNK7CWeapon9GetMuzzleEv
// MATCH 0x8eae34 _ZN7CWeapon11AddModifierEiRK13TowerModifier
// NEAR  0x8eae8c _ZN7CWeapon4FireEv
// MATCH 0x8eb4c4 _ZN7CWeapon9AddToBankEi
// MATCH 0x8eb6bc _ZN7CWeapon7PayBankEv
// MATCH 0x8eb818 _ZN7CWeapon9SetSpriteEP15CCompoundSprite
// MATCH 0x8eb99c _ZNK7CWeapon5CloneEv
// MATCH 0x8e7b98 _ZNSt6__ndk16__treeINS_12__value_typeIj13TowerModifierEENS_19__map_value_compareIjS3_NS_4lessIjEELb1EEENS_9allocatorIS3_EEE14__assign_multiINS_21__tree_const_iteratorIS3_PNS_11__tree_nodeIS3_PvEElEEEEvT_SI_
// MATCH 0x8e7e84 _ZNSt6__ndk16__treeINS_12__value_typeIj13TowerModifierEENS_19__map_value_compareIjS3_NS_4lessIjEELb1EEENS_9allocatorIS3_EEE7destroyEPNS_11__tree_nodeIS3_PvEE
// MATCH 0x8e7ed8 _ZNSt6__ndk16__treeINS_12__value_typeIj13TowerModifierEENS_19__map_value_compareIjS3_NS_4lessIjEELb1EEENS_9allocatorIS3_EEE16__construct_nodeIJRKNS_4pairIKjS2_EEEEENS_10unique_ptrINS_11__tree_nodeIS3_PvEENS_22__tree_node_destructorINS8_ISK_EEEEEEDpOT_
// MATCH 0x8ec150 _ZNSt6__ndk16__treeINS_12__value_typeIj13TowerModifierEENS_19__map_value_compareIjS3_NS_4lessIjEELb1EEENS_9allocatorIS3_EEE25__emplace_unique_key_argsIjJRKNS_21piecewise_construct_tENS_5tupleIJOjEEENSF_IJEEEEEENS_4pairINS_15__tree_iteratorIS3_PNS_11__tree_nodeIS3_PvEElEEbEERKT_DpOT0_
// MATCH 0x8e9814 _ZThn16_N7CWeaponD1Ev
// MATCH 0x8e981c _ZThn32_N7CWeaponD1Ev
// MATCH 0x8e9848 _ZThn16_N7CWeaponD0Ev
// MATCH 0x8e9870 _ZThn32_N7CWeaponD0Ev
// MATCH 0x8e9cc8 _ZThn16_N7CWeapon11HandleEventEP16CRoundEndedEventRb
// MATCH 0x8e9dbc _ZThn32_N7CWeapon11HandleEventEP18CTowerSpawnedEventRb
#include "weapon_task.h"
#include "game_rules.h"
#include "math_helper.h"
#include <algorithm>

class CRoundStartedEvent : public IEvent {};

CWeapon::CWeapon(BattleSystems *s)
    : systems(s), automatic(false), tower(0), slot(0), state(kReady), activeTime(0), mostTasks(-1), target(0),
      direction(0, -1), halfArc(0), hasTarget(false),
      alongTower(false), turnsSprite(true), needsTarget(true), manual(false), runsBetweenRounds(false),
      announced(false), reloadsEachRound(false), mostAmmo(-1), ammo(0), sprite(0), animatesParts(false),
      playing(false), keepsFrame(false), drawnEmpty(true), animatesManual(false), animatesTower(true),
      muzzleAngle(0), aimsItself(false), firesInRounds(false), mostShots(0), shotsOut(0), firesByRounds(false),
      roundsBetween(0), roundsWaited(0), bankSize(0), interest(0), tiers(0), startsCooling(false),
      fireDelay(0), cooldown(0), goesWhenEmpty(false), canTargetHidden(false), showsRange(true), sharesRanges(false),
      heldModes(0), isBaseWeapon(false), left(), def(0) {}

CWeapon::~CWeapon() {
  for (std::list<CWeaponTask *>::iterator i = tasks.begin(); i != tasks.end(); ++i) (*i)->SetWeapon(0);
  if (sprite) {
    delete sprite;
    sprite = 0;
  }
}

void CWeapon::HandleEvent(CRoundStartedEvent *event, bool &stop) {
  if (reloadsEachRound) {
    ammo = GetMostAmmo();
    cooldown = CooldownForRound();
    ResetCooldown();
  }
}

int CWeapon::GetMostAmmo() const {
  if (mostAmmo.Get() < 0) return mostAmmo.Get();
  return tower->modifiers.TotalAmmo(mostAmmo.Get());
}

void CWeapon::ResetCooldown() {
  state = kCooling;
  activeTime = 0;
  if (tower) tower->WeaponCools(tower->GetSlot(this));
}

void CWeapon::HandleEvent(CRoundEndedEvent *event, bool &stop) {
  target = 0;
  unsigned money = bank.Get();
  if (interest > 0) bank = unsigned(money * tower->modifiers.InterestMultiplier(interest));
  if (bank.Get() > bankSize) bank.Set(bankSize);
  if (firesByRounds && automatic && state == kReady && ++roundsWaited >= roundsBetween) {
    CanFire(0);
    if (state == kFiring) {
      Fire();
      ResetCooldown();
    }
    roundsWaited = 0;
  }
}

void CWeapon::HandleEvent(CTowerSpawnedEvent *event, bool &stop) {
  if (reloadsEachRound && systems->rounds->playing && tower == event->tower) {
    ammo = GetMostAmmo();
    cooldown = CooldownForRound();
    ResetCooldown();
  }
}

bool CWeapon::IsHeld() const { return (heldModes & tower->targetMode) != 0; }

void CWeapon::SetTower(CBaseTower *t, bool observe) {
  if (observe) {
    CObserver<CRoundStartedEvent>::Observe(systems->events);
    CObserver<CRoundEndedEvent>::Observe(systems->events);
    if (reloadsEachRound) CObserver<CTowerSpawnedEvent>::Observe(systems->events);
  }
  tower = t;
  announced = false;
}

void CWeapon::Announce() {
  if (!tower->isPreview && manual && !announced) {
    systems->events->Send(new CTowerAddedManualWeaponEvent(tower, this));
    announced = true;
  }
}

static inline float Degrees(const CVec2 &v) { return v.Angle() * 180.0f / 3.1415927f + 90.0f; }

void CWeapon::AimAtTarget() {
  if (target) {
    direction = target->GetPosition() - tower->GetPosition();
    if (tower->turns && !aimsItself && tower->targetMode != 0x40) tower->SetAngle(Degrees(direction));
  }
}

bool CWeapon::Update(const float &dt) {
  if (manual && !systems->rounds->playing && !runsBetweenRounds) return false;
  if (startsCooling && !systems->rounds->playing) return false;
  bool fired = false;
  switch (state) {
  case kReady:
    if (automatic && !IsHeld() && !manual && !firesByRounds) CanFire(target);
    break;
  case kFiring:
    activeTime += dt;
    AimAtTarget();
    if (activeTime >= tower->modifiers.FireDelay(fireDelay)) {
      Fire();
      ResetCooldown();
      fired = true;
    }
    break;
  case kCooling:
    activeTime += dt;
    if (GetCooldown() - activeTime <= 0) {
      if (manual || !automatic || IsHeld() || !CanFire(target) || firesByRounds) StartReload();
    }
    break;
  }
  if (sprite) UpdateSprite(dt);
  return fired;
}

void CWeapon::StartReload() {
  state = kReady;
  activeTime = 0;
  if (tower) tower->WeaponReady(tower->GetSlot(this));
  if (sprite && sprite->timeline) {
    CSpriteTimeline *t = sprite->timeline;
    t->SetTime(0.0001f, false);
    t->state = 0;
    if (animatesParts) {
      std::vector<CSprite *> &parts = sprite->parts;
      for (std::vector<CSprite *>::iterator i = parts.begin(), end = parts.end(); i != end; ++i) {
        if ((*i)->kind == 2) {
          CSpriteTimeline *t = static_cast<CCompoundSprite *>(*i)->timeline;
          if (t) {
            t->SetTime(0.0001f, false);
            t->state = 0;
          }
        }
      }
    }
    playing = false;
  }
}

void CWeapon::UpdateSprite(const float &dt) {
  if (sprite) {
    sprite->Update(dt);
    CSpriteTimeline *t = sprite->timeline;
    if (t && t->state == 0 && playing) {
      if (sprite && !keepsFrame) {
        t->SetTime(0.0001f, false);
        if (animatesParts) {
          std::vector<CSprite *> &parts = sprite->parts;
          for (std::vector<CSprite *>::iterator i = parts.begin(), end = parts.end(); i != end; ++i) {
            if ((*i)->kind == 2) {
              CSpriteTimeline *t = static_cast<CCompoundSprite *>(*i)->timeline;
              if (t) t->SetTime(0.0001f, false);
            }
          }
        }
      }
      playing = false;
    }
  }
}

bool CWeapon::CanFire(CBloon *b) {
  if (((target && !target->popped) || !needsTarget || (firesInRounds && systems->rounds->playing)) &&
      (mostAmmo.Get() < 0 || ammo != 0)) {
  if (tower) tower->WeaponFires(tower->GetSlot(this));
  PlaySprite();
  state = kFiring;
  activeTime = 0;
  AimAtTarget();
  return true;
  }
  if (ammo == 0 && goesWhenEmpty) tower->GetSlot(this)->SetEnabled(false);
  return false;
}

void CWeapon::PlaySprite() {
  if (sprite && sprite->timeline) {
    sprite->timeline->GoTo(sprite->timeline->length - 0.0001f);
    if (animatesParts) {
      std::vector<CSprite *> &parts = sprite->parts;
      for (std::vector<CSprite *>::iterator i = parts.begin(), end = parts.end(); i != end; ++i) {
        if ((*i)->kind == 2) {
          CSpriteTimeline *t = static_cast<CCompoundSprite *>(*i)->timeline;
          if (t) t->GoTo(t->length - 0.0001f);
        }
      }
    }
    playing = true;
  }
}

float CWeapon::GetCooldown() const {
  if (manual) return tower->modifiers.AbilityCooldown(cooldown);
  float t = tower->modifiers.Cooldown(cooldown, slot);
  if (isBaseWeapon) t = tower->modifiers.BaseWeaponCooldown(t);
  return systems->rules->cooldownScale * t;
}

void CWeapon::Draw() {
  if (sprite) {
    sprite->MoveTo(tower->GetPosition() + spriteOffset);
    if (turnsSprite) {
      if (aimsItself && target && showsRange) sprite->SetAngle(direction.Angle() * 180.0f / 3.1415927f + 90.0f);
      else sprite->SetAngle(tower->angle);
    }
    if (drawnEmpty || sprite->timeline->state || mostAmmo.Get() < 1 || ammo) sprite->Draw(1);
  }
}

void CWeapon::AddTask(CWeaponTask *task) { tasks.push_back(task); }

void CWeapon::GetTasks(int kind, std::vector<CWeaponTask *> &out) {
  for (std::list<CWeaponTask *>::iterator i = tasks.begin(); i != tasks.end(); ++i) {
    if (*i && (*i)->kind == kind) out.push_back(*i);
  }
}

void CWeapon::RemoveTask(CWeaponTask *task) {
  std::list<CWeaponTask *>::iterator i = std::find(tasks.begin(), tasks.end(), task);
  if (i != tasks.end()) tasks.erase(i);
}

void CWeapon::EnableSubtask(unsigned id) { enabled.Remove(1, FilterRule(1, 1UL << id, 1)); }

void CWeapon::DisableSubtask(unsigned id) { enabled.Add(1, FilterRule(1, 1UL << id, 1)); }

CVec2 CWeapon::GetMuzzle() const {
  float a = muzzleAngle;
  CVec2 v = muzzle;
  if (sprite) a += sprite->angle * 3.1415927f / 180.0f;
  v.SetAngle(a);
  return v + tower->GetPosition();
}

void CWeapon::AddModifier(int every, const TowerModifier &m) { everyNth[every] = m; }

void CWeapon::Fire() {
  if ((mostTasks < 0 || int(tasks.size()) < mostTasks) && mostShots - 1 >= shotsOut) {
    ++shotsOut;
    TowerModifiers modifiers = tower->modifiers;
    for (std::map<unsigned, TowerModifier>::iterator i = everyNth.begin(); i != everyNth.end(); ++i)
      if (shotsOut % i->first == 0) modifiers.Add(i->second, 0);
    if (ammo > 0) --ammo;
    CWeaponTaskManager *manager = systems->tasks;
    std::vector<CWeaponTask *> children;
    systems->weapons->GetTasks(this, children);
    for (std::vector<CWeaponTask *>::iterator i = children.begin(), end = children.end(); i != end; ++i) {
      CWeaponTask *t = *i;
      t->SetWeapon(this);
      t->SetTower(tower);
      if (camo.set) t->canTargetCamo = camo.value;
      else t->canTargetCamo = tower->CanTargetCamo();
      t->modifiers = modifiers;
      t->modifiers.Prepare();
      t->canTargetCamo = t->modifiers.CanTargetCamo(t->canTargetCamo);
      manager->Add(t);
      CVec2 at = tower->GetMuzzle();
      CVec2 d;
      if (alongTower) {
        d = CVec2(1, 0);
        d.SetAngle(ToRadians(tower->angle - 90));
      } else if (tower->targetMode & 0xc0) {
        if (tower->firesFromTarget || hasTarget) at = tower->GetAim();
        d = tower->GetAim() - tower->GetPosition();
      } else if (target) {
        if (tower->firesFromTarget || hasTarget) at = target->GetPosition();
        d = target->GetPosition() - tower->GetMuzzle();
        if (tower->type == 0x8000) {
          switch (tower->targetMode) {
            case 1: case 2: case 4: case 8:
              tower->SetTrackPlace(target->GetPosition());
          }
        }
      } else {
        d = direction;
        if (tower->type == 0x8000) {
          switch (tower->targetMode) {
            case 1: case 2: case 4: case 8:
              at = tower->GetTrackPlace();
              d = tower->GetTrackPlace() - tower->GetPosition();
          }
        }
      }
      if (muzzle.x != 0 || muzzle.y != 0) {
        at = GetMuzzle();
        if (target) {
          d = target->GetPosition() - at;
          if (aimsItself) direction = d;
        }
      }
      t->Fire(target, at, d);
    }
  }
}

void CWeapon::AddToBank(int money) {
  bank += money;
  if (bank.Get() > bankSize) bank.Set(bankSize);
}

void CWeapon::PayBank() {
  if (bank.Get()) {
    systems->events->Send(new CGiveMoneyEvent(bank.Get()));
    bank = 0;
  }
}

void CWeapon::SetSprite(CCompoundSprite *s) {
  sprite = s;
  CSpriteTimeline *t = s->timeline;
  if (t) {
    t->SetTime(0.0001f, false);
    CSpriteTrack *track = t->Find("FirePosition");
    if (track) {
      CVec2 at = track->points->at;
      muzzle = at;
      muzzleAngle = at.Angle();
    } else {
      muzzle = CVec2();
      muzzleAngle = 0;
    }
    if (!animatesParts) {
      std::vector<CSprite *> &parts = sprite->parts;
      for (std::vector<CSprite *>::iterator i = parts.begin(), end = parts.end(); i != end; ++i) {
        if ((*i)->kind == 2) {
          CSpriteTimeline *t = static_cast<CCompoundSprite *>(*i)->timeline;
          if (t) {
            t->SetTime(0.0001f, false);
            t->Loop(false);
          }
        }
      }
    }
  }
}

// Not copied: `automatic`, the slot and the tiers of a sacrifice.
CWeapon *CWeapon::Clone() const {
  CWeapon *w = new CWeapon(systems);
  if (sprite) {
    SCompoundSpriteDef *def = sprite->def;
    CCompoundSprite *s = new CCompoundSprite(CVec2(), 0, 0);
    s->SetSprite(def, false, true);
    s->SetTopLeft(sprite->GetTopLeft());
    s->SetBottomRight(sprite->GetBottomRight());
    w->SetSprite(s);
  }
  w->spriteOffset = spriteOffset;
  w->target = target;
  w->tower = tower;
  w->state = state;
  w->type = type;
  w->activeTime = activeTime;
  w->direction = direction;
  w->halfArc = halfArc;
  w->upgrades = upgrades;
  w->camo = camo;
  w->targetMode = targetMode;
  w->needsTarget = needsTarget;
  w->manual = manual;
  w->runsBetweenRounds = runsBetweenRounds;
  w->announced = announced;
  w->reloadsEachRound = reloadsEachRound;
  w->mostAmmo = mostAmmo;
  w->ammo = ammo;
  w->hasTarget = hasTarget;
  w->mostTasks = mostTasks;
  w->animatesParts = animatesParts;
  w->playing = playing;
  w->keepsFrame = keepsFrame;
  w->drawnEmpty = drawnEmpty;
  w->animatesManual = animatesManual;
  w->animatesTower = animatesTower;
  w->muzzle = muzzle;
  w->muzzleAngle = muzzleAngle;
  w->aimsItself = aimsItself;
  w->mostShots = mostShots;
  w->shotsOut = shotsOut;
  w->everyNth = everyNth;
  w->turnsSprite = turnsSprite;
  w->firesInRounds = firesInRounds;
  w->firesByRounds = firesByRounds;
  w->roundsBetween = roundsBetween;
  w->roundsWaited = roundsWaited;
  w->bankSize = bankSize;
  w->bank = bank;
  w->interest = interest;
  w->targetRange = targetRange;
  w->fireDelay = fireDelay;
  w->cooldown = cooldown;
  w->enabled = enabled;
  w->goesWhenEmpty = goesWhenEmpty;
  w->def = def;
  w->canTargetHidden = canTargetHidden;
  w->alongTower = alongTower;
  w->startsCooling = startsCooling;
  w->showsRange = showsRange;
  w->sharesRanges = sharesRanges;
  w->heldModes = heldModes;
  w->cost = cost;
  w->isBaseWeapon = isBaseWeapon;
  w->left = left;
  if (startsCooling) w->ResetCooldown();
  return w;
}
