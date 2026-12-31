// Towers. Class names and the JSON keys in the header are in the binary, the other names are ours.
// MATCH 0x4b6138 _GLOBAL__sub_I_BaseTower.cpp
// MATCH 0x4b67c8 _ZN10CBaseTower7AddUserEv
// MATCH 0x4b67d8 _ZN10CBaseTower10RemoveUserEv
// MATCH 0x4b67e8 _ZN10CBaseTowerC2Ei
// MATCH 0x4b6a88 _ZNSt6__ndk16vectorIjNS_9allocatorIjEEED2Ev
// MATCH 0x4b6aa0 _ZNSt6__ndk16vectorIP11CWeaponSlotNS_9allocatorIS2_EEED2Ev
// MATCH 0x4b6ab8 _ZN14CModifierStackD2Ev
// MATCH 0x4b6b38 _ZNSt6__ndk16vectorIP10CBaseTowerNS_9allocatorIS2_EEED2Ev
// MATCH 0x4b6b50 _ZN10CBaseTowerD2Ev
// MATCH 0x4b6e84 _ZN10CBaseTower10RemoveMadeEv
// MATCH 0x4b6eb0 _ZThn200_N10CBaseTowerD1Ev
// MATCH 0x4b6eb8 _ZThn216_N10CBaseTowerD1Ev
// MATCH 0x4b6ec0 _ZN10CBaseTowerD0Ev
// MATCH 0x4b6ed8 _ZThn200_N10CBaseTowerD0Ev
// MATCH 0x4b6ef4 _ZThn216_N10CBaseTowerD0Ev
// MATCH 0x4b6f10 _ZN10CBaseTower11WeaponFiresEP11CWeaponSlot
// MATCH 0x4b6f98 _ZN10CBaseTower13PlayAnimationEv
// MATCH 0x4b7074 _ZN10CBaseTower11WeaponReadyEP11CWeaponSlot
// MATCH 0x4b7188 _ZN10CBaseTower11WeaponCoolsEP11CWeaponSlot
// MATCH 0x4b718c _ZN10CBaseTower7AddPopsEiP6CBloon
// MATCH 0x4b72a0 _ZN10CBaseTower13SetTargetModeEib
// MATCH 0x4b7320 _ZN10CBaseTower15FireHeldWeaponsEb
// MATCH 0x4b73fc _ZNK10CBaseTower9CheckHeldEv
// MATCH 0x4b7448 _ZN10CBaseTower8AnnounceEv
// MATCH 0x4b7494 _ZNK10CBaseTower15HasManualWeaponEv
// MATCH 0x4b74f4 _ZN10CBaseTower5StartEv
// MATCH 0x4b7650 _ZN10CBaseTower13EnableWeaponsEv
// MATCH 0x4b7798 _ZN10CBaseTower9SetSourceEPS_
// MATCH 0x4b77f8 _ZN10CBaseTower2OnEP18CTowerRemovedEventPb
// MATCH 0x4b781c _ZThn216_N10CBaseTower2OnEP18CTowerRemovedEventPb
// MATCH 0x4b7840 _ZN10CBaseTower10SetSystemsEP13BattleSystems
// MATCH 0x4b7894 _ZN10CBaseTower8MoveMadeE4Vec2
// MATCH 0x4b78ec _ZN10CBaseTower8TurnMadeEf
// MATCH 0x4b793c _ZN10CBaseTower9ShowRangeEb
// MATCH 0x4b7944 _ZN10CBaseTower14SetRangeColourE7CColour
// MATCH 0x4b7950 _Z9StopPartsP15CCompoundSpriteb
// MATCH 0x4b79f8 _ZN10CBaseTower9SetSpriteEP15CCompoundSprite
// MATCH 0x4b7b64 _ZN10CBaseTower6SetAimE4Vec2
// MATCH 0x4b7c4c _ZN10CBaseTower13SetTrackPlaceE4Vec2
// MATCH 0x4b7c58 _ZNK10CBaseTower7IndexOfEP11CWeaponSlot
// MATCH 0x4b7c90 _ZNK10CBaseTower7GetSlotEP7CWeapon
// MATCH 0x4b7cec _ZNK10CBaseTower9GetMuzzleEv
// MATCH 0x4b7d88 _ZN10CBaseTower11UpdateTimerERKf
// MATCH 0x4b881c _ZNK10CBaseTower10FindTargetEP7CWeaponRK4Vec2RKf
// MATCH 0x4b8b58 _ZNK10CBaseTower14GetWeaponRangeEv
// MATCH 0x4b8c78 _ZN10CBaseTower9DrawRangeEv
// MATCH 0x4b8f20 _ZN10CBaseTower10DrawSpriteEv
// MATCH 0x4b9190 _ZNK10CBaseTower8GetPlaceEv
// MATCH 0x4b9238 _ZN10CBaseTower7AddMadeEPS_
// MATCH 0x4b934c _ZN10CBaseTower10RemoveMadeEPS_
// MATCH 0x4b93c0 _ZN10CBaseTower9PlaceMadeEv
// MATCH 0x4b9418 _ZN10CBaseTower12CountUpgradeEj
// MATCH 0x4b94b8 _ZN10CBaseTower14ResetAnimationEv
// MATCH 0x4b9594 _ZN10CBaseTower2OnEP18CBloonEscapedEventPb
// MATCH 0x4b9634 _ZN10CBaseTower13OnBloonEscapeEP6CBloon
// MATCH 0x4b96d4 _ZThn200_N10CBaseTower2OnEP18CBloonEscapedEventPb
// MATCH 0x4b976c _ZN10CBaseTower7SendAimER11NetSyncList
// MATCH 0x4b98c4 _ZN10CBaseTower10NextRandomEv
// MATCH 0x4b98fc _ZN10CBaseTower9HighlightEb
// MATCH 0x4b997c _ZN10CBaseTower9OnRemovedEv
// MATCH 0x4b99a8 _ZNK10CBaseTower7GetPopsEv
// MATCH 0x4b99b0 _ZN9CObserverI18CTowerRemovedEventED2Ev
// MATCH 0x4b99ec _ZN9CObserverI18CTowerRemovedEventED0Ev
// MATCH 0x4b9a28 _ZN9CObserverI18CTowerRemovedEventE2OnEPS0_Pb
// MATCH 0x4b9a34 _ZNSt6__ndk16__sortIR11CloserTowerPP10CBaseTowerEEvT0_S6_T_
// MATCH 0x4ba0a8 _ZNSt6__ndk17__sort3IR11CloserTowerPP10CBaseTowerEEjT0_S6_S6_T_
// MATCH 0x4ba320 _ZNSt6__ndk17__sort4IR11CloserTowerPP10CBaseTowerEEjT0_S6_S6_S6_T_
// MATCH 0x4ba4c8 _ZNSt6__ndk17__sort5IR11CloserTowerPP10CBaseTowerEEjT0_S6_S6_S6_S6_T_
// MATCH 0x4ba6f0 _ZNSt6__ndk118__insertion_sort_3IR11CloserTowerPP10CBaseTowerEEvT0_S6_T_
// MATCH 0x4ba85c _ZNSt6__ndk127__insertion_sort_incompleteIR11CloserTowerPP10CBaseTowerEEbT0_S6_T_
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include <algorithm>
#include <string.h>
#include "math_helper.h"
#include "status_effect.h"
#include "tower_manager.h"
#include "weapon_task.h"

