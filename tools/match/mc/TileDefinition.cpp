// Track choice of a terrain or special-tile definition. Names are ours.
// MATCH 0x85e018 _ZNK15TileDefinitions8GetTrackERK14TileDefinitionRKf
#include "tile.h"

class TileDefinitions {
public:
  std::string GetTrack(const TileDefinition &def, const float &f) const;
};

std::string TileDefinitions::GetTrack(const TileDefinition &def, const float &f) const {
  std::string track;
  if (!def.tracks.empty()) {
    int count = (int)def.tracks.size();
    int i = f * count;
    i = Clamp<int>(i, 0, count - 1);
    track = def.tracks[i].name;
  }
  return track;
}
