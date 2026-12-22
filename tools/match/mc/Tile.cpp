// Capture rewards and difficulty of a city tile. Names are ours.
// MATCH 0x86d45c _ZNK5CTile14GetCaptureCashEfi
// MATCH 0x86d540 _ZNK5CTile13GetDifficultyEv
// MATCH 0x86d5a4 _ZNK5CTile12GetCaptureXPERKm
// MATCH 0x86d72c _ZNK5CTile18GetTrackDifficultyEv
// MATCH 0x86d794 _ZNK5CTile21GetCaptureBloonstonesEv
// MATCH 0x86d840 _ZNK5CTile21GetCaptureBloontoniumEf
// MATCH 0x86d890 _ZNK5CTile9GetItemIdEv
#include "tile.h"
#include "fixed_formulae.h"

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