// Of the aircraft and the tower factory, whose classes are matched elsewhere.
void TakeOff(CAircraft *a);                                 // 0x4b2d4c
void FlyAround(CAircraft *a, Vec2 at);                      // 0x4b3cb8
void UpdateGraphic(CTowerFactory *f, CBaseTower *t, void *unknown);  // 0x3e0d78
unsigned UpgradeStateBit(unsigned char first, unsigned char second);  // 0x4bb510

class CDebugCircle : public CBasePositionableObject {
public:
  CDebugCircle(const Vec2 &at, const float &radius, const CColour &colour, const float &degrees);  // 0x6778c4
  void SetColour(const CColour &c) {
    colour = c;
    edge = c;
    changed = true;
  }
  void SetRadius(float r) {
    radius = r;
    changed = true;
    Build();
  }
  void Build();                       // 0x7779cc
  char padc8[0xc];
  float radius;                       // +0xd4
  unsigned colour, edge;              // +0xd8
  float degrees;                      // +0xe0
  bool changed;                       // +0xe4
};
struct NetSyncList {
  struct Aim {
    Aim(int i, Vec2 o) : id(i), offset(o) {}
    int id;
    Vec2 offset;
  };
  char pad0[0x18];
  std::vector<Aim> aims;              // +0x18
};

