// MATCH 0x3fe970 _GLOBAL__sub_I_BloonManager.cpp
// MATCH 0x3ff4f8 _ZN13CBloonManagerC2Ev
// MATCH 0x3ff74c _ZN13CBloonManagerD2Ev
// MATCH 0x3ff998 _ZN13CBloonManagerD0Ev
// MATCH 0x3ff9b0 _ZN13CBloonManager11MakeEffectsEv
// MATCH 0x3ff9fc _ZN13CBloonManager9FindFirstERK4Vec2f
// MATCH 0x3ffe5c _ZN13CBloonManager8FindLastERK4Vec2f
// MATCH 0x4002d0 _ZN13CBloonManager13FindStrongestERK4Vec2f
// MATCH 0x40069c _ZN13CBloonManager17FindFirstOnScreenEv
// MATCH 0x4008a4 _ZN13CBloonManager11FindClosestE4Vec2f
// NEAR  0x400bf4 _ZN13CBloonManager16GetBloonsInRangeE4Vec2fRNSt6__ndk16vectorIP6CBloonNS1_9allocatorIS4_EEEE
// MATCH 0x401164 _Z9IsFurtherRK6CBloonS1_
// MATCH 0x4011b4 _ZN13CBloonManager21FindStrongestOnScreenEv
// MATCH 0x401340 _Z10IsStrongerRK6CBloonS1_
// MATCH 0x4013ac _ZN13CBloonManager3AddEP6CBloon
// MATCH 0x40143c _ZN13ObjectManagerIP6CBloonE3AddES1_
// MATCH 0x40154c _ZN13CBloonManager11AddReversedEP6CBloon
// MATCH 0x4015c0 _ZN13CBloonManager5ClearEv
// MATCH 0x401630 _ZN13ObjectManagerIP6CBloonE5ClearEv
// MATCH 0x401698 _ZN13CBloonManager4DrawEj
// MATCH 0x4016ec _ZN13CBloonManager11DrawEffectsEv
// MATCH 0x4016f4 _ZN13CBloonManager6PopAllERKfRNSt6__ndk16vectorIP6CBloonNS2_9allocatorIS5_EEEE
// MATCH 0x401858 _ZN13CBloonManager3PopEP6CBloonRNSt6__ndk16vectorIS1_NS2_9allocatorIS1_EEEEb
// MATCH 0x401d3c _ZNSt6__ndk16vectorIP6CBloonNS_9allocatorIS2_EEE6insertINS_11__wrap_iterIPS2_EEEENS_9enable_ifIXaasr27__is_cpp17_forward_iteratorIT_EE5valuesr16is_constructibleIS2_NS_15iterator_traitsISB_E9referenceEEE5valueES9_E4typeENS7_IPKS2_EESB_SB_
// MATCH 0x402120 _ZN13CBloonManager7TakeOutEP6CBloon
// MATCH 0x402278 _ZN13CBloonManager6UpdateERKf
// MATCH 0x402560 _ZN13CBloonManager6RegrowEP6CBloonRNSt6__ndk16vectorIS1_NS2_9allocatorIS1_EEEE
// MATCH 0x402aac _ZN13CBloonManager4SortEv
// MATCH 0x402fb0 _ZN13CBloonManager7CollideEP11CProjectile
// MATCH 0x403268 _Z6TryHitP13CBloonManagerP6CBloonP11CProjectileRK4Vec2
// MATCH 0x403450 _ZN13CBloonManager10ForgetGoneEPP6CBloon
// MATCH 0x403494 _ZN5boost9intrusive9list_implINS0_8bhtraitsI6CBloonNS0_16list_node_traitsIPvEELNS0_14link_mode_typeE2E18SByDistanceListTagLj1EEEmLb0EvE4sortIPFbRKS3_SD_EEEvT_
// MATCH 0x403da8 _ZN5boost9intrusive9list_implINS0_8bhtraitsI6CBloonNS0_16list_node_traitsIPvEELNS0_14link_mode_typeE2E18SByStrengthListTagLj1EEEmLb0EvE4sortIPFbRKS3_SD_EEEvT_
// MATCH 0x4046bc _ZN13CBloonManager10LoadSoundsEv
// MATCH 0x4048e4 _ZN13CBloonManager9PopWholesEv
// MATCH 0x4049ac _ZN13ObjectManagerIP6CBloonE6RemoveES1_
// MATCH 0x404a1c _ZN13ObjectManagerIP6CBloonE4DrawEv
// MATCH 0x404a54 _ZN13ObjectManagerIP6CBloonE10SetSystemsEP19CGameSystemPointers
// MATCH 0x404a5c _ZN18CBloonSpawnedEventD0Ev
// MATCH 0x404a60 _ZN18CBloonEscapedEventD0Ev
// MATCH 0x404a64 _ZN17CBloonPoppedEventD0Ev
// MATCH 0x404a68 _ZN19CBloonUpgradedEventD0Ev
// MATCH 0x404a6c _ZN13ObjectManagerIP6CBloonED2Ev
// MATCH 0x404aec _ZN13ObjectManagerIP6CBloonED0Ev
// MATCH 0x404b6c _ZN13ObjectManagerIP6CBloonE6UpdateERKf
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../constants/sound_names.h"
#include "bloon_manager.h"
#include "bloon_factory.h"
#include "events.h"
#include "math_helper.h"
#include "projectile.h"
#include "status_effect.h"


