// All paths of a track. Only what the towers use, the whole class is with the bloon sources.
#pragma once
#include "path.h"

class CPathManager {
public:
  // The path and the distance on it closest to `to`, at most `most` away.
  bool FindClosest(const Vec2 &to, CPath *&path, float &distance, float most, bool notHidden) const;  // 0x559758
};
