// Names are ours.
// MATCH 0x84386c _ZNK13CRoundSpawner11GetDurationEv
#include "round_spawner.h"

// Time at which the last spawn group ends.
float CRoundSpawner::GetDuration() const {
  if (groups.size() == 0) return 0;
  float end = 0;
  for (size_t i = 0; i < groups.size(); ++i) {
    float e = groups[i]->start + groups[i]->length;
    end = end > e ? end : e;
  }
  return end;
}
