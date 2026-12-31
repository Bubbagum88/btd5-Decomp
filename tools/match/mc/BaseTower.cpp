// Towers. Class names and the JSON keys in the header are in the binary, the other names are ours.
// MATCH 0x878760 _ZN10CBaseTower7AddUserEv
// MATCH 0x878770 _ZN10CBaseTower10RemoveUserEv
// MATCH 0x878780 _ZN10CBaseTowerC1Ev
// NEAR  0x878c10 _ZN10CBaseTowerD1Ev
// MATCH 0x8792a0 _ZN10CBaseTower6FinishEv
// MATCH 0x8792f0 _ZN10CBaseTowerD0Ev
// MATCH 0x87933c _ZN10CBaseTower11WeaponFiresEP11CWeaponSlot
// MATCH 0x8793e8 _ZN10CBaseTower13PlayAnimationEv
// MATCH 0x8794b0 _ZN10CBaseTower11WeaponReadyEP11CWeaponSlot
// MATCH 0x8795e4 _ZN10CBaseTower11WeaponCoolsEP11CWeaponSlot
// MATCH 0x8795e8 _ZN10CBaseTower7AddPopsEi
// MATCH 0x8796e8 _ZN10CBaseTower13SetTargetModeEib
// MATCH 0x87976c _ZN10CBaseTower15FireHeldWeaponsEb
// MATCH 0x879844 _ZN10CBaseTower8AnnounceEv
// MATCH 0x87988c _ZN10CBaseTower5StartEv
// MATCH 0x879988 _ZN10CBaseTower13EnableWeaponsEv
// MATCH 0x879ad8 _ZN10CBaseTower9SetSourceEPS_
// MATCH 0x879b44 _ZN10CBaseTower11HandleEventEP18CTowerRemovedEventRb
// MATCH 0x879b64 _ZThn200_N10CBaseTower11HandleEventEP18CTowerRemovedEventRb
// MATCH 0x879b84 _ZN10CBaseTower10SetSystemsEP13BattleSystems
// MATCH 0x879bdc _ZN10CBaseTower8MoveMadeE5CVec2
// MATCH 0x879c34 _ZN10CBaseTower8TurnMadeEf
// MATCH 0x879c84 _ZN10CBaseTower9ShowRangeEb
// MATCH 0x879c90 _ZN10CBaseTower9SetShadowERK7CColour
// MATCH 0x879c9c _ZN10CBaseTower9SetSpriteEP15CCompoundSprite
// MATCH 0x879dec _Z9StopPartsP15CCompoundSpriteb
// MATCH 0x879e8c _ZN10CBaseTower6SetAimE5CVec2
// MATCH 0x879f60 _ZN10CBaseTower13SetTrackPlaceE5CVec2
// MATCH 0x879f6c _ZNK10CBaseTower7IndexOfEP11CWeaponSlot
// MATCH 0x879fa0 _ZNK10CBaseTower7GetSlotEP7CWeapon
// MATCH 0x879ffc _ZNK10CBaseTower9GetMuzzleEv
// MATCH 0x87a0a4 _ZN10CBaseTower11UpdateTimerERKf
// MATCH 0x87a0bc _ZN10CBaseTower6UpdateERKf
// MATCH 0x87a6b0 _ZN10CBaseTower5ShootERKfP7CWeapon
// MATCH 0x87af00 _ZNK10CBaseTower10FindTargetEP7CWeaponRK5CVec2RKf
// MATCH 0x87b2a4 _ZNK10CBaseTower14GetWeaponRangeEv
// MATCH 0x87b66c _ZN10CBaseTower9DrawTowerEv
// MATCH 0x87bbb0 _ZNK10CBaseTower8GetPlaceEv
// MATCH 0x87bc5c _ZN10CBaseTower7AddMadeEPS_
// MATCH 0x87bca8 _ZN10CBaseTower10RemoveMadeEPS_
// MATCH 0x87bd38 _ZN10CBaseTower9PlaceMadeEv
// MATCH 0x87bda0 _ZN10CBaseTower12CountUpgradeEj
// MATCH 0x87be34 _ZN10CBaseTower14ResetAnimationEv
// MATCH 0x87bf20 _ZN10CBaseTower13OnBloonEscapeEP6CBloon
// MATCH 0x87bfd0 _ZN10CBaseTower7SendAimER7AimList
// MATCH 0x87c0a8 _ZN10CBaseTower14SetMuzzleAngleEf
// MATCH 0x87c108 _ZN10CBaseTower9HighlightEb
// MATCH 0x87c180 _ZN10CBaseTower9OnRemovedEv
// MATCH 0x87c1c8 _ZNK10CBaseTower7GetPopsEv
// MATCH 0x87c274 _ZNSt6__ndk16__sortIRN12_GLOBAL__N_16CloserEPP10CBaseTowerEEvT0_S7_T_
// MATCH 0x87ca8c _ZNSt6__ndk17__sort3IRN12_GLOBAL__N_16CloserEPP10CBaseTowerEEjT0_S7_S7_T_
// MATCH 0x87ccc0 _ZNSt6__ndk17__sort4IRN12_GLOBAL__N_16CloserEPP10CBaseTowerEEjT0_S7_S7_S7_T_
// MATCH 0x87ce78 _ZNSt6__ndk17__sort5IRN12_GLOBAL__N_16CloserEPP10CBaseTowerEEjT0_S7_S7_S7_S7_T_
// MATCH 0x87d0a8 _ZNSt6__ndk127__insertion_sort_incompleteIRN12_GLOBAL__N_16CloserEPP10CBaseTowerEEbT0_S7_T_
// MATCH 0x6f3c1c _ZNSt6__ndk16vectorIP10CBaseTowerNS_9allocatorIS2_EEE21__push_back_slow_pathIRKS2_EEvOT_
// MATCH 0x8792e8 _ZThn200_N10CBaseTowerD1Ev
// MATCH 0x879314 _ZThn200_N10CBaseTowerD0Ev
#include <algorithm>
#include <string.h>
#include "game_profile.h"
#include "math_helper.h"
#include "status_effect.h"
#include "tower_manager.h"
#include "weapon_task.h"

