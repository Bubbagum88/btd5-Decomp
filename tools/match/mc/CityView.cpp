// The tiles that the city map shows, and the fog around captured tiles. Names are ours.
// MATCH 0x8f3304 _ZNK15MonkeyCityWorld10TileInViewEv
// MATCH 0x8f33c0 _ZNK15MonkeyCityWorld10MiddleTileEv
// MATCH 0x8f33fc _ZNK15MonkeyCityWorld12TileOnScreenE5CVec2
// MATCH 0x8f3480 _ZNK15MonkeyCityWorld14ScreenPositionEPK5CTile
// MATCH 0x8f34ec _ZNK15MonkeyCityWorld14ScreenPositionERK6CVec2iPK19CBuildingDefinition
// MATCH 0x8f36cc _ZN15MonkeyCityWorld13FadeBuildingsEf
// MATCH 0x8f3820 _ZN15MonkeyCityWorld13FadeResourcesEf
// MATCH 0x8f3974 _ZN15MonkeyCityWorld12RevealAroundERKNSt6__ndk16vectorIiNS0_9allocatorIiEEEE
// MATCH 0x8f3c3c _ZN15MonkeyCityWorld12RevealAroundEPK5CTile
#include "bloon_manager.h"
#include "buildings.h"
#include "sprite.h"

inline CVec2 ScreenMiddle() { return CVec2(GetScreenSize().width, GetScreenSize().height) * 0.5f; }

CTile *MonkeyCityWorld::TileInView() const {
  ViewBounds view = camera->Bounds();
  int left = std::max(0, (int)(view.left / tileSize) - 2);
  int top = std::max(0, (int)(view.top / tileSize) - 2);
  int right = std::min(Width(), (int)(view.right / tileSize) + 2);
  int bottom = std::min((int)Height(), (int)(view.bottom / tileSize) + 2);
  int x = right + left, y = bottom + top;
  return tiles[(short)(x * 0.5f) + (short)(y * 0.5f) * width];
}

CTile *MonkeyCityWorld::MiddleTile() const {
  int y = Height() >> 1, x = (size & 0xffff) >> 1;
  return At(CVec2i(x, y)); }

CTile *MonkeyCityWorld::TileOnScreen(CVec2 screen) const {
  CVec2 at = camera->ToWorld(screen);
  return At(CVec2i((int)(at.x / tileSize), (int)(at.y / tileSize)));
}

CVec2 MonkeyCityWorld::ScreenPosition(const CTile *tile) const {
  CVec2 at;
  if (tile)
    at = camera->ToScreen(tile->GetPosition());
  else
    at = ScreenMiddle();
  return at;
}

CVec2 MonkeyCityWorld::ScreenPosition(const CVec2i &cell, const CBuildingDefinition *def) const {
  CTile *tile = tiles[(short)(cell.x * 0.25f) + (short)(cell.y * 0.25f) * width];
  if (!def) return ScreenPosition(tile);
  CVec2 corner = tile->GetPosition() + CVec2(-32, -32);
  Vec2FromPoint offset(WidePoint(cell.x & 3, cell.y & 3));
  CVec2 inside = offset * (float)objects.cellSize, size = def->footprint * (float)objects.cellSize;
  return camera->ToScreen(corner + inside + size * 0.5f);
}

void MonkeyCityWorld::FadeBuildings(float alpha) {
  for (std::vector<boost::shared_ptr<BuildingObject> >::iterator it = buildingObjects.begin(); it != buildingObjects.end(); ++it) {
    boost::shared_ptr<BuildingObject> object = *it;
    if (object->building->def->category != kBuildingDecorations && object->sprite) ((CSprite *)object->sprite.get())->SetOpacity(alpha, 4);
  }
}

void MonkeyCityWorld::FadeResources(float alpha) {
  for (std::vector<boost::shared_ptr<BuildingObject> >::iterator it = resourceObjects.begin(); it != resourceObjects.end(); ++it) {
    boost::shared_ptr<BuildingObject> object = *it;
    if (object->building->def->category == kBuildingDecorations && object->sprite) ((CSprite *)object->sprite.get())->SetOpacity(alpha, 4);
  }
}

void MonkeyCityWorld::RevealAround(const std::vector<int> &ids) {
  for (std::vector<int>::const_iterator it = ids.begin(); it != ids.end(); ++it) {
    const CTile *from = At(PointOf(*it));
    if (!from) continue;
    int top = from->Position().y - 5u, bottom = from->Position().y + 5u;
    int left = from->Position().x - 5u, right = from->Position().x + 5u;
    for (int y = top; y <= bottom; ++y)
      for (int x = left; x <= right; ++x) {
        CTile *tile = At(CVec2i(x, y));
        if (!tile) continue;
        if (x > left && x < right && y < bottom && y > top && x - 1u < 58 && y - 1u < 50)
          fog->Set(x, y, tile->Chest() == 0 && !tile->HasSpecial() ? 1 : 2);
        tile->flag182 = true;
      }
  }
  for (std::vector<int>::const_iterator it = ids.begin(); it != ids.end(); ++it) {
    const CTile *from = At(PointOf(*it));
    if (!from) continue;
    for (int y = from->Position().y - 1; y <= from->Position().y + 1; ++y)
      for (int x = from->Position().x - 1; x <= from->Position().x + 1; ++x)
        if (x >= 0 && x < 60 && y >= 0 && y < 52) fog->Set(x, y, 2);
  }
  fog->UpdateTexture();
}

void MonkeyCityWorld::RevealAround(const CTile *from) {
  int top = from->Position().y - 5u, bottom = from->Position().y + 5u;
  int left = from->Position().x - 5u, right = from->Position().x + 5u;
  for (int y = top; y <= bottom; ++y)
    for (int x = left; x <= right; ++x) {
      CTile *tile = At(CVec2i(x, y));
      if (!tile) continue;
      if (x > left && x < right && y < bottom && y > top) {
        bool shown = true;
        if (x < from->Position().x - 1 || x > from->Position().x + 1 || y < from->Position().y - 1 || y > from->Position().y + 1)
          shown = tile->HasSpecial() || tile->Chest() != 0;
        int wanted = shown ? 2 : 1, visibility = wanted;
        if (wanted > fog->Visibility(x, y))
          if (x >= 0 && x < 60 && y >= 0 && y < 52) fog->Set(x, y, visibility);
      }
      tile->flag182 = true;
    }
  fog->UpdateTexture();
}
