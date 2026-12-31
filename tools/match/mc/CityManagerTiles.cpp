// Tiles that the city manager looks at: missions, the tiles around the city, the tile of an incoming attack.
// MATCH 0x715b3c _ZNK12CCityManager17CountMissionTilesE19eSpecialTerrainType
// MATCH 0x7234d4 _ZN5boost9unordered6detail10table_implINS1_3setINSt6__ndk19allocatorIiEEiNS_4hashIiEENS4_8equal_toIiEEEEE12emplace_implIJRKiEEENS4_4pairINS0_15iterator_detail10c_iteratorINS1_8ptr_nodeIiEEEEbEESF_DpOT_
// MATCH 0x71c3e0 _ZNK12CCityManager24GetTileForIncomingAttackEb
// MATCH 0x71e3c8 _ZNK12CCityManager17CountTerrainTilesEi
// MATCH 0x723614 _ZN5boost9unordered6detail5tableINS1_3setINSt6__ndk19allocatorIiEEiNS_4hashIiEENS4_8equal_toIiEEEEE18reserve_for_insertEm
// MATCH 0x71bb4c _ZNK12CCityManager18GetTilesAroundCityEv
// MATCH 0x71c19c _ZNK12CCityManager17GetMapBorderTilesEv
// MATCH 0x72380c _ZN5boost9unordered6detail5tableINS1_3setINSt6__ndk19allocatorIiEEiNS_4hashIiEENS4_8equal_toIiEEEEE14create_bucketsEm
// MATCH 0x723924 _ZN5boost9unordered6detail10table_implINS1_3setINSt6__ndk19allocatorIiEEiNS_4hashIiEENS4_8equal_toIiEEEEE12emplace_implIJiEEENS4_4pairINS0_15iterator_detail10c_iteratorINS1_8ptr_nodeIiEEEEbEERKiDpOT_
// MATCH 0x7243c4 _ZNSt6__ndk17__sort4IRPFbPK5CTileS3_EPPS1_EEjT0_S9_S9_S9_T_
// MATCH 0x723a64 _ZNSt6__ndk16vectorIP5CTileNS_9allocatorIS2_EEE21__push_back_slow_pathIRKS2_EEvOT_
// MATCH 0x723bc8 _ZNSt6__ndk16vectorIP5CTileNS_9allocatorIS2_EEE6assignIPS2_EENS_9enable_ifIXaasr21__is_forward_iteratorIT_EE5valuesr16is_constructibleIS2_NS_15iterator_traitsIS9_E9referenceEEE5valueEvE4typeES9_S9_
// MATCH 0x723d60 _ZNSt6__ndk16__sortIRPFbPK5CTileS3_EPPS1_EEvT0_S9_T_
// MATCH 0x724550 _ZNSt6__ndk118__insertion_sort_3IRPFbPK5CTileS3_EPPS1_EEvT0_S9_T_
// MATCH 0x724698 _ZNSt6__ndk127__insertion_sort_incompleteIRPFbPK5CTileS3_EPPS1_EEbT0_S9_T_
// The name of GetTileForIncomingAttack is in the binary, the other names are ours.
#include <algorithm>
#include <stdlib.h>
#include <boost/unordered_set.hpp>
#include "buildings.h"
#include "logger.h"
#include "mvm_tile.h"

class CBloonBeaconManager {
public:
  CTile *GetBeaconTile() const;  // 0x706790
};

#define LOG(line, text)                                                                        \
  Logger::Get().Log("Game/Managers/CityManager.cpp",                                             \
                    "CTile *const CCityManager::GetTileForIncomingAttack(bool) const", line, text)

int CCityManager::CountMissionTiles(eSpecialTerrainType special) const {
  boost::shared_ptr<MonkeyCityWorld> city = state.lock();
  if (!city) return 0;
  int n = 0;
  for (std::vector<int>::const_iterator it = OwnedTiles().begin(); it != OwnedTiles().end(); ++it) {
    CTile *tile = city->GetTile(CVec2i(*it % city->Width(), *it / city->Width()));
    if (tile && tile->Special() == special) ++n;
  }
  return n;
}