static int lastTower;

CBaseTower::CBaseTower()
    : isAircraft(false), noUpgrades(false), users(1), active(true), popCount(0), showsRange(false), unknown125(true),
      unknown126(false), unknown127(true), canSpot(true), spotter(0), unknown138(true), timer(0), sprite(0),
      colour(0xff, 0xff, 0xff, 0xff), rangeColour(0, 0, 0, 0x40), shownRange(35), playing(false),
      skipsFirstFrame(false), keepsFrame(false), animationSlot(-1), animatesParts(false), weaponsOnTop(false),
      confirmsUpgrade(false), removed(false), firesAndGoes(false), popsToGo(-1), roundsLived(0), upgrading(0), worth(0),
      changed(false), inWater(false), ground(true, false), ignoredByOthers(false), canStack(false), roundToUnlock(0), eatenByBoss(false), eatRadius(0),
      isRound(true), radius(20), width(0), height(0), isPreview(false), turns(false),
      aim(CVec2(GetScreenSize().width * 0.5f, GetScreenSize().height * 0.5f)), trackPlace(-1, -1), firesFromTarget(false),
      firesInSequence(false), muzzleAngle(0), everyShots(0), shots(0), source(0), duration(-1), age(0), side(0),
      aimChanged(false), drawPasses(2), highlighted(false), highlightScale(1.05f) {
  towerId = ++lastTower;
  memset(upgrades, 0, sizeof(upgrades));
  modifiers.tower = this;
}
CBaseTower::~CBaseTower() {
  size_t n = weapons.size();
  for (size_t i = 0; i < n; ++i) weapons[i]->Remove();
  for (size_t i = 0; i < n; ++i) {
    CWeaponSlot *&w = weapons[i];
    if (w) {
      delete w;
      w = 0;
    }
  }
  weapons.clear();
  Finish();
  if (timer) {
    delete timer;
    timer = 0;
  }
  if (sprite) {
    delete sprite;
    sprite = 0;
  }
}
void CBaseTower::AddUser() { ++users; }
void CBaseTower::RemoveUser() { --users; }
void CBaseTower::Finish() {
  for (std::vector<CBaseTower *>::iterator i = made.begin(), end = made.end(); i != end; ++i) (*i)->removed = true;
  made.clear();
}
void CBaseTower::OnRemoved() { Finish(); }
int CBaseTower::GetPops() const { return popCount; }

