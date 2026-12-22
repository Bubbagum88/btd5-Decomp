// List of captured tile ids in the city state. Names are ours.
// MATCH 0x715124 _ZNK12CCityManager8OwnsTileEi
// MATCH 0x714f30 _ZN12CCityManager12AddOwnedTileEi
// SYM 0x1cc040 _Znwm
// SYM 0x1ccf00 _ZdlPv
#include <algorithm>
#include "buildings.h"

bool CCityManager::OwnsTile(int id) const {
  return std::find(OwnedTiles().begin(), OwnedTiles().end(), id) != OwnedTiles().end();
}

void CCityManager::AddOwnedTile(int id) { state.lock()->ownedTiles.push_back(id); }
