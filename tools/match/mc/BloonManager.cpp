// MATCH 0x706cdc _ZN13CBloonManagerC2Ev
// MATCH 0x707074 _ZN13CBloonManagerD2Ev
// MATCH 0x707394 _ZN13CBloonManagerD0Ev
// MATCH 0x7073b8 _ZN13CBloonManager11MakeEffectsEv
// MATCH 0x707410 _ZN13CBloonManager9FindFirstERK5CVec2f
// MATCH 0x707788 _ZN13CBloonManager8FindLastERK5CVec2f
// MATCH 0x707b18 _ZN13CBloonManager13FindStrongestERK5CVec2f
// MATCH 0x707df0 _ZN13CBloonManager17FindFirstOnScreenEv
// MATCH 0x708000 _ZN13CBloonManager11FindClosestE5CVec2f
// NEAR  0x708278 _ZN13CBloonManager16GetBloonsInRangeE5CVec2fRNSt6__ndk16vectorIP6CBloonNS1_9allocatorIS4_EEEE
// MATCH 0x708584 _Z8GetCellsfRK5CVec2S1_
// MATCH 0x7087fc _Z9IsFurtherRK6CBloonS1_
// MATCH 0x708848 _ZN13CBloonManager21FindStrongestOnScreenEv
// MATCH 0x7089f8 _Z10IsStrongerRK6CBloonS1_
// MATCH 0x708a68 _ZN13CBloonManager3AddEP6CBloon
// MATCH 0x708b40 _ZN13ObjectManagerIP6CBloonE3AddES1_
// MATCH 0x708b88 _ZN13CBloonManager5ClearEv
// MATCH 0x708c00 _ZN13ObjectManagerIP6CBloonE5ClearEv
// MATCH 0x708c74 _ZN13CBloonManager9RemoveAllEv
// MATCH 0x708d48 _ZN13CBloonManager4DrawEj
// MATCH 0x708da0 _ZN13CBloonManager11DrawEffectsEv
// MATCH 0x70a428 _ZN13CBloonManager10ForgetGoneEPP6CBloon
// MATCH 0x70a474 _ZN13CBloonManager7CollideEP11CProjectile
// MATCH 0x70a600 _Z6TryHitP13CBloonManagerP6CBloonP11CProjectileRK5CVec2
// MATCH 0x70b8d8 _ZN13ObjectManagerIP6CBloonE6RemoveES1_
// MATCH 0x70b968 _ZN13ObjectManagerIP6CBloonE4DrawEv
// MATCH 0x70b9a0 _ZN13ObjectManagerIP6CBloonE10SetSystemsEP13BattleSystems
// MATCH 0x70b9b8 _ZN13ObjectManagerIP6CBloonED2Ev
// MATCH 0x70ba84 _ZN13ObjectManagerIP6CBloonED0Ev
// MATCH 0x70bb4c _ZN13ObjectManagerIP6CBloonE6UpdateERKf
// MATCH 0x708da8 _ZN13CBloonManager6PopAllERKfRNSt6__ndk16vectorIP6CBloonNS2_9allocatorIS5_EEEE
// MATCH 0x709024 _ZN13CBloonManager3PopEP6CBloonRNSt6__ndk16vectorIS1_NS2_9allocatorIS1_EEEEb
// MATCH 0x7097cc _ZN13CBloonManager6UpdateERKf
// MATCH 0x709c04 _ZN13CBloonManager6RegrowEP6CBloonRNSt6__ndk16vectorIS1_NS2_9allocatorIS1_EEEE
// MATCH 0x709f64 _ZN13CBloonManager4SortEv
// MATCH 0x70b550 _ZN13CBloonManager10LoadSoundsEv
// MATCH 0x70b7b8 _ZN13CBloonManager9PopWholesEv
// MATCH 0x709548 _ZNSt6__ndk16vectorIP6CBloonNS_9allocatorIS2_EEE6insertINS_11__wrap_iterIPS2_EEEENS_9enable_ifIXaasr21__is_forward_iteratorIT_EE5valuesr16is_constructibleIS2_NS_15iterator_traitsISB_E9referenceEEE5valueES9_E4typeENS7_IPKS2_EESB_SB_
// MATCH 0x70a800 _ZN5boost9intrusive9list_implINS0_8bhtraitsI6CBloonNS0_16list_node_traitsIPvEELNS0_14link_mode_typeE2E18SByDistanceListTagLj1EEEmLb0EvE4sortIPFbRKS3_SD_EEEvT_
// MATCH 0x70aea8 _ZN5boost9intrusive9list_implINS0_8bhtraitsI6CBloonNS0_16list_node_traitsIPvEELNS0_14link_mode_typeE2E18SByStrengthListTagLj1EEEmLb0EvE4sortIPFbRKS3_SD_EEEvT_
// MATCH 0x70b9a8 _ZN18CBloonSpawnedEventD0Ev
// MATCH 0x70b9ac _ZN18CBloonEscapedEventD0Ev
// MATCH 0x70b9b0 _ZN17CBloonPoppedEventD0Ev
// MATCH 0x70b9b4 _ZN19CBloonUpgradedEventD0Ev
#include "weapon_task.h"