int CCityManager::CountTerrainTiles(int terrain) const {
  boost::shared_ptr<MonkeyCityWorld> city = state.lock();
  if (!city) return 0;
  int n = 0;
  for (std::vector<int>::const_iterator it = OwnedTiles().begin(); it != OwnedTiles().end(); ++it) {
    CTile *tile = city->GetTile(CVec2i(*it % city->Width(), *it / city->Width()));
    if (tile && tile->Terrain() == terrain) ++n;
  }
  return n;
}

// Every tile next to a captured one that isn't captured itself.
const std::vector<CTile *> CCityManager::GetTilesAroundCity() const {
  std::vector<CTile *> out;
  boost::shared_ptr<MonkeyCityWorld> city = state.lock();
  if (!city) return out;
  boost::unordered_set<int> seen;
  for (std::vector<int>::const_iterator it = OwnedTiles().begin(); it != OwnedTiles().end(); ++it) seen.insert(*it);
  for (std::vector<int>::const_iterator it = OwnedTiles().begin(); it != OwnedTiles().end(); ++it) {
    for (int dy = -1; dy < 2; ++dy) {
      for (int dx = -1; dx < 2; ++dx) {
        if (dx == 0 && dy == 0) continue;
        CVec2i p(*it % city->Width() + dx, *it / city->Width() + dy);
        CTile *tile = city->GetTile(p);
        if (tile && !tile->IsEdge()) {
          unsigned id = city->IdOf(p);
          if (seen.find(id) == seen.end()) {
            seen.insert(id);
            out.push_back(tile);
          }
        }
      }
    }
  }
  return out;
}

const std::vector<CTile *> CCityManager::GetMapBorderTiles() const {
  std::vector<CTile *> out;
  boost::shared_ptr<MonkeyCityWorld> city = state.lock();
  if (!city) return out;
  for (int x = 0; x < 60; ++x) {
    for (int y = 0; y < 52; ++y) {
      if (x != 0 && x != 59 && y != 50 && y != 1) continue;
      CTile *tile = city->GetTile(CVec2i(x, y));
      if (tile) out.push_back(tile);
    }
  }
  return out;
}

static bool IsEasier(const CTile *a, const CTile *b) { return a->GetDifficulty() < b->GetDifficulty(); }

// Easiest, or a random one. Plain tiles only: no special terrain, no chest, no attack of a match on it.
CTile *const CCityManager::GetTileForIncomingAttack(bool easiest) const {
  boost::shared_ptr<MonkeyCityWorld> city = state.lock();
  if (!city) {
    LOG(1000, "No world when processing attack!");
    return 0;
  }
  std::vector<CTile *> tiles, attackable;
  bool border = false;
  tiles = GetTilesAroundCity();
  if (tiles.size() == 0) {
    tiles = GetMapBorderTiles();
    border = true;
  }
  for (std::vector<CTile *>::const_iterator it = tiles.begin(); it != tiles.end(); ++it) {
    CTile *tile = *it;
    if (!tile) continue;
    CAttackData match;
    if (systems->mvm->FindTile(CVec2i(tile->Position()), &match)) continue;
    if (tile->Chest() != 0 || tile->HasSpecial() || tile->Terrain() == 5) continue;
    if (!border && !city->HasOwnedNeighbour(*tile)) continue;
    if (systems->cityManager->attack.position == tile->Position()) continue;
    if (systems->beacons->GetBeaconTile() == tile) continue;
    attackable.push_back(tile);
  }
  if (attackable.empty()) {
    LOG(0x422, "No attackable tiles!");
    return 0;
  }
  if (easiest) {
    std::sort(attackable.begin(), attackable.end(), IsEasier);
    return attackable[0];
  }
  int i = rand() % attackable.size();
  return attackable[i];
}
