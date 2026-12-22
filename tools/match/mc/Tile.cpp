// Capture rewards and difficulty of a city tile. Names are ours.
// MATCH 0x86d34c _ZN5CTileC2EiiffRK9TileWordsP23CBasePositionableObjectS4_S4_
// MATCH 0x86d45c _ZNK5CTile14GetCaptureCashEfi
// MATCH 0x86d540 _ZNK5CTile13GetDifficultyEv
// MATCH 0x86d5a4 _ZNK5CTile12GetCaptureXPERKm
// MATCH 0x86d72c _ZNK5CTile18GetTrackDifficultyEv
// MATCH 0x86d794 _ZNK5CTile21GetCaptureBloonstonesEv
// MATCH 0x86d840 _ZNK5CTile21GetCaptureBloontoniumEf
// MATCH 0x86d890 _ZNK5CTile9GetItemIdEv
// MATCH 0x86d8a4 _ZN5CTile7SetEdgeEji
// MATCH 0x86d8b0 _ZN5CTile10SetOverlayEjP23CBasePositionableObjecti
// MATCH 0x86da1c _ZNK5CTile15GetOverlayOrderEj
// MATCH 0x86da28 _ZN5CTile10SetTerrainEP17TerrainDefinition
// MATCH 0x86da30 _ZN5CTile10SetSpecialEP17SpecialDefinition
// MATCH 0x86da38 _ZN5CTile4DrawEi
// MATCH 0x86db1c _ZN5CTile7DrawTopEv
// MATCH 0x86dba0 _ZN5CTileD2Ev
// MATCH 0x86dc00 _ZN5CTileD0Ev
// MATCH 0x86dc68 _ZNSt6__ndk16__sortIR12OverlayOrderPjEEvT0_S4_T_
// MATCH 0x86e30c _ZNSt6__ndk17__sort4IR12OverlayOrderPjEEjT0_S4_S4_S4_T_
// MATCH 0x86e494 _ZNSt6__ndk118__insertion_sort_3IR12OverlayOrderPjEEvT0_S4_T_
// MATCH 0x86e5c8 _ZNSt6__ndk127__insertion_sort_incompleteIR12OverlayOrderPjEEbT0_S4_T_
#include <algorithm>
#include "tile.h"
#include "fixed_formulae.h"

CTile::CTile(int gridX, int gridY, float x, float y, const TileWords &words_, CTileSprite *ground_,
             CTileSprite *special_, CTileSprite *chest_)
    : ground(ground_), top(special_), chest(chest_), position(gridX, gridY), words(words_), terrain(0),
      special(0), owned(false), flag181(false), flag182(false) {
  SetPosition(x, y);
}

unsigned CTile::GetCaptureCash(float bonus, int tier) const {
  const TileDefinition *def = Def();
  int cash = CITY_FORMULA::CaptureCash(def->cash.Get(), def->cashPerDifficulty.Get(), GetDifficulty(),
                                       tier, def->cashFixed.Get());
  return (float)cash + (float)cash * bonus;
}

float CTile::GetDifficulty() const {
  float level = Level();
  return CITY_FORMULA::SumDifficulty(BaseDifficulty(), ExtraDifficulty(), level);
}

int CTile::GetCaptureXP(const unsigned long &cityLevel) const {
  const TileDefinition *def = Def();
  unsigned tier = CITY_FORMULA::CaptureTier(cityLevel, GetDifficulty(), BaseDifficulty(), GetTrackDifficulty());
  return CITY_FORMULA::CaptureXP(def->xp.Get(), def->xpPerDifficulty.Get(), GetDifficulty(), tier);
}

float CTile::GetTrackDifficulty() const {
  const TileDefinition *def = terrain;
  return def->tracks[(int)(Clamp<float>(TrackPick(), 0.f, 1.f) * def->tracks.size())].difficulty;
}

int CTile::GetCaptureBloonstones() const {
  const TileDefinition *def = Def();
  return CITY_FORMULA::CaptureBloonstones(def->bloonstones.Get(), def->bloonstonesPerDifficulty.Get(), GetDifficulty());
}

int CTile::GetCaptureBloontonium(float bonus) const {
  return CITY_FORMULA::CaptureBloontonium(Def()->bloontonium.Get(), false, bonus, 0);
}

int CTile::GetItemId() const { return Def()->itemId; }

void CTile::SetEdge(unsigned side, int edge) { look.edges[side] = edge; }

struct OverlayOrder {
  OverlayOrder(const TileOverlay *o) : overlays(o) {}
  bool operator()(const unsigned &a, const unsigned &b) const { return overlays[a].order < overlays[b].order; }
  const TileOverlay *overlays;
};

void CTile::SetOverlay(unsigned slot, CTileSprite *sprite, int order) {
  look.overlays[slot].sprite = sprite;
  look.overlays[slot].order = order;
  look.drawOrder.clear();
  for (unsigned i = 0; i < 4; ++i)
    if (look.overlays[i].sprite) look.drawOrder.push_back(i);
  std::sort(look.drawOrder.begin(), look.drawOrder.end(), OverlayOrder(look.overlays));
}

int CTile::GetOverlayOrder(unsigned slot) const { return look.overlays[slot].order; }
void CTile::SetTerrain(TerrainDefinition *def) { terrain = def; }
void CTile::SetSpecial(SpecialDefinition *def) { special = def; }

void CTile::Draw(int pass) {
  UpdateMatrix(0);
  ground->UseMatrixOf(this);
  ground->Draw(1);
  for (unsigned i = 0; i < look.drawOrder.size(); ++i) {
    TileOverlay &overlay = look.overlays[look.drawOrder[i]];
    overlay.sprite->UseMatrixOf(this);
    overlay.sprite->Draw(1);
  }
  if (words.bits.terrain == kRiverTerrain) {
    top->UseMatrixOf(this);
    top->Draw(1);
  }
}

// Drawn over all tiles: the special building, then the chest while the tile isn't captured.
void CTile::DrawTop() {
  if (top && words.bits.terrain != kRiverTerrain) {
    top->UseMatrixOf(this);
    top->Draw(1);
  }
  if (chest && !owned) {
    chest->UseMatrixOf(this);
    chest->Draw(1);
  }
}

CTile::~CTile() {}