bool CirclesTouch(const Vec2 &a, const float &radiusA, const Vec2 &b, const float &radiusB);  // 0xb1ce28
bool RayTouches(const Vec2 &from, const Vec2 &step, const Vec2 &at, const float &radius);     // 0xb1ce58

// The cells from `radius` before `at` to `radius` after it, and one more on each side.
#define GET_CELLS(Int, atX, atY, radius)                                             \
  Int x0 = (int)Clamp<double>(Floor((atX - radius) / cell.x) - 1, 0.0, kColumns - 1.0); \
  Int y0 = (int)Clamp<double>(Floor((atY - radius) / cell.y) - 1, 0.0, kRows - 1.0);    \
  Int x1 = (int)Clamp<double>(Floor((atX + radius) / cell.x) + 1, 0.0, kColumns - 1.0); \
  Int y1 = (int)Clamp<double>(Floor((atY + radius) / cell.y) + 1, 0.0, kRows - 1.0)

bool IsFurther(const CBloon &a, const CBloon &b) {
  if (a.distance == b.distance) return (unsigned)a.GetRBE() > (unsigned)b.GetRBE();
  return a.distance > b.distance;
}
bool IsStronger(const CBloon &a, const CBloon &b) {
  if (a.GetRBE() == b.GetRBE()) return a.distance > b.distance;
  return (unsigned)a.GetRBE() > (unsigned)b.GetRBE();
}

CBloonManager::CBloonManager() : time(0), filter(0), reversedPath(0), bossPath(0), effects(0) {
  filter = &noFilter;
  hashing = new CSpatialHashing(1);
}

CBloonManager::~CBloonManager() {
  if (hashing) {
    delete hashing;
    hashing = 0;
  }
  if (effects) {
    delete effects;
    effects = 0;
  }
  for (std::vector<CBloon *>::iterator i = gone.begin(); i != gone.end();) {
    CBloon *b = *i;
    i = gone.erase(i);
    if (b) delete b;
  }
}

void CBloonManager::MakeEffects() {
  effects = new CBloonEffects(systems->textures, 40);
}

inline bool Near(const CBloon &b, const Vec2 &at, float range) {
  Vec2 d = b.GetPosition() - at;
  float r = b.GetTargetRadius() + range;
  return d.LengthSquared() <= r * r;
}

CBloon *CBloonManager::FindFirst(const Vec2 &at, float range) {
  GET_CELLS(unsigned, at.x, at.y, range);
  CBloon *best = 0;
  for (unsigned x = x0; x <= x1; ++x) {
    for (unsigned y = y0; y <= y1; ++y) {
      ByDistance &l = byDistance[x][y];
      for (ByDistance::iterator i = l.begin(); i != l.end(); ++i) {
        CBloon *b = &*i;
        if ((!best || IsFurther(*b, *best)) && b->IsInPlay() && Near(*b, at, range) && filter->Accepts(b)) {
          best = b;
          break;
        }
      }
    }
  }
  for (ByDistance::iterator i = bigByDistance.begin(); i != bigByDistance.end(); ++i) {
    CBloon *b = &*i;
    if ((!best || IsFurther(*b, *best)) && b->IsInPlay() && Near(*b, at, range) && filter->Accepts(b)) {
      best = b;
      break;
    }
  }
  return best;
}