void CBaseTower::WeaponFires(CWeaponSlot *slot) {
  if (!slot) return;
  if (animationSlot >= 0 && animationSlot < weapons.size()) {
    if (weapons[animationSlot] != slot) return;
  } else if (slot->GetWeapon()->tower != this) {
    return;
  }
  if (slot->GetWeapon() && (!slot->GetWeapon()->manual || slot->GetWeapon()->animatesManual) && slot->GetWeapon()->animatesTower)
    PlayAnimation();
}
void CBaseTower::PlayAnimation() {
  CCompoundSprite *s = modifiers.GetSprite(sprite);
  if (!s) return;
  CSpriteTimeline *t = s->timeline;
  if (!t) return;
  if (!keepsFrame) ResetAnimation();
  if (t->state == 0) t->SetTime(0, false);
  t->GoTo(t->length);
  if (animatesParts) {
    for (std::vector<CSprite *>::iterator i = sprite->parts.begin(), end = sprite->parts.end(); i != end; ++i) {
      if ((*i)->kind == 2) {
        CSpriteTimeline *part = static_cast<CCompoundSprite *>(*i)->timeline;
        if (part) part->GoTo(part->length);
      }
    }
  }
  playing = true;
}
void CBaseTower::WeaponReady(CWeaponSlot *slot) {
  if (!slot) return;
  if (animationSlot >= 0 && animationSlot < weapons.size()) {
    if (weapons[animationSlot] != slot) return;
  } else if (slot->GetWeapon()->tower != this) {
    return;
  }
  if (slot->GetWeapon() && (!slot->GetWeapon()->manual || slot->GetWeapon()->animatesManual) && slot->GetWeapon()->animatesTower) {
    CCompoundSprite *s = modifiers.GetSprite(sprite);
    if (!s) return;
    CSpriteTimeline *t = s->timeline;
    if (!t) return;
    t->Stop();
    if (animatesParts) {
      for (std::vector<CSprite *>::iterator i = sprite->parts.begin(), end = sprite->parts.end(); i != end; ++i) {
        if ((*i)->kind == 2) {
          CSpriteTimeline *part = static_cast<CCompoundSprite *>(*i)->timeline;
          if (part) part->Stop();
        }
      }
    }
    playing = false;
  }
}
void CBaseTower::WeaponCools(CWeaponSlot *slot) {}

