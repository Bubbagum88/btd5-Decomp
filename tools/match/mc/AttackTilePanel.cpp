// The panel that opens when a tile is attacked: its difficulty, capture tier and the instant win.
// CAttackTileInfoPanel is in the binary, member names are ours.
// MATCH 0x91cd70 _ZNK20CAttackTileInfoPanel14GetCaptureTierEv
// MATCH 0x921e54 _ZNK20CAttackTileInfoPanel13CanSkipBattleEv
// MATCH 0x922c90 _ZNK20CAttackTileInfoPanel13GetDifficultyEv
#include "mvm_tile.h"

namespace CITY_FORMULA {
int CaptureTierOne(const unsigned &level, const float &a, const unsigned &b, const float &c);  // 0x6819c4
int DifficultyForLevel(const unsigned long &level, const bool &extra);  // 0x6822dc
}

class CCityProfile {
public:
  char pad0[0x30];
  ObfuscatedUInt level;           // +0x30
  char pad40[0x2a8];
};
struct CPlayerProfile {
  const CCityProfile &CurrentCity() const { return cities[currentCity]; }
  char pad0[0x1f8];
  CCityProfile *cities;                  // +0x1f8
  char pad200[0x10];
  int currentCity;                // +0x210
};
class CBloonBeacon {
public:
  int GetCaptureTier() const;     // 0x74ef04
};
struct GameSystems {
  char pad0[0x140];
  CMVMManager *mvm;               // +0x140
  char pad148[0x60];
  CPlayerProfile *profile;               // +0x1a8
  char pad1b0[0x80];
  CBloonBeacon *beacon;           // +0x230
};

class CAttackTileInfoPanel {
public:
  int GetDifficulty() const;
  int GetCaptureTier() const;
  bool CanSkipBattle() const;

  char pad0[0xe8];
  GameSystems *systems;           // +0xe8
  char padf0[0x19c];
  int attackSlot;                 // +0x28c, -1 = none
  const CTile *tile;              // +0x290
  char pad298[8];
  bool beacon;                    // +0x2a0
  bool cityAttack;                // +0x2a1, a Bloon attack on the city, which has no tile
};

int CAttackTileInfoPanel::GetCaptureTier() const {
  CAttackData mvm;
  bool isMVM = !cityAttack && systems->mvm->FindTile(GridPoint(tile->Position()), &mvm);
  unsigned level = systems->profile->CurrentCity().level.Get();
  if (isMVM)
    return CITY_FORMULA::CaptureTierOne(level, (float)GetDifficulty(), GetDifficulty(), 1.f);
  if (beacon) return systems->beacon->GetCaptureTier();
  if (tile) return CITY_FORMULA::CaptureTierOne(level, tile->GetDifficulty(), tile->BaseDifficulty(), tile->GetTrackDifficulty());
  return 0;
}

bool CAttackTileInfoPanel::CanSkipBattle() const {
  if (beacon) return false;
  if (attackSlot != -1) return false;
  CAttackData mvm;
  bool isMVM = !cityAttack && systems->mvm->FindTile(GridPoint(tile->Position()), &mvm);
  unsigned level = systems->profile->CurrentCity().level.Get();
  int tier = GetCaptureTier();
  bool special = tile && tile->special;
  if (cityAttack) isMVM = true;
  bool can = false;
  if (!isMVM) {
    can = !(level < 10 || special);
    if (tier >= 2) can = false;
  }
  return can;
}

int CAttackTileInfoPanel::GetDifficulty() const {
  CAttackData mvm;
  if (!cityAttack && systems->mvm->FindTile(GridPoint(tile->Position()), &mvm))
    return CITY_FORMULA::DifficultyForLevel(systems->profile->CurrentCity().level.Get(), mvm.extraStrong);
  if (tile) return (int)tile->GetDifficulty();
  return 0;
}
