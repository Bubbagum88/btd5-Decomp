// Upgrade levels as bit masks: one bit per pair of path levels. Names are ours.
// MATCH 0x87d350 _Z9UpgradeIdhh
// MATCH 0x87d368 _Z23UpgradeMaskFromMinLevelhh
// MATCH 0x87d480 _Z10HasUpgradejhh
#include "mc_min.h"

// One bit per pair of path levels (0 to 4 each).
int UpgradeId(unsigned char a, unsigned char b) { return 1 << (a * 5 + b); }

unsigned UpgradeMaskFromMinLevel(unsigned char a, unsigned char b) {
  unsigned mask = 0;
  for (unsigned char i = a; i < 5; ++i)
    for (unsigned char j = b; j < 5; ++j) mask |= UpgradeId(i, j);
  return mask;
}

bool HasUpgrade(unsigned mask, unsigned char a, unsigned char b) { return (mask & UpgradeId(a, b)) != 0; }