// Pops count for the tower that made this one, too. After `popsToGo` of them the tower fires its last
// weapons and goes.
void CBaseTower::AddPops(int pops) {
  if (source) source->AddPops(pops);
  popCount += pops;
  if (!removed && popsToGo > 0 && popCount >= popsToGo) {
    // The original looks whether slot i is there, not slot n.
    for (unsigned i = 0; i < goneSlots.size(); ++i) {
      int n = goneSlots[i];
      if (n >= 0 && n < (int)weapons.size() && weapons[i] && weapons[n]->GetWeapon()) {
        weapons[n]->GetWeapon()->SetTarget(0);
        weapons[n]->GetWeapon()->Fire();
      }
    }
    removed = true;
  }
}
void CBaseTower::SetTargetMode(int mode, bool fire) {
  targetMode = mode;
  if (!fire) return;
  for (std::vector<int>::iterator i = heldWeapons.begin(); i != heldWeapons.end(); ++i) {
    unsigned slot = *i;
    if (slot < weapons.size()) {
      CWeapon *w = weapons[slot]->GetWeapon();
      if (w && !(w->heldModes & targetMode)) {
        w->SetTarget(0);
        w->Fire();
      }
    }
  }
}
void CBaseTower::FireHeldWeapons(bool unknown) {
  for (std::vector<int>::iterator i = heldWeapons.begin(); i != heldWeapons.end(); ++i) {
    unsigned slot = *i;
    if (slot < weapons.size()) {
      CWeapon *w = weapons[slot]->GetWeapon();
      if (w && ((!unknown && w->heldModes == 0) || !(w->heldModes & targetMode))) {
        w->SetTarget(0);
        w->Fire();
      }
    }
  }
}
void CBaseTower::Announce() {
  for (std::vector<CWeaponSlot *>::iterator i = weapons.begin(); i != weapons.end(); ++i) {
    CWeapon *w = (*i)->GetWeapon();
    if (w) w->Announce();
  }
}
void CBaseTower::Start() {
  if (!systems) return;
  if (type == 1ul << 15) trackPlace = CVec2(GetScreenSize().width * 0.5f, GetScreenSize().height * 0.5f);
  EnableWeapons();
  FireHeldWeapons(false);
  Announce();
}
void CBaseTower::EnableWeapons() {
  if (firesInSequence) {
    for (unsigned i = 0; i < groups.size(); ++i) {
      unsigned n = groups[i][turn[i]];
      if (n < weapons.size()) {
        CWeapon *w = weapons[n]->GetWeapon();
        if (w) w->automatic = modifiers.SlotEnabled(weapons[n]->IsEnabled(), n, weapons[n]);
      }
    }
  } else {
    for (unsigned i = 0; i < weapons.size(); ++i) {
      CWeapon *w = weapons[i]->GetWeapon();
      if (w) w->automatic = modifiers.SlotEnabled(weapons[i]->IsEnabled(), i, weapons[i]);
    }
  }
}
void CBaseTower::SetSource(CBaseTower *t) {
  source = t;
  Observe(systems->events);
}
void CBaseTower::HandleEvent(CTowerRemovedEvent *event, bool &stop) {
  if (event->tower == source) {
    source = 0;
    removed = true;
  }
}
void CBaseTower::SetSystems(BattleSystems *s) {
  systems = s;
  for (std::vector<CWeaponSlot *>::iterator i = weapons.begin(); i != weapons.end(); ++i) {
    CWeapon *w = (*i)->GetWeapon();
    if (w) w->systems = s;
  }
}
void CBaseTower::MoveMade(CVec2 to) {
  for (std::vector<CBaseTower *>::iterator i = made.begin(); i != made.end(); ++i) (*i)->MoveTo(to);
}
void CBaseTower::TurnMade(float degrees) {
  for (std::vector<CBaseTower *>::iterator i = made.begin(); i != made.end(); ++i) (*i)->SetAngle(degrees);
}
void CBaseTower::ShowRange(bool on) { showsRange = on; }
void CBaseTower::SetShadow(const CColour &c) { rangeColour = c; }