CBloon *CBloonManager::FindLast(const Vec2 &at, float range) {
  GET_CELLS(unsigned, at.x, at.y, range);
  CBloon *best = 0;
  for (unsigned x = x0; x <= x1; ++x) {
    for (unsigned y = y0; y <= y1; ++y) {
      ByDistance &l = byDistance[x][y];
      for (ByDistance::reverse_iterator i = l.rbegin(), e = l.rend(); i != e; ++i) {
        CBloon *b = &*i;
        if ((!best || !IsFurther(*b, *best)) && b->IsInPlay() && Near(*b, at, range) && filter->Accepts(b)) {
          best = b;
          break;
        }
      }
    }
  }
  for (ByDistance::reverse_iterator i = bigByDistance.rbegin(), e = bigByDistance.rend(); i != e; ++i) {
    CBloon *b = &*i;
    if ((!best || !IsFurther(*b, *best)) && b->IsInPlay() && Near(*b, at, range) && filter->Accepts(b)) {
      best = b;
      break;
    }
  }
  return best;
}

CBloon *CBloonManager::FindStrongest(const Vec2 &at, float range) {
  GET_CELLS(unsigned, at.x, at.y, range);
  CBloon *best = 0;
  for (ByStrength::iterator i = bigByStrength.begin(); i != bigByStrength.end(); ++i) {
    CBloon *b = &*i;
    if (b->IsInPlay() && Near(*b, at, range) && filter->Accepts(b)) {
      best = b;
      break;
    }
  }
  for (unsigned x = x0; x <= x1; ++x) {
    for (unsigned y = y0; y <= y1; ++y) {
      ByStrength &l = byStrength[x][y];
      for (ByStrength::iterator i = l.begin(); i != l.end(); ++i) {
        CBloon *b = &*i;
        if ((!best || IsStronger(*b, *best)) && b->IsInPlay() && Near(*b, at, range) && filter->Accepts(b)) {
          best = b;
          break;
        }
      }
    }
  }
  return best;
}

CBloon *CBloonManager::FindFirstOnScreen() {
  CBloon *best = 0;
  for (int x = 0; x < 24; ++x) {
    for (int y = 0; y < 16; ++y) {
      ByDistance &l = byDistance[x][y];
      for (ByDistance::iterator i = l.begin(); i != l.end(); ++i) {
        CBloon *b = &*i;
        if ((!best || IsFurther(*b, *best)) && b->IsInPlay() && filter->Accepts(b)) {
          best = b;
          break;
        }
      }
    }
  }
  for (ByDistance::iterator i = bigByDistance.begin(); i != bigByDistance.end(); ++i) {
    CBloon *b = &*i;
    if ((!best || IsFurther(*b, *best)) && b->IsInPlay() && filter->Accepts(b)) {
      best = b;
      break;
    }
  }
  return best;
}

// Goes by how far they are between cells, unlike FindStrongest.
CBloon *CBloonManager::FindStrongestOnScreen() {
  CBloon *best = 0;
  for (ByStrength::iterator i = bigByStrength.begin(); i != bigByStrength.end(); ++i) {
    CBloon *b = &*i;
    if (b->IsInPlay() && filter->Accepts(b)) {
      best = b;
      break;
    }
  }
  for (int x = 0; x < 24; ++x) {
    for (int y = 0; y < 16; ++y) {
      ByStrength &l = byStrength[x][y];
      for (ByStrength::iterator i = l.begin(); i != l.end(); ++i) {
        CBloon *b = &*i;
        if ((!best || IsFurther(*b, *best)) && b->IsInPlay() && filter->Accepts(b)) {
          best = b;
          break;
        }
      }
    }
  }
  return best;
}

CBloon *CBloonManager::FindClosest(const Vec2 at, float range) {
  GET_CELLS(int, at.x, at.y, range);
  CBloon *best = 0;
  float least = 1e37f;
  for (int x = x0; x <= x1; ++x) {
    for (int y = y0; y <= y1; ++y) {
      ByDistance &l = byDistance[x][y];
      for (ByDistance::iterator i = l.begin(); i != l.end(); ++i) {
        CBloon *b = &*i;
        if (b->IsInPlay() && Near(*b, at, range) && filter->Accepts(b)) {
          float d = (b->GetPosition() - at).LengthSquared();
          if (d <= least) {
            least = d;
            best = &*i;
          }
        }
      }
    }
  }
  for (ByDistance::iterator i = bigByDistance.begin(); i != bigByDistance.end(); ++i)
    {
        CBloon *b = &*i;
        if (b->IsInPlay() && Near(*b, at, range) && filter->Accepts(b)) {
          float d = (b->GetPosition() - at).LengthSquared();
          if (d <= least) {
            least = d;
            best = &*i;
          }
        }
      }
  return best;
}