static int lastTower;

void CBaseTower::AddUser() { ++users; }
void CBaseTower::RemoveUser() { --users; }

CBaseTower::CBaseTower(int p)
    : systems(0), isAircraft(false), noUpgrades(false), users(1), upgradeBit(0), active(true), popCount(0), showsRange(false),
      unknown135(true), unknown136(false), unknown137(true), canSpot(true), spotter(0), unknown148(true), timer(0),
      sprite(0), colour(0xff, 0xff, 0xff, 0xff), rangeColour(0, 0, 0, 0x40), shownRange(35), playing(false),
      skipsFirstFrame(false), keepsFrame(false), animationSlot(-1), animatesParts(false), weaponsOnTop(false),
      confirmsUpgrade(false), lifetime(-1), lived(0), removed(false), firesAndGoes(false), popsToGo(-1), unknown18c(0),
      upgrading(0), worth(0), changed(false), inWater(false), ground(true, false), ignoredByOthers(false),
      canStack(false), isRound(true), radius(20), width(0), height(0), isPreview(false), turns(false),
      aim(ScreenWidth() * 0.5f, ScreenHeight() * 0.5f), trackPlace(-1, -1), firesFromTarget(false),
      firesInSequence(false), muzzleAngle(0), everyShots(0), shots(0), source(0), hasDuration(false), duration(0),
      aimChanged(false), highlighted(false), needsWater(false), highlightScale(1.05f), player(p) {
  towerId = ++lastTower;
  memset(upgrades, 0, sizeof(upgrades));
  modifiers.tower = this;
}