void StopParts(CCompoundSprite *s, bool rewind) {
  if (!s) return;
  if (s->timeline) {
    if (rewind) s->timeline->SetTime(0, false);
    s->timeline->Loop(false);
  }
  size_t n = s->parts.size();
  for (size_t i = 0; i < n; ++i) {
    CSprite *part = s->parts[i];
    if (part && part->kind == 2) StopParts(static_cast<CCompoundSprite *>(part), rewind);
  }
}
void CBaseTower::SetSprite(CCompoundSprite *s) {
  sprite = s;
  if (!s) return;
  CSpriteTimeline *t = s->timeline;
  if (!t) return;
  t->SetTime(0, false);
  CSpriteTrack *track = t->Find("FirePosition");
  if (track) {
    CVec2 at = track->points[0].at;
    muzzle = at;
    muzzleAngle = at.Angle();
  } else {
    muzzle = CVec2(0, 0);
    muzzleAngle = 0;
  }
  if (!animatesParts) {
    for (std::vector<CSprite *>::iterator i = sprite->parts.begin(), end = sprite->parts.end(); i != end; ++i)
      if ((*i)->kind == 2) StopParts(static_cast<CCompoundSprite *>(*i), true);
  }
}
void CBaseTower::SetAim(CVec2 at) {
  aim = at;
  if (type != 1ul << 48 && type != 1ul << 49) SetAngle((aim - GetPosition()).Angle() * 180 / 3.1415927f + 90);
  aimChanged = true;
}
void CBaseTower::SetTrackPlace(CVec2 at) { trackPlace = at; }
int CBaseTower::IndexOf(CWeaponSlot *slot) const {
  size_t n = weapons.size();
  for (size_t i = 0; i < n; ++i)
    if (weapons[i] == slot) return i;
  return -1;
}
CWeaponSlot *CBaseTower::GetSlot(CWeapon *weapon) const {
  for (std::vector<CWeaponSlot *>::const_iterator i = weapons.begin(); i != weapons.end(); ++i)
    if ((*i)->GetWeapon() == weapon) return *i;
  return 0;
}
CVec2 CBaseTower::GetMuzzle() const {
  CVec2 v = muzzle;
  v.SetAngle(muzzleAngle + angle * 3.1415927f / 180);
  return v + GetPosition();
}
void CBaseTower::UpdateTimer(const float &dt) {
  if (timer) timer->Update(dt);
}
void CBaseTower::Update(const float &dt) {
  if (!active) return;
  CCompoundSprite *s = modifiers.GetSprite(sprite);
  if (s) {
    CSpriteTimeline *t = s->timeline;
    s->Update(dt);
    if (timer) timer->Update(dt);
    if (t && t->state == 0 && playing) {
      if (!keepsFrame || (type == 1ul << 16 && upgrades[0] == 4)) ResetAnimation();
      playing = false;
    }
  }
  if (systems->mode->paused) return;
  if (duration >= 0 && systems->rounds->playing) {
    float most = modifiers.TowerDuration(duration);
    age += dt;
    if (age >= most) removed = true;
  }
  bool aims = false;
  if (firesInSequence) {
    for (unsigned i = 0; i < groups.size(); ++i) {
      unsigned n = groups[i][turn[i]];
      if (n < weapons.size()) {
        CWeapon *w = weapons[n]->GetWeapon();
        if (w) {
          bool on = modifiers.SlotEnabled(weapons[n]->IsEnabled(), n, weapons[n]);
          w->automatic = on;
          if (w->AimsItself()) aims = true;
          if (Shoot(dt, w)) {
            turn[i] = (turn[i] + 1) % groups[i].size();
            ++shots;
          } else if (!on || (w->mostAmmo.Get() > 0 && w->ammo == 0)) {
            turn[i] = (turn[i] + 1) % groups[i].size();
          }
        }
      }
    }
    for (unsigned i = 0; i < weapons.size(); ++i) {
      if (weapons[i]->GetWeapon() && weapons[i]->GetWeapon()->manual) {
        weapons[i]->GetWeapon()->automatic = modifiers.SlotEnabled(weapons[i]->IsEnabled(), i, weapons[i]);
        Shoot(dt, weapons[i]->GetWeapon());
      }
    }
  } else {
    for (unsigned i = 0; i < weapons.size(); ++i) {
      CWeapon *w = weapons[i]->GetWeapon();
      if (w) {
        w->automatic = modifiers.SlotEnabled(weapons[i]->IsEnabled(), i, weapons[i]);
        aims = w->aimsItself || aims;
        if (Shoot(dt, w)) ++shots;
      }
    }
  }
  if (aims && turns) {
    CVec2 sum(0, 0);
    int count = 0;
    for (unsigned i = 0; i < weapons.size(); ++i) {
      if (modifiers.SlotEnabled(weapons[i]->IsEnabled(), i, weapons[i])) {
        CWeapon *w = weapons[i]->GetWeapon();
        if (w && !w->IsHeld() && !w->manual && w->turnsSprite && w->aimsItself && w->showsRange && w->target) {
          CVec2 d = w->GetDirection();
          d.Normalise();
          sum = sum + d;
          ++count;
        }
      }
    }
    if (count) SetAngle((sum / count).Angle() * 180 / 3.1415927f + 90);
  }
  if (firesAndGoes) removed = true;
  if (!everyNthSlots.empty() && shots >= everyShots) {
    // The original counts these slots but takes their numbers from the list for bloons that escape.
    for (size_t i = 0; i < everyNthSlots.size(); ++i) {
      CWeapon *w = weapons[escapeSlots[i]]->GetWeapon();
      if (w && w->state == CWeapon::kReady) {
        w->Fire();
        w->ResetCooldown();
      }
    }
    shots = 0;
  }
}
inline float CWeapon::GetHalfArc() const { return tower->modifiers.WeaponTargetingArc(halfArc * 2) * 0.5f; }
namespace {
struct Closer {
  Closer(CVec2 a) : at(a) {}
  bool operator()(const CBaseTower *a, const CBaseTower *b) const {
    CVec2 da = a->GetPosition() - at;
    CVec2 db = b->GetPosition() - at;
    return da.LengthSquared() < db.LengthSquared();
  }
  CVec2 at;
};
}
// Finds a target and lets the weapon work. A weapon that finds none in the tower's own range tries the
// ranges of the other towers, the closest first.
bool CBaseTower::Shoot(const float &dt, CWeapon *weapon) {
  if (!active) return false;
  bool fired = false;
  if (weapon) {
    CBloonManager *bloons = systems->bloons;
    if (firesAndGoes) weapon->Fire();
    bool lent = false;
    if (bloons) {
      CBloonTargetingFilter filter(weapon->def->filter);
      bool camo = CanTargetCamo();
      if (!camo) filter.Add(1, FilterRule(kFilterStatus, 0x400, 1));
      bloons->filter = &filter;
      CVec2 at = GetPosition();
      if (weapon->aimsItself) at += (weapon->GetMuzzle() - GetPosition()) * 0.1f;
      float range = weapon->GetTargetRange();
      CBloon *target = FindTarget(weapon, at, range);
      if (!target && weapon->sharesRanges && !bloons->objects.empty()) {
        std::vector<CBaseTower *> others = systems->towers->objects;
        std::sort(others.begin(), others.end(), Closer(GetPosition()));
        for (unsigned i = 0; i < others.size(); ++i) {
          CBaseTower *t = others[i];
          if (t && t != this && t->active && !t->removed && t->canSpot) {
            CVec2 from = t->type == 1ul << 18 ? t->made[0]->GetPosition() : t->GetPosition();
            float r = t->type == 1ul << 18 ? t->made[0]->GetWeaponRange() : t->GetWeaponRange();
            // The original never takes this back: once a tower that sees camo was asked, the target counts as seen.
            if (!camo && t->CanTargetCamo()) {
              lent = true;
              filter.Remove(1, FilterRule(kFilterStatus, 0x400, 1));
            }
            target = FindTarget(weapon, from, r);
            if (target) {
              spotter = t;
              break;
            }
            if (lent) filter.Add(1, FilterRule(kFilterStatus, 0x400, 1));
          }
        }
      }
      bloons->filter = &bloons->noFilter;
      weapon->target = target;
    }
    if (lent) canTargetCamo = true;
    fired = weapon->Update(dt);
    if (lent) canTargetCamo = false;
  }
  spotter = 0;
  return fired;
}
CBloon *CBaseTower::FindTarget(CWeapon *weapon, const CVec2 &at, const float &range) const {
  CBloonManager *bloons = systems->bloons;
  int mode = weapon->targetMode.set ? weapon->targetMode.value : targetMode;
  CBloon *found = 0;
  switch (mode) {
  case 1: found = bloons->FindFirst(at, range); break;
  case 2: found = bloons->FindLast(at, range); break;
  case 4:
  case 0x10: found = bloons->FindClosest(at, range); break;
  case 8: found = bloons->FindStrongest(at, range); break;
  case 0x20:
  case 0x40:
  case 0x80: found = bloons->FindFirstOnScreen(); break;
  case 0x100: {
    // The one that the tower has to turn least for, within the weapon's angle.
    std::vector<CBloon *> all;
    bloons->GetBloonsInRange(at, range, all);
    float facing = ToRadians(angle - 90);
    CVec2 from = at;
    size_t n = all.size();
    float least = weapon->GetHalfArc();
    for (size_t i = 0; i < n; ++i) {
      CBloon *b = all[i];
      float d = (b->GetPosition() - from).Angle() - facing;
      d = d > 3.1415927f    ? Mod(d + 3.1415927f, 6.2831855f) - 3.1415927f
          : d < -3.1415927f ? Mod(d - 3.1415927f, 6.2831855f) + 3.1415927f
                            : d;
      if (Abs(d) < least) {
        least = Abs(d);
        found = b;
      }
    }
    break;
  }
  }
  return found;
}
float CBaseTower::GetWeaponRange() const {
  if (GetShownRange().used) {
    float range = GetShownRange().value;
    return modifiers.TargetRange(range, 0);
  }
  float most = 0;
  for (unsigned i = 0; i < weapons.size(); ++i) {
    if (modifiers.SlotEnabled(weapons[i]->IsEnabled(), i, weapons[i])) {
      CWeapon *w = weapons[i]->GetWeapon();
      if (w && !w->IsHeld() && w->GetTargetRange() > most && !w->manual && w->showsRange) most = w->GetTargetRange();
    }
  }
  return most;
}
void CBaseTower::DrawTower() {
  DrawSprite(false);
  if (timer) {
    timer->MoveTo(GetPosition());
    timer->Draw(1);
  }
}
PlaceRect CBaseTower::GetPlace() const {
  CVec2 at = GetPosition() - CVec2(modifiers.Footprint(width) * 0.5f, modifiers.Footprint(height) * 0.5f);
  return PlaceRect(at.x, at.y, modifiers.Footprint(width), modifiers.Footprint(height));
}
void CBaseTower::AddMade(CBaseTower *t) {
  if (t) made.push_back(t);
}
void CBaseTower::RemoveMade(CBaseTower *t) {
  for (std::vector<CBaseTower *>::iterator i = made.begin(); i != made.end(); ++i) {
    if (*i == t) {
      made.erase(i);
      return;
    }
  }
}
void CBaseTower::PlaceMade() {
  for (std::vector<CBaseTower *>::iterator i = made.begin(); i != made.end(); ++i) {
    CAircraft *a = static_cast<CAircraft *>(*i);
    a->TakeOff();
    a->FlyAround(GetPosition());
    a->side = side;
  }
}
void CBaseTower::CountUpgrade(unsigned path) {
  upgrading = path;
  if (path < 2) ++upgrades[path];
  upgrading = 0;
  for (size_t i = 0; i < made.size(); ++i) {
    made[i]->CountUpgrade(path);
    systems->towerTypes->SetSprite(made[i], 0);
  }
}
static inline void RewindAll(CSpriteTimeline *t, CCompoundSprite *const &sprite, const bool &animatesParts) {
    t->SetTime(0, false);
    if (animatesParts) {
      for (std::vector<CSprite *>::iterator i = sprite->parts.begin(), end = sprite->parts.end(); i != end; ++i) {
        if ((*i)->kind == 2) {
          CSpriteTimeline *part = static_cast<CCompoundSprite *>(*i)->timeline;
          if (part) part->SetTime(0, false);
        }
      }
    }
}
void CBaseTower::ResetAnimation() {
  CSpriteTimeline *t = modifiers.GetSprite(sprite)->timeline;
  if (!t) return;
  if (modifiers.SkipsFirstFrame(skipsFirstFrame)) {
    const CSpriteTimeline::Frame *f = t->GetFirstFrame();
    t->SetTime(f ? f->end + 0.0f : 0, false);
  } else {
    RewindAll(t, sprite, animatesParts);
  }
}
void CBaseTower::OnBloonEscape(CBloon *bloon) {
  for (size_t i = 0; i < escapeSlots.size(); ++i) {
    CWeapon *w = weapons[escapeSlots[i]]->GetWeapon();
    if (w && w->automatic && w->state == CWeapon::kReady && w->def->filter.Accepts(bloon)) {
      w->SetTarget(bloon);
      w->Fire();
      w->ResetCooldown();
    }
  }
}
void CBaseTower::SendAim(AimList &out) {
  if (!aimChanged) return;
  aimChanged = false;
  out.aims.push_back(AimList::Aim(towerId, GetAim() - GetPosition()));
}
void CBaseTower::SetMuzzleAngle(float degrees) {
  for (unsigned i = 0; i < weapons.size(); ++i) weapons[i]->GetWeapon()->muzzleAngle = degrees;
}
void CBaseTower::Highlight(bool on) {
  if (!sprite) return;
  if (on) {
    if (!highlighted) sprite->SetScale(scale * highlightScale);
  } else if (highlighted) {
    sprite->SetScale(scale / highlightScale);
  }
  highlighted = on;
}
