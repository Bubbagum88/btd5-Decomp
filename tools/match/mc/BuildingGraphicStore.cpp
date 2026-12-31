// The pictures of the city's buildings. The class name is in the binary, the other names are ours.
// Get: the two stores of the empty result are one stp in ours.
// NEAR  0x78de4c _ZN21CBuildingGraphicStore3GetERKjjjj
// MATCH 0x78a514 _ZN21CBuildingGraphicStore9WallFrameEi
// MATCH 0x78e65c _ZNK21CBuildingGraphicStore9TurnFrameERK6CVec2i
// MATCH 0x78e574 _ZNK21CBuildingGraphicStore8GetBadgeEi
// MATCH 0x78e62c _ZNK21CBuildingGraphicStore14GetBadgeAnchorEi
#include <cstdlib>
#include "buildings.h"
#include "sprite.h"

boost::shared_ptr<CBasePositionableObject> CBuildingGraphicStore::Get(const tBuildingType &type, unsigned level, unsigned configuration, unsigned variant) {
  boost::unordered_map<tBuildingType, std::vector<std::vector<Variants> > >::iterator it = pictures.find(type);
  if (it != pictures.end() && !it->second.empty()) {
    unsigned below = level - 1;
    if (variant > 4) variant = rand() % 5;
    size_t index = level ? below : 0;
    std::vector<std::vector<Variants> > &levels = it->second;
    if (index < levels.size()) {
      if (configuration < levels[index].size()) {
        boost::shared_ptr<CSprite> picture = levels[index][configuration][variant];
        MarkUsed(picture.get());
        return picture;
      }
      boost::shared_ptr<CSprite> picture = levels[index].back()[variant];
      MarkUsed(picture.get());
      return picture;
    }
    if (configuration < levels.back().size()) {
      boost::shared_ptr<CSprite> picture = levels.back()[configuration][variant];
      MarkUsed(picture.get());
      return picture;
    }
    boost::shared_ptr<CSprite> picture = levels.back().back()[variant];
    MarkUsed(picture.get());
    return picture;
  }
  return boost::shared_ptr<CSprite>();
}

// Which picture of a wall goes with the walls around it (bits of NeighbourTiles).
struct WallPicture {
  int neighbours;
  float frame;
};
extern const WallPicture g_wallPictures[24] __attribute__((visibility("hidden")));   // 0x1558380

unsigned CBuildingGraphicStore::WallFrame(int neighbours) {
  for (int i = 0; i < 24; ++i)
    if (g_wallPictures[i].neighbours == neighbours) return g_wallPictures[i].frame;
  return 0;
}

extern const CVec2i g_turnFrames[8] __attribute__((visibility("hidden")));   // 0x15a67d0

float CBuildingGraphicStore::TurnFrame(const CVec2i &turn) const {
  for (int i = 0; i < 8; ++i)
    if (g_turnFrames[i] == turn) return i;
  return 0;
}

boost::shared_ptr<CCompoundSprite> CBuildingGraphicStore::GetBadge(int which) const {
  if (which < 0 || (unsigned)which >= badges.size()) return boost::shared_ptr<CCompoundSprite>();
  return badges[(unsigned)which];
}

CBasePositionableObject *CBuildingGraphicStore::GetBadgeAnchor(int which) const {
  if (which < 0) return 0;
  if ((unsigned)which < badgeAnchors.size()) return badgeAnchors[(unsigned)which];
  return 0;
}
