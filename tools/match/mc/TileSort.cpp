// Sort order for tiles by difficulty. Name is ours.
// MATCH 0x71ca84 _Z21CompareTileDifficultyPK5CTileS1_
#include "tile.h"

bool CompareTileDifficulty(const CTile *a, const CTile *b) { return a->GetDifficulty() < b->GetDifficulty(); }