bool CirclesTouch(const CVec2 &a, const float &radiusA, const CVec2 &b, const float &radiusB);  // 0xb1ce28
bool RayTouches(const CVec2 &from, const CVec2 &step, const CVec2 &at, const float &radius);     // 0xb1ce58

GridCells GetCells(float radius, const CVec2 &at, const CVec2 &cell) {
  int x0 = Clamp(Floor((at.x - radius) / cell.x) - 1, 0.0f, 23.0f);
  int y0 = Clamp(Floor((at.y - radius) / cell.y) - 1, 0.0f, 15.0f);
  int x1 = Clamp(Floor((at.x + radius) / cell.x) + 1, 0.0f, 23.0f);
  int y1 = Clamp(Floor((at.y + radius) / cell.y) + 1, 0.0f, 15.0f);
  GridCells c = {x0, y0, x1, y1};
  return c;
}

bool IsFurther(const CBloon &a, const CBloon &b) {
  if (a.distance == b.distance) return (unsigned)a.GetRBE() > (unsigned)b.GetRBE();
  return a.distance > b.distance;
}
bool IsStronger(const CBloon &a, const CBloon &b) {
  if (a.GetRBE() == b.GetRBE()) return a.distance > b.distance;
  return (unsigned)a.GetRBE() > (unsigned)b.GetRBE();
}

CBloonManager::CBloonManager() : time(0), filter(0), bossPath(0), effects(0) {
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
  if (!effects) effects = new CBloonEffects(systems->textures, 40);
}

inline bool Near(const CBloon &b, const CVec2 &at, float range) {
  CVec2 d = b.GetPosition() - at;
  float r = b.GetTargetRadius() + range;
  return d.LengthSquared() <= r * r;
}