void CBloonManager::GetBloonsInRange(const Vec2 at, float range, std::vector<CBloon *> &out) {
  GET_CELLS(int, at.x, at.y, range);
  CBloon *b = 0;
  unsigned n = bigByDistance.size();
  for (int x = x0; x <= x1; ++x)
    for (int y = y0; y <= y1; ++y) n += byDistance[x][y].size();
  out.reserve(n);
  for (int x = x0; x <= x1; ++x) {
    for (int y = y0; y <= y1; ++y) {
      ByDistance &l = byDistance[x][y];
      for (ByDistance::iterator i = l.begin(); i != l.end(); ++i) {
        b = &*i;
        if (b->IsInPlay() && Near(*b, at, range) && filter->Accepts(b)) out.push_back(b);
      }
    }
  }
  for (ByDistance::iterator i = bigByDistance.begin(); i != bigByDistance.end(); ++i) {
    b = &*i;
    if (b->IsInPlay() && Near(*b, at, range) && filter->Accepts(b)) out.push_back(b);
  }
}

void CBloonManager::Add(CBloon *bloon) {
  ObjectManager<CBloon *>::Add(bloon);
  CPath *p = *(bloon->boss ? &bossPath : &path);
  bloon->MoveTo(p->GetStartPosition());
  bloon->path = p;
  bloon->MoveAlongPath(0, 0);
  systems->events->Send(new CBloonSpawnedEvent(bloon));
}

void CBloonManager::AddReversed(CBloon *bloon) {
  ObjectManager<CBloon *>::Add(bloon);
  bloon->MoveTo(reversedPath->GetStartPosition());
  bloon->path = reversedPath;
  bloon->MoveAlongPath(0, 0);
  systems->events->Send(new CBloonSpawnedEvent(bloon));
}

void CBloonManager::Clear() {
  ObjectManager<CBloon *>::Clear();
  effects->Clear();
}

void CBloonManager::Draw(unsigned layers) {
  for (std::vector<CBloon *>::iterator i = objects.begin(); i != objects.end(); ++i)
    if ((*i)->layer & layers) (*i)->Draw();
}

void CBloonManager::DrawEffects() { effects->Draw(); }

void CBloonManager::ForgetGone(CBloon **bloon) {
  if (!bloon) return;
  CBloon *b = *bloon;
  if (b && (b->popped || b->HasReachedEnd() || b->regrowType)) *bloon = 0;
}

void TryHit(CBloonManager *manager, CBloon *bloon, CProjectile *shot, const Vec2 &back) {
  if (shot->hitMode == kHitsOnArrival || !bloon->IsInPlay() || bloon->IsHidden()) return;
  if (bloon->Has(kCamo) && !shot->CanTargetCamo()) return;
  if (shot->onlyTarget && shot->target && shot->target->id != bloon->id) return;
  if (bloon->statusFlags & shot->passes) return;
  if (CirclesTouch(shot->GetPosition(), shot->GetRadius(), bloon->GetPosition(), bloon->GetRadius()) ||
      RayTouches(shot->GetPosition(), back, bloon->GetPosition(), bloon->GetRadius())) {
    if (shot->hitMode == kHitsMOABsOnce && bloon->WasHitBy(*(const Projectile *)shot)) return;
    shot->Hit(bloon);
    if (bloon->GetTypeFlag() < 0x2000 && shot->hitMode == kHitsMOABsOnce) bloon->hitBy.Add(shot->hitId);
  }
}

void CBloonManager::Collide(CProjectile *shot) {
  if (shot->done) return;
  GET_CELLS(int, shot->GetX(), shot->GetY(), shot->GetRadius());
  Vec2 back = shot->GetLast() - shot->GetPosition();
  for (int x = x0; x <= x1; ++x) {
    for (int y = y0; y <= y1; ++y) {
      ByDistance &l = byDistance[x][y];
      for (ByDistance::iterator i = l.begin(); i != l.end(); ++i) {
        if (shot->done || shot->pierce == 0) return;
        TryHit(this, &*i, shot, back);
      }
    }
  }
  for (ByDistance::iterator i = bigByDistance.begin(); i != bigByDistance.end(); ++i) {
    if (shot->done || shot->pierce == 0) return;
    TryHit(this, &*i, shot, back);
  }
}

