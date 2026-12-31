// One running building timer. CBuildingTimer is in the binary, the rest is ours.
// MATCH 0x89e234 _ZNK14CBuildingTimer12GetRemainingEv
// MATCH 0x89e330 _ZNK14CBuildingTimer6IsDoneEv
// MATCH 0x89df54 _ZN14CBuildingTimer5ResetEii
#include "buildings.h"

long CBuildingTimer::GetRemaining() const {
  long now = g_clock.Seconds();
  return (long)endTime > now ? endTime - now : 0;
}

void CBuildingTimer::Reset(int elapsed, int length) {
  duration = length;
  endTime = g_clock.Seconds() + (length - elapsed);
}

bool CBuildingTimer::IsDone() const {
  if (building && building->abducted) return false;
  return (long)endTime <= (long)g_clock.Seconds();
}
