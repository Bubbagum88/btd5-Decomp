// What a battle pays and costs (monkey-city/docs/rewards.md). Names are ours.
// MATCH 0x67e860 _Z13RewardForTileRK11GameSystemsPK5CTile
// MATCH 0x67ecdc _ZN10TileRewardC2Ev
// MATCH 0x67f71c _Z15RewardForBattleRK11GameSystemsRK14CAttackContextRK14SAttackResultsRK13ContestedCityi
// MATCH 0x67f5c0 _Z15CashForTileKindRK14TileDefinitionf
// MATCH 0x67ffc0 _ZplR10TileRewardRKS_
// MATCH 0x67ffec _ZN10TileRewardpLERKS_
// MATCH 0x680970 _ZN10TileRewardC2ERKS_
// SYM 0x1572e20 g_battleBloonstones
#include "attack_context.h"
#include "buildings.h"
#include "fixed_formulae.h"
#include "math_helper.h"
#include "profile.h"
#include "tile.h"

extern ObfuscatedUInt g_battleBloonstones;

TileReward RewardForTile(const GameSystems &systems, const CTile *tile) {
  TileReward out;
  CCityProfile &city = systems.profile->CurrentCity();
  float bonus = systems.modifiers->Get("ExtraCaptureReward", "");
  out.xp = tile->GetCaptureXP(city.level.Get());
  out.cash = tile->GetCaptureCash(bonus, 0);
  out.bloontonium = tile->GetCaptureBloontonium(0.f);
  unsigned item = tile->GetItemId();
  if (item && !city.HasItem(item)) out.item = item;
  out.bloonstones = out.item ? 0 : tile->GetCaptureBloonstones();
  return out;
}

static inline unsigned MostPaidRounds(int level) { return Clamp(level * 5 + 15, 0, 300); }

// A won attack pays cash for each round, up to a number of rounds that grows with the city level. The defender of a
// Monkey vs Monkey battle wins or loses honor and gets Bloontonium. Cash that a loser doesn't have damages buildings.
TileReward RewardForBattle(const GameSystems &systems, const CAttackContext &attack, const SAttackResults &results,
                           const ContestedCity &other, int cashPerRound) {
  TileReward out;
  if (!attack.played) return out;
  CCityProfile &city = systems.profile->CurrentCity();
  if (attack.source == kTileBattle) {
    out.bloontonium.Set(CITY_FORMULA::BloontoniumForDefence(results.won, results.rounds, results.allRounds));
    if (!results.won) {
      out.honorLoss.Set(systems.cityManager->HonorFor(other.unknown6c, city.honor.Get(), false));
      out.cashLoss.Set(systems.cityManager->CashLoss());
      if (out.cashLoss.Get() > city.cash.Get()) {
        out.damage.Set(out.cashLoss.Get() - city.cash.Get());
        out.cashLoss.Set(city.cash.Get());
      }
    } else {
      out.honor.Set(systems.cityManager->HonorFor(other.unknown6c, city.honor.Get(), true));
    }
  } else if (results.won) {
    unsigned most = MostPaidRounds(city.level.Get());
    unsigned rounds = Clamp(results.roundsBeaten, 0, most);
    out.cash.Set(CITY_FORMULA::Product(rounds, cashPerRound));
    if (attack.source != kBeaconBattle && attack.source != 4 && results.unknown8 == 0) out.bloonstones.Set(g_battleBloonstones.Get());
  }
  if (results.won && attack.endless2) out.cash += 500;
  return out;
}

// Adds to the first one too.
// The cash for a kind of tile at this difficulty, for the panels that show it.
TileReward CashForTileKind(const TileDefinition &def, float difficulty) {
  TileReward out;
  out.cash = CITY_FORMULA::CaptureCash(def.cash.Get(), def.cashPerDifficulty.Get(), (int)difficulty, 0, def.cashFixed.Get());
  return out;
}

TileReward operator+(TileReward &a, const TileReward &b) {
  a += b;
  return a;
}

TileReward &TileReward::operator+=(const TileReward &o) {
  cash += o.cash.Get();
  xp += o.xp.Get();
  bloonstones += o.bloonstones.Get();
  bloontonium += o.bloontonium.Get();
  honor += o.honor.Get();
  unknown50 += o.unknown50.Get();
  unknown60 += o.unknown60.Get();
  if (item == 0 && o.item != 0) item = o.item;
  honorLoss += o.honorLoss.Get();
  cashLoss += o.cashLoss.Get();
  damage += o.damage.Get();
  return *this;
}

TileReward::TileReward(const TileReward &o)
    : cash(o.cash), xp(o.xp), bloonstones(o.bloonstones), bloontonium(o.bloontonium), honor(o.honor), unknown50(o.unknown50),
      unknown60(o.unknown60), item(o.item), honorLoss(o.honorLoss), cashLoss(o.cashLoss), damage(o.damage) {}
