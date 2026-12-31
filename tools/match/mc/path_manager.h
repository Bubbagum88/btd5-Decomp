// All paths of a track. The class name is in the binary, method names are ours.
#pragma once
#include "path.h"

class CPathManager {
public:
  // The path and the distance on it closest to `to`, at most `most` away.
  bool FindClosest(const Vec2 &to, float most, CPath *&path, float &distance, bool notHidden) const;  // 0x90c154
};
