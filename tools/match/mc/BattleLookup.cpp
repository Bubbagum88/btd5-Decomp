// Small lookups of the battle setup. Names are ours.
// MATCH 0x71cac0 _ZNK12CCityManager11FindMissionEi
// MATCH 0x7ea1fc _ZN12CCityProfile14StartMVMBattleE9GridPointii
// MATCH 0x8618ac _Z21TerrainTypeFromStringRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE
// SYM 0x15bc120 g_terrainStatics
// MATCH 0x2f5454 _GLOBAL__sub_I_BattleLookup.cpp
#include <boost/system/error_code.hpp>
#include "constants/log_channels.h"
#include "constants/terrain_names.h"
#include "battle_setup.h"

// The statics of the original's file, which the compiler merged into one block. Filled by a static constructor.
struct TerrainStatics {
  char pad0[0x140];
  std::string names[13];  // at 0x15bc260
};
extern TerrainStatics g_terrainStatics;

const SSpecialMissionDefinition *CCityManager::FindMission(int special) const {
  boost::unordered_map<eSpecialTerrainType, SSpecialMissionDefinition>::const_iterator it =
      missions->infos.find((eSpecialTerrainType)special);
  if (it == missions->infos.end()) return 0;
  return &it->second;
}

void CCityProfile::StartMVMBattle(GridPoint tile, int round, int rounds) {
  mvmStarted = true;
  defense.tile.x = tile.x;
  defense.tile.y = tile.y;
  defense.roundReached = round;
  defense.totalRounds = rounds;
}

int TerrainTypeFromString(const std::string &name) {
  for (int i = 0; i < 13; ++i)
    if (g_terrainStatics.names[i] == name) return i;
  return -1;
}