CBloon *CBloonManager::FindFirst(const CVec2 &at, float range) {
  GridCells c = GetCells(range, at, cell);
  int x1 = c.x1, y1 = c.y1;
  CBloon *best = 0;
  for (int x = c.x0; x <= x1; ++x) {
    for (int y = c.y0; y <= y1; ++y) {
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

CBloon *CBloonManager::FindLast(const CVec2 &at, float range) {
  GridCells c = GetCells(range, at, cell);
  int x1 = c.x1, y1 = c.y1;
  CBloon *best = 0;
  for (int x = c.x0; x <= x1; ++x) {
    for (int y = c.y0; y <= y1; ++y) {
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

CBloon *CBloonManager::FindStrongest(const CVec2 &at, float range) {
  GridCells c = GetCells(range, at, cell);
  int x1 = c.x1, y1 = c.y1;
  CBloon *best = 0;
  for (ByStrength::iterator i = bigByStrength.begin(); i != bigByStrength.end(); ++i) {
    CBloon *b = &*i;
    if (b->IsInPlay() && Near(*b, at, range) && filter->Accepts(b)) {
      best = b;
      break;
    }
  }
  for (int x = c.x0; x <= x1; ++x) {
    for (int y = c.y0; y <= y1; ++y) {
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

CBloon *CBloonManager::FindClosest(const CVec2 at, float range) {
  GridCells c = GetCells(range, at, cell);
  int x1 = c.x1, y1 = c.y1;
  CBloon *best = 0;
  float least = 1e37f;
  for (int x = c.x0; x <= x1; ++x) {
    for (int y = c.y0; y <= y1; ++y) {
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

void CBloonManager::GetBloonsInRange(const CVec2 at, float range, std::vector<CBloon *> &out) {
  GridCells c = GetCells(range, at, cell);
  int x1 = c.x1, y1 = c.y1;
  CBloon *b = 0;
  size_t n = bigByDistance.size();
  for (int x = c.x0; x <= x1; ++x)
    for (int y = c.y0; y <= y1; ++y) n += byDistance[x][y].size();
  out.reserve(n);
  for (int x = c.x0; x <= x1; ++x) {
    for (int y = c.y0; y <= y1; ++y) {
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
  objects.push_back(bloon);
  CPath *p = *(bloon->boss ? &bossPath : &path);
  bloon->MoveTo(p->GetStartPosition());
  bloon->path = p;
  bloon->MoveAlongPath(0, 0);
  systems->events->Send(new CBloonSpawnedEvent(bloon));
}

void CBloonManager::Clear() {
  ObjectManager<CBloon *>::Clear();
  effects->Clear();
}

void CBloonManager::RemoveAll() {
  for (std::vector<CBloon *>::iterator i = objects.begin(); i != objects.end();) {
    CBloon *b = *i;
    systems->events->Send(new CBloonEscapedEvent(b, false));
    if (*i) {
      delete *i;
      *i = 0;
    }
    i = objects.erase(i);
  }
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

void TryHit(CBloonManager *manager, CBloon *bloon, CProjectile *shot, const CVec2 &back) {
  if (shot->hitMode == kHitsOnArrival || !bloon->IsInPlay() || bloon->IsHidden() || bloon->IsUnderBridge()) return;
  if (bloon->Has(kCamo) && !shot->CanTargetCamo()) return;
  if (shot->onlyTarget && shot->target && shot->target->id != bloon->id) return;
  if (bloon->statusFlags & shot->passes) return;
  float radius = shot->GetRadius();
  if (CirclesTouch(shot->GetPosition(), radius, bloon->GetPosition(), bloon->GetRadius()) ||
      RayTouches(shot->GetPosition(), back, bloon->GetPosition(), bloon->GetRadius())) {
    if (shot->hitMode == kHitsMOABsOnce && bloon->WasHitBy(*(const Projectile *)shot)) return;
    shot->Hit(bloon);
    if (bloon->GetTypeFlag() < 0x1000 && shot->hitMode == kHitsMOABsOnce) bloon->hitBy.Add(shot->hitId);
  }
}

void CBloonManager::Collide(CProjectile *shot) {
  if (shot->done || shot->hitMode == kHitsOnArrival) return;
  GridCells c = GetCells(shot->GetRadius(), shot->GetPosition(), cell);
  int x1 = c.x1, y1 = c.y1;
  CVec2 back = shot->GetLast() - shot->GetPosition();
  for (int x = c.x0; x <= x1; ++x) {
    for (int y = c.y0; y <= y1; ++y) {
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
      all = (unsigned)bloon->GetRBE() < damage;
    }
  }
  whole |= all;
  if (!whole) systems->bloonTypes->CreateChildren(bloon, children);
  systems->events->Send(new CBloonPoppedEvent(bloon, children.empty() ? 0 : children[0], whole));
  if (children.size() == 0) return;
  bloon->PopLayer(true);
  float apart = MIN((bloon->GetBottomRight().x - bloon->GetTopLeft().x) * 0.5f, 20.0f);
  unsigned n = children.size();
  float distance = bloon->distance - apart * (n / 2);
  for (std::vector<CBloon *>::iterator i = children.begin(); i != children.end(); ++i) {
    CBloon *b = *i;
    const CPath *path = bloon->path;
    b->distance = distance;
    b->MoveTo(path->GetPosition(distance).position);
    b->path = path;
    b->MoveAlongPath(0, 0);
    b->position = bloon->position;
    b->age = bloon->age;
    if (bloon->GetTypeFlag() >= 0x1000) b->ancestors.Add(bloon->id);
    b->ancestors.Add(bloon->ancestors);
    b->hitBy.Add(bloon->hitBy);
    if (bloon->Has(kMultiLayerDamage) && bloon->health < 0) {
      float left = -bloon->health;
      b->cashWithBonus = (unsigned)bloon->cashWithBonus;
      b->TakeDamage(left, bloon->lastDamageTypes, true);
      if (b->popped) {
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
    if (b->HasReachedEnd()) {
      systems->events->Send(new CBloonEscapedEvent(b, true));
    } else {
      b->Update(dt);
      if (b->popped) {
        effects->AddPop(b->GetPosition());
        std::vector<CBloon *> children;
        Pop(b, children, false);
        PopAll(dt, children);
        for (unsigned j = 0; j < children.size(); ++j)
          if (children[j]->Has(kMultiLayerDamage)) children[j]->RemoveStatus(kMultiLayerDamage);
        added.insert(added.end(), children.begin(), children.end());
        if (b->GetTypeFlag() < 0x1000)
          C_GameSFXManager::Get()->Play(popSound);
        else
          C_GameSFXManager::Get()->Play(moabPopSound);
      } else if (b->regrowType) {
        Regrow(b, added);
      } else {
        ++i;
        continue;
      }
    }
    TakeOut(*i);
    i = objects.erase(i);
  }
  if (added.size()) objects.insert(objects.end(), added.begin(), added.end());
  effects->Update(dt);
  Sort();
}

void CBloonManager::Regrow(CBloon *bloon, std::vector<CBloon *> &out) {
  CBloon *b = systems->bloonTypes->Make(systems->bloonTypes->Name(0, bloon->regrowType) + ".bloon");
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
  if (bloon->GetTypeFlag() >= 0x1000) b->ancestors.Add(bloon->id);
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
  for (unsigned i = 0; i < objects.size(); ++i) {
    CBloon *b = objects[i];
    if (b->GetRadius() > small) {
      bigByDistance.push_back(*b);
      bigByStrength.push_back(*b);
    } else {
      const CVec2 &at = b->GetPosition();
      int x = Clamp(Floor(at.x / cell.x), 0.0f, 23.0f);
      int y = Clamp(Floor(at.y / cell.y), 0.0f, 15.0f);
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
