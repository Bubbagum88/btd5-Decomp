// Fills in the battle for a tile that the player taps on the city map: difficulty, track, what it pays and which towers there are.
// Names are ours.
// MATCH 0xa5bc9c _ZN14CAttackContextaSERKS_
// MATCH 0xa5b3d0 _Z17PrepareTileBattleR10CityScreenPK5CTileb
// MATCH 0x9c2cfc _ZN10TileRewardaSERKS_
#include "battle_setup.h"
#include "mvm_tile.h"
#include "special_events.h"
#include "bloon.h"

namespace CITY_FORMULA {
int DifficultyForLevel(const unsigned long &level, const bool &extra);  // 0x6822dc
int CaptureTier(const unsigned long &level, const float &a, const float &b, const float &c);  // 0x681870
}
struct BattleSetup;
void BuildTowerPool(const CityScreen &screen, BattleSetup &setup);  // 0xa69660
class CBloonBeaconManager {
public:
  CTile *GetBeaconTile() const;     // 0x706790
};
// The battles around the Bloon Beacon.
class CBloonBeacon {
public:
  int GetCaptureTier() const;       // 0x74ef04
  float GetDifficulty() const;      // 0x74f0a8
};
class TileDefinitions {
public:
  std::string GetTrack(const TileDefinition &def, const float &f) const;  // 0x85e018
};
struct TileTerrains : TileDefinitions {
  void *unknown0;
  const TileDefinition *terrains[13];  // +0x8
  const TileDefinition *specials[15];  // +0x70
  const TileDefinition *Terrain(int i) const { return i == -1 ? 0 : terrains[i]; }
  const TileDefinition *Special(int i) const { return i == -1 ? 0 : specials[i]; }
};
extern bool g_specialEventsReady __attribute__((visibility("default")));  // 0x15b6608

CAttackContext *PrepareTileBattle(CityScreen &screen, const CTile *tile, bool contested) {
  CCityManager *m = screen.systems->cityManager;
  m->attack.played = true;
  m->attack.endless2 = contested;
  CAttackData mvm;
  if (screen.systems->mvm->FindTile(GridPoint(tile->Position()), &mvm)) {
    m->attack.source = 1;
  } else {
    m->attack.endless = screen.systems->beacons->GetBeaconTile() == tile;
    if (!g_specialEventsReady) {
      m->attack.battleMode = 1;
    } else {
      CSpecialEvents::SpecialEvent *event = SpecialEventManager::Get()->FindActive(kBossEvent, ServerClock::Get()->Now());
      if (event) {
        BMCSpecialEvents::BossPrefabEvent *boss = dynamic_cast<BMCSpecialEvents::BossPrefabEvent *>(event);
        m->attack.battleMode = screen.systems->bloonTypes->Find(0, boss->boss);
      }
    }
    m->attack.source = 0;
    TileReward reward = RewardForTile(*screen.systems, tile);
    if (contested) reward.xp.Set(0);
    m->attack.SetReward(reward);
  }
  m->attack.unknown108 = 0;
  m->attack.SetPosition(tile->Position());
  m->attack.mvmExtraStrong = false;
  m->attack.mvmRevenge = false;
  if (m->attack.source == 1) {
    int level = screen.systems->profile->CurrentCity().level.Get();
    int difficulty = CITY_FORMULA::DifficultyForLevel(level, mvm.extraStrong);
    m->attack.captureTier = CITY_FORMULA::CaptureTier(level, difficulty, difficulty, 1.f);
    m->attack.mvmExtraStrong = mvm.extraStrong;
    m->attack.mvmRevenge = mvm.isRevenge;
  } else {
    int level = screen.systems->profile->CurrentCity().level.Get();
    m->attack.captureTier = CITY_FORMULA::CaptureTier(level, tile->GetDifficulty(), tile->BaseDifficulty(), tile->GetTrackDifficulty());
  }
  if (contested) {
    CBloonBeacon *beacon = screen.systems->beacon;
    m->attack.unknown110 = true;
    m->attack.captureTier = beacon->GetCaptureTier();
    m->attack.trackDifficulty = beacon->GetDifficulty();
  } else {
    if (tile->BaseDifficulty() == 1 && screen.systems->profile->CurrentCity().level.Get() < 3) m->attack.captureTier = 1;
    m->attack.unknown110 = tile->BaseDifficulty() != 1;
    m->attack.trackDifficulty = tile->GetDifficulty();
  }
  m->attack.unknown104 = false;
  const TileTerrains *all = reinterpret_cast<const TileTerrains *>(screen.systems->terrains);
  const TileDefinition *def;
  if (!tile->HasSpecial()) {
    def = all->Terrain(tile->Terrain());
    if (tile->Terrain() == 0xb || tile->Terrain() == 8) m->attack.unknown104 = true;
  } else {
    def = all->Special(tile->Special());
    if (tile->Special() == 3 || tile->Special() == 0xb) m->attack.unknown104 = true;
  }
  m->attack.SetTrack(reinterpret_cast<const TileTerrains *>(screen.systems->terrains)->GetTrack(*def, tile->TrackPick()));
  m->attack.battlePick = tile->RoundSeed() % 3 + 1;
  m->attack.isSpecial = tile->HasSpecial();
  m->attack.isEasiest = tile->BaseDifficulty() == 1;
  BuildTowerPool(screen, reinterpret_cast<BattleSetup &>(m->attack));
  return &m->attack;
}

// So that the compiler writes CAttackContext's assignment.
void CopyAttack(CAttackContext &to, const CAttackContext &from) { to = from; }