#define MIN(a, b) ((a) < (b) ? (a) : (b))

// `children` gets what comes out, unless the damage was enough for all layers, or with `whole`.
void CBloonManager::Pop(CBloon *bloon, std::vector<CBloon *> &children, bool whole) {
  bool all = false;
  if (bloon->Has(kMultiLayerDamage)) {
    const CMultiLayerDamageEffect *e =
        static_cast<CMultiLayerDamageEffect *>(bloon->statuses.find(kMultiLayerDamage)->second);
    if (e->killsAll) {
      float damage = -bloon->health;
      all = damage > (unsigned)bloon->GetRBE();
    }
  }
  whole = whole || all;
  if (!whole) systems->bloonTypes->CreateChildren(bloon, children);
  systems->events->Send(new CBloonPoppedEvent(bloon, children.empty() ? 0 : children[0], whole));
  if (children.size() == 0) return;
  bloon->PopLayer(true);
  float apart = MIN((bloon->GetBottomRight().x - bloon->GetTopLeft().x) * 0.5f, 20.0f);
  unsigned half = children.size() / 2;
  float distance = bloon->distance - apart * half;
  for (std::vector<CBloon *>::iterator i = children.begin(); i != children.end(); ++i) {
    CBloon *b = *i;
    const CPath *path = bloon->path;
    b->distance = distance;
    b->MoveTo(path->GetPosition(distance).position);
    b->path = path;
    b->MoveAlongPath(0, 0);
    b->position = bloon->position;
    b->age = bloon->age;
    if (bloon->GetTypeFlag() >= 0x2000) b->ancestors.Add(bloon->id);
    b->ancestors.Add(bloon->ancestors);
    b->hitBy.Add(bloon->hitBy);
    if (bloon->Has(kMultiLayerDamage) && bloon->health < 0) {
      float left = -bloon->health;
      b->cashWithBonus = (unsigned)bloon->cashWithBonus;
      b->TakeDamage(left, bloon->lastDamageTypes, false);
      if (b->popped) {
        b->SetUnknown(bloon->unknown2e8, bloon->unknown2f0);
        std::map<unsigned, CStatusEffect *>::iterator e = bloon->statuses.find(kMultiLayerDamage);
        if (e != bloon->statuses.end() && e->second) e->second->AddPops(1);
      }
    }
    distance += apart;
    for (std::map<unsigned, CStatusEffect *>::iterator e = bloon->statuses.begin(); e != bloon->statuses.end(); ++e) {
      CStatusEffect *copy = e->second->Clone();
      if (e->first == kRegen && i == children.begin())
        static_cast<CRegenStatusEffect *>(copy)->time = static_cast<CRegenStatusEffect *>(e->second)->time;
      b->ApplyStatus(copy, false);
    }
  }
}

// Pops those that are popped already on the way out, and what comes out of them.
bool CBloonManager::PopAll(const float &dt, std::vector<CBloon *> &bloons) {
  std::vector<CBloon *> out;
  for (std::vector<CBloon *>::iterator i = bloons.begin(); i != bloons.end();) {
    CBloon *b = *i;
    if (b->popped) {
      std::vector<CBloon *> children;
      Pop(b, children, false);
      out.insert(out.end(), children.begin(), children.end());
      TakeOut(*i);
      i = bloons.erase(i);
    } else {
      ++i;
    }
  }
  if (out.size()) {
    PopAll(dt, out);
    bloons.insert(bloons.end(), out.begin(), out.end());
  }
  return false;
}