inline void CBaseTower::RemoveWeapons() {
  unsigned n = weapons.size();
  for (unsigned i = 0; i < n; ++i) weapons[i]->Remove();
  for (unsigned i = 0; i < n; ++i) {
    if (weapons[i]) {
      delete weapons[i];
      weapons[i] = 0;
    }
  }
  weapons.clear();
}
CBaseTower::~CBaseTower() {
  RemoveWeapons();
  RemoveMade();
  if (timer) {
    delete timer;
    timer = 0;
  }
  if (sprite) {
    delete sprite;
    sprite = 0;
  }
}
void CBaseTower::RemoveMade() {
  for (std::vector<CBaseTower *>::iterator i = made.begin(), end = made.end(); i != end; ++i) (*i)->removed = true;
  made.clear();
}
void CBaseTower::WeaponFires(CWeaponSlot *slot) {
  if (!slot) return;
  if (animationSlot >= 0 && animationSlot < weapons.size()) {
    if (weapons[animationSlot] != slot) return;
  } else if (slot->GetWeapon()->GetTower() != this) {
    return;
  }
  if (slot->GetWeapon() && !slot->GetWeapon()->manual)
    PlayAnimation();
}
void CBaseTower::PlayAnimation() {
  CCompoundSprite *s = modifiers.GetDisplay(sprite);
  if (!s) return;
  CSpriteTimeline *t = s->timeline;
  if (!t) return;
  if (!keepsFrame) ResetAnimation();
  if (t->state == 0) t->SetTime(0, false);
  t->GoTo(t->length);
  if (animatesParts) {
    for (std::vector<CSprite *>::iterator end = sprite->parts.end(), i = sprite->parts.begin(); i != end; ++i) {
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
  } else if (slot->GetWeapon()->GetTower() != this) {
    return;
  }
  if (slot->GetWeapon() && !slot->GetWeapon()->manual) {
    CCompoundSprite *s = modifiers.GetDisplay(sprite);
    if (!s) return;
    CSpriteTimeline *t = s->timeline;
    if (!t) return;
    t->Stop();
    if (animatesParts) {
      for (std::vector<CSprite *>::iterator end = sprite->parts.end(), i = sprite->parts.begin(); i != end; ++i) {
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
void CBaseTower::AddPops(int pops, CBloon *bloon) {
  if (source) {
    source->AddPops(pops, bloon);
  } else if (bloon) {
    bloon->SetKiller(type, upgradeBit);
  }
  popCount += pops;
  if (!removed && popsToGo > 0 && popCount >= popsToGo) {
    // The original looks whether slot i is there, not slot n.
    for (unsigned i = 0; i < goneSlots.size(); ++i) {
      int n = goneSlots[i];
      if (n >= 0 && n < weapons.size() && weapons[i] && weapons[n]->GetWeapon()) {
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
void CBaseTower::CheckHeld() const {
  for (std::vector<CWeaponSlot *>::const_iterator i = weapons.begin(); i != weapons.end(); ++i) {
    CWeapon *w = (*i)->GetWeapon();
    if (w) w->IsHeld();
  }
}
void CBaseTower::Announce() {
  for (std::vector<CWeaponSlot *>::iterator i = weapons.begin(); i != weapons.end(); ++i) {
    CWeapon *w = (*i)->GetWeapon();
    if (w) w->Announce();
  }
}
bool CBaseTower::HasManualWeapon() const {
  for (std::vector<CWeaponSlot *>::const_iterator i = weapons.begin(); i != weapons.end(); ++i) {
    CWeapon *w = (*i)->GetWeapon();
    if (w && w->manual) return true;
  }
  return false;
}
void CBaseTower::Start() {
  if (!systems) return;
  if (!escapeSlots.empty() && type != 1ul << 59) CObserver<CBloonEscapedEvent>::Observe(systems->events);
  if (type == 1ul << 15) trackPlace = Vec2(ScreenWidth() * 0.5f, ScreenHeight() * 0.5f);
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
        if (w) w->automatic = modifiers.IsWeaponActive(weapons[n]->IsEnabled(), n, weapons[n]);
      }
    }
  } else {
    for (unsigned i = 0; i < weapons.size(); ++i) {
      CWeapon *w = weapons[i]->GetWeapon();
      if (w) w->automatic = modifiers.IsWeaponActive(weapons[i]->IsEnabled(), i, weapons[i]);
    }
  }
}
void CBaseTower::SetSource(CBaseTower *t) {
  source = t;
  CObserver<CTowerRemovedEvent>::Observe(systems->events);
}
void CBaseTower::On(CTowerRemovedEvent *event, bool *stop) {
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
void CBaseTower::MoveMade(Vec2 to) {
  for (std::vector<CBaseTower *>::iterator i = made.begin(); i != made.end(); ++i) (*i)->MoveTo(to);
}
void CBaseTower::TurnMade(float degrees) {
  for (std::vector<CBaseTower *>::iterator i = made.begin(); i != made.end(); ++i) (*i)->SetAngle(degrees);
}
void CBaseTower::ShowRange(bool on) { showsRange = on; }
void CBaseTower::SetRangeColour(CColour c) { rangeColour = c; }

void StopParts(CCompoundSprite *s, bool rewind) {
  if (!s) return;
  if (s->timeline) {
    if (rewind) s->timeline->SetTime(0, false);
    s->timeline->Loop(false);
  }
  unsigned n = s->parts.size();
  for (unsigned i = 0; i < n; ++i) {
    CSprite *part = s->parts[i];
    if (part && part->kind == 2) StopParts(static_cast<CCompoundSprite *>(part), rewind);
  }
}
void CBaseTower::SetSprite(CCompoundSprite *s) {
  if (sprite) {
    delete sprite;
    sprite = 0;
  }
  sprite = s;
  if (!s) return;
  CSpriteTimeline *t = s->timeline;
  if (!t) return;
  t->SetTime(0, false);
  CSpriteTrack *track = t->Find("FirePosition");
  if (track) {
    Vec2 at = track->points[0].at;
    muzzle = at;
    muzzleAngle = at.Angle();
  } else {
    muzzle = Vec2(0, 0);
    muzzleAngle = 0;
  }
  if (!animatesParts) {
    for (std::vector<CSprite *>::iterator end = sprite->parts.end(), i = sprite->parts.begin(); i != end; ++i)
      if ((*i)->kind == 2) StopParts(static_cast<CCompoundSprite *>(*i), true);
  }
}
void CBaseTower::SetAim(Vec2 at) {
  aim = at;
  if (type != 1ul << 32 && type != 1ul << 33) SetAngle((aim - GetPosition()).Angle() * 180 / 3.1415927f + 90);
  aimChanged = true;
}
void CBaseTower::SetTrackPlace(Vec2 at) { trackPlace = at; }
int CBaseTower::IndexOf(CWeaponSlot *slot) const {
  unsigned n = weapons.size();
  for (unsigned i = 0; i < n; ++i)
    if (weapons[i] == slot) return i;
  return -1;
}
CWeaponSlot *CBaseTower::GetSlot(CWeapon *weapon) const {
  for (std::vector<CWeaponSlot *>::const_iterator i = weapons.begin(); i != weapons.end(); ++i)
    if ((*i)->GetWeapon() == weapon) return *i;
  return 0;
}
Vec2 CBaseTower::GetMuzzle() const {
  Vec2 v = muzzle;
  v.SetAngle(muzzleAngle + angle * 3.1415927f / 180);
  return v + GetPosition();
}
void CBaseTower::UpdateTimer(const float &dt) {
  if (timer) timer->Update(dt);
}
void CBaseTower::Update(const float &dt) {
  if (!active) return;
  CCompoundSprite *s = modifiers.GetDisplay(sprite);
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
  if (hasDuration && systems->rounds->playing) {
    duration -= dt;
    if (duration <= 0) removed = true;
  }
  bool aims = false;
  if (firesInSequence) {
    for (unsigned i = 0; i < groups.size(); ++i) {
      unsigned n = groups[i][turn[i]];
      if (n < weapons.size()) {
        CWeapon *w = weapons[n]->GetWeapon();
        if (w) {
          bool on = modifiers.IsWeaponActive(weapons[n]->IsEnabled(), n, weapons[n]);
          w->automatic = on;
          if (w->AimsItself()) aims = true;
          if (Shoot(dt, w)) {
            turn[i] = (turn[i] + 1) % groups[i].size();
            ++shots;
          } else if (!on || w->IsEmpty()) {
            turn[i] = (turn[i] + 1) % groups[i].size();
          }
        }
      }
    }
    for (unsigned i = 0; i < weapons.size(); ++i) {
      if (weapons[i]->GetWeapon() && weapons[i]->GetWeapon()->manual) {
        weapons[i]->GetWeapon()->automatic = modifiers.IsWeaponActive(weapons[i]->IsEnabled(), i, weapons[i]);
        Shoot(dt, weapons[i]->GetWeapon());
      }
    }
  } else {
    for (unsigned i = 0; i < weapons.size(); ++i) {
      CWeapon *w = weapons[i]->GetWeapon();
      if (w) {
        w->automatic = modifiers.IsWeaponActive(weapons[i]->IsEnabled(), i, weapons[i]);
        aims = w->aimsItself || aims;
        if (Shoot(dt, w)) ++shots;
      }
    }
  }
  if (aims && turns) {
    Vec2 sum(0, 0);
    int count = 0;
    for (unsigned i = 0; i < weapons.size(); ++i) {
      if (modifiers.IsWeaponActive(weapons[i]->IsEnabled(), i, weapons[i])) {
        CWeapon *w = weapons[i]->GetWeapon();
        if (w && !w->manual && w->turnsSprite && w->aimsItself && w->showsRange && w->target) {
          Vec2 d = w->GetDirection();
          d.Normalise();
          sum = sum + d;
          ++count;
        }
      }
    }
    if (count) SetAngle((sum / count).Angle() * 180 / 3.1415927f + 90);
  }
  if (firesAndGoes) removed = true;
  if (lifetime > 0) {
    lived += dt;
    if (lived >= lifetime) removed = true;
  }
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
struct CloserTower {
  CloserTower(Vec2 a) : at(a) {}
  bool operator()(const CBaseTower *a, const CBaseTower *b) const {
    Vec2 da = a->GetPosition() - at;
    Vec2 db = b->GetPosition() - at;
    return da.LengthSquared() < db.LengthSquared();
  }
  Vec2 at;
};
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
      bool sees = CanTargetCamo();
      bool camo = weapon->camo.set ? weapon->camo.value : sees;
      if (!camo) filter.Add(1, FilterRule(kFilterStatus, 0x400, 1));
      bloons->filter = &filter;
      Vec2 at = GetPosition();
      if (weapon->aimsItself) at += (weapon->GetMuzzle() - GetPosition()) * 0.1f;
      CBloon *target = FindTarget(weapon, at, weapon->GetTargetRange());
      if (!target && weapon->sharesRanges && !bloons->objects.empty()) {
        std::vector<CBaseTower *> others = systems->towers->objects;
        std::sort(others.begin(), others.end(), CloserTower(GetPosition()));
        for (unsigned i = 0; i < others.size(); ++i) {
          CBaseTower *t = others[i];
          if (t && t != this && t->active && !t->removed && t->canSpot) {
            if (t->type == 1ul << 18) t = t->made[0];
            Vec2 from = t->GetPosition();
            float r = t->GetWeaponRange();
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
CBloon *CBaseTower::FindTarget(CWeapon *weapon, const Vec2 &at, const float &range) const {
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
    Vec2 from = at;
    unsigned n = all.size();
    float least = weapon->GetHalfArc();
    for (unsigned i = 0; i < n; ++i) {
      CBloon *b = all[i];
      float d = (b->GetPosition() - from).Angle() - facing;
      float turn = d;
      if (d > 3.1415927f)
        turn = Mod(d + 3.1415927f, 6.2831855f) - 3.1415927f;
      else if (d < -3.1415927f)
        turn = Mod(d - 3.1415927f, 6.2831855f) + 3.1415927f;
      d = turn;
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
  if (shownRange.used) {
    float range = shownRange.value;
    return modifiers.GetTargetRange(range);
  }
  float most = 0;
  for (unsigned i = 0; i < weapons.size(); ++i) {
    if (modifiers.IsWeaponActive(weapons[i]->IsEnabled(), i, weapons[i])) {
      CWeapon *w = weapons[i]->GetWeapon();
      if (w && w->GetTargetRange() > most && !w->manual && w->showsRange) most = w->GetTargetRange();
    }
  }
  return most;
}
void CBaseTower::DrawRange() {
  CWeapon *longest = 0;
  float most = 0;
  for (unsigned i = 0; i < weapons.size(); ++i) {
    if (modifiers.IsWeaponActive(weapons[i]->IsEnabled(), i, weapons[i])) {
      CWeapon *w = weapons[i]->GetWeapon();
      if (w && w->GetTargetRange() > most && !w->manual && w->showsRange) {
        most = w->GetTargetRange();
        longest = w;
      }
    }
  }
  if (longest) {
    longest->DrawRange();
    return;
  }
  if (showsRange && shownRange.used) {
    static CDebugCircle *circle = new CDebugCircle(Vec2(0, 0), 1, CColour(0xff, 0xff, 0xff, 0x80), 360);
    float range = modifiers.GetTargetRange(float(shownRange.value));
    circle->SetColour(CColour(rangeColour));
    circle->MoveTo(GetPosition());
    circle->SetRadius(range);
    circle->Draw(1);
    circle->SetRadius(range - 0.85f);
    circle->Draw(1);
  }
}
void CBaseTower::DrawSprite() {
  if (!active) return;
  UpdateMatrix(0);
  if (!weaponsOnTop) {
    for (unsigned i = 0; i < weapons.size(); ++i) {
      CWeapon *w = weapons[i]->GetWeapon();
      if (w) w->Draw();
    }
  }
  float turned = angle;
  CCompoundSprite *base = modifiers.GetBaseDisplay(0);
  if (base) {
    base->SetAngle(0);
    base->MoveTo(GetPosition());
    base->Draw(1);
  } else {
    angle = 0;
    MarkMoved();
    CBasePositionableObject::vf47();
  }
  angle = turned;
  MarkMoved();
  CCompoundSprite *s = modifiers.GetDisplay(sprite);
  if (s) {
    if (!animatesParts) {
      for (unsigned i = 0; i < s->parts.size(); ++i)
        if (s->parts[i]->kind == 2) StopParts(static_cast<CCompoundSprite *>(s->parts[i]), false);
    }
    s->MoveTo(GetPosition());
    s->SetAngle(angle);
    s->SetColour(colour.r, colour.g, colour.b, 4);
    s->Draw(1);
  }
  if (weaponsOnTop) {
    for (unsigned i = 0; i < weapons.size(); ++i) {
      CWeapon *w = weapons[i]->GetWeapon();
      if (w) w->Draw();
    }
  }
  if (timer) {
    timer->MoveTo(GetPosition());
    timer->Draw(1);
  }
}
PlaceRect CBaseTower::GetPlace() const {
  Vec2 at = GetPosition() - Vec2(GetWidth() * 0.5f, GetHeight() * 0.5f);
  return PlaceRect(at.x, at.y, GetWidth(), GetHeight());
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
    CAircraft *a = (CAircraft *)*i;
    TakeOff(a);
    FlyAround(a, GetPosition());
  }
}
void CBaseTower::CountUpgrade(unsigned path) {
  upgrading = path;
  if (path < 2) ++upgrades[path];
  upgradeBit = UpgradeStateBit(upgrades[0], upgrades[1]);
  upgrading = 0;
  for (size_t i = 0; i < made.size(); ++i) {
    made[i]->CountUpgrade(path);
    UpdateGraphic(systems->towerTypes, made[i], 0);
  }
}
static inline void Rewind(CSpriteTimeline *t) { if (t) t->SetTime(0, false); }
static inline void RewindAll(CSpriteTimeline *t, CCompoundSprite *const &sprite, const bool &animatesParts) {
    t->SetTime(0, false);
    if (animatesParts) {
      for (std::vector<CSprite *>::iterator end = sprite->parts.end(), i = sprite->parts.begin(); i != end; ++i) {
        if ((*i)->kind == 2) {
          CSpriteTimeline *part = static_cast<CCompoundSprite *>(*i)->timeline;
          Rewind(part);
        }
      }
    }
}
void CBaseTower::ResetAnimation() {
  CCompoundSprite *s = modifiers.GetDisplay(sprite);
  if (!s) return;
  CSpriteTimeline *t = s->timeline;
  if (!t) return;
  if (modifiers.HasDisplay(skipsFirstFrame)) {
    const CSpriteTimeline::Frame *f = t->GetFirstFrame();
    t->SetTime(f ? f->end + 0.0f : 0, false);
  } else {
    RewindAll(t, sprite, animatesParts);
  }
}
void CBaseTower::On(CBloonEscapedEvent *event, bool *stop) { OnBloonEscape(event->bloon); }
void CBaseTower::OnBloonEscape(CBloon *bloon) {
  for (size_t i = 0; i < escapeSlots.size(); ++i) {
    CWeapon *w = weapons[escapeSlots[i]]->GetWeapon();
    if (w && w->automatic) {
      w->SetTarget(bloon);
      if (w->state == CWeapon::kReady) {
        w->Fire();
        w->ResetCooldown();
      }
    }
  }
}
void CBaseTower::SendAim(NetSyncList &out) {
  if (!aimChanged) return;
  aimChanged = false;
  out.aims.push_back(NetSyncList::Aim(towerId, GetAim() - GetPosition()));
}
unsigned CBaseTower::NextRandom() { return random(); }
void CBaseTower::Highlight(bool on) {
  if (!sprite) return;
  if (on && !highlighted) sprite->SetScale(scale * highlightScale);
  if (!on && highlighted) sprite->SetScale(scale / highlightScale);
  highlighted = on;
}
void CBaseTower::OnRemoved() {
  for (std::vector<CBaseTower *>::iterator i = made.begin(), end = made.end(); i != end; ++i) (*i)->removed = true;
  made.clear();
}
int CBaseTower::GetPops() const { return popCount; }