void CBloonManager::Update(const float &dt) {
  time = dt;
  std::vector<CBloon *> added;
  for (std::vector<CBloon *>::iterator i = gone.begin(); i != gone.end();) {
    CBloon *b = *i;
    i = gone.erase(i);
    if (b) delete b;
  }
  for (std::vector<CBloon *>::iterator i = objects.begin(); i != objects.end();) {
    CBloon *b = *i;
    bool gone_ = true;
    if (b->HasReachedEnd()) {
      systems->events->Send(new CBloonEscapedEvent(b));
    } else {
      b->Update(dt);
      if (b->popped) {
        effects->AddPop(b->GetPosition());
        std::vector<CBloon *> children;
        Pop(b, children, false);
        PopAll(dt, children);
        unsigned n = children.size();
        for (unsigned j = 0; j < n; ++j)
          if (children[j]->Has(kMultiLayerDamage)) children[j]->RemoveStatus(kMultiLayerDamage);
        added.insert(added.end(), children.begin(), children.end());
        if (b->GetTypeFlag() < 0x2000)
          C_GameSFXManager::Get()->Play(popSound);
        else
          C_GameSFXManager::Get()->Play(moabPopSound);
      } else if (b->regrowType) {
        Regrow(b, added);
      } else {
        gone_ = false;
      }
    }
    if (gone_) {
      TakeOut(*i);
      i = objects.erase(i);
    } else {
      ++i;
    }
  }
  if (added.size()) objects.insert(objects.end(), added.begin(), added.end());
  effects->Update(dt);
  Sort();
}

void CBloonManager::Regrow(CBloon *bloon, std::vector<CBloon *> &out) {
  CBloon *b = systems->bloonTypes->Make(systems->bloonTypes->Name(0, bloon->regrowType) + ".bloon", 0);
  systems->events->Send(new CBloonUpgradedEvent(bloon, b));
  if (!b) return;
  bloon->PopLayer(true);
  float distance = bloon->distance;
  const CPath *path = bloon->path;
  b->distance = distance;
  b->MoveTo(path->GetPosition(distance).position);
  b->path = path;
  b->MoveAlongPath(0, 0);
  b->regrowType = 0;
  b->position = bloon->position;
  b->lastDamageTypes = bloon->lastDamageTypes;
  if (bloon->GetTypeFlag() >= 0x2000) b->ancestors.Add(bloon->id);
    b->ancestors.Add(bloon->ancestors);
    b->hitBy.Add(bloon->hitBy);
  for (std::map<unsigned, CStatusEffect *>::iterator e = bloon->statuses.begin(); e != bloon->statuses.end(); ++e)
    b->ApplyStatus(e->second->Clone(), false);
  out.push_back(b);
}

void CBloonManager::Sort() {
  cell.x = GetScreenSize().width / 24;
  cell.y = GetScreenSize().height / 16;
  float small = MIN(cell.x, cell.y);
  for (int x = 0; x < 24; ++x) {
    for (int y = 0; y < 16; ++y) {
      byDistance[x][y].clear();
      byStrength[x][y].clear();
    }
  }
  bigByDistance.clear();
  bigByStrength.clear();
  for (unsigned i = 0, n = objects.size(); i < n; ++i) {
    CBloon *b = objects[i];
    if (b->GetRadius() > small) {
      bigByDistance.push_back(*b);
      bigByStrength.push_back(*b);
    } else {
      int x = Clamp<double>(Floor(b->GetX() / cell.x), 0.0, kColumns - 1.0);
      int y = Clamp<double>(Floor(b->GetY() / cell.y), 0.0, kRows - 1.0);
      byDistance[x][y].push_back(*b);
      byStrength[x][y].push_back(*b);
    }
  }
  for (int x = 0; x < 24; ++x) {
    for (int y = 0; y < 16; ++y) {
      byDistance[x][y].sort(IsFurther);
      byStrength[x][y].sort(IsStronger);
    }
  }
  bigByDistance.sort(IsFurther);
  bigByStrength.sort(IsStronger);
}

void CBloonManager::LoadSounds() {
  popSound = C_GameSFXManager::Get()->Find("POPS");
  frozenHitSound = C_GameSFXManager::Get()->Find("FROZEN_HIT");
  ceramicHitSound = C_GameSFXManager::Get()->Find("CERAMIC_HIT");
  metalHitSound = C_GameSFXManager::Get()->Find("METAL_HIT");
  moabHitSound = C_GameSFXManager::Get()->Find("MOAB_HIT");
  moabPopSound = C_GameSFXManager::Get()->Find("MOAB_DESTROY");
}

void CBloonManager::PopWholes() {
  for (std::vector<CBloon *>::iterator i = objects.begin(); i != objects.end(); ++i) {
    std::vector<CBloon *> children;
    effects->AddPop((*i)->GetPosition());
    Pop(*i, children, true);
  }
  objects.clear();
}
