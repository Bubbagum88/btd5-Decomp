// Turns the generated map into the city's tiles and picks the borders between grounds. Names are ours.
// MATCH 0x86c540 _ZN11TerrainGrid11CreateTilesERKN5boost10shared_ptrI9CTileGridEERKNS1_I12CTileSpritesEERK15TileDefinitions
// MATCH 0x86c888 _ZN11TerrainGrid11SetOverlaysEP5CTileN5boost10shared_ptrI12CTileSpritesEE
#include <boost/shared_ptr.hpp>
#include "city_tiles.h"

bool TerrainGrid::CreateTiles(const boost::shared_ptr<CTileGrid> &grid, const boost::shared_ptr<CTileSprites> &sprites,
                              const TileDefinitions &definitions) {
  CTileGrid *out = grid.get();
  for (unsigned y = 0; y < height; ++y) {
    for (unsigned x = 0; x < width; ++x) {
      const TerrainTile &t = At(x, y);
      CTileSprite *ground = sprites->Ground(t.Ground(), GridPoint(x, y));
      CTileSprite *chest = t.chest ? sprites->chest : 0;
      CTileSprite *top = 0;
      if (t.fixed || t.terrain == kRiverTerrain) {
        int special = t.special;
        if (special == kNoSpecial) top = sprites->Terrain(t.Terrain(), t.picture);
        else top = sprites->Special(special, t.picture);
      }
      unsigned index = out->Width() * y + x;
      float px = out->tileSize * x + out->tileSize * 0.5f, py = out->tileSize * y + out->tileSize * 0.5f;
      if (out->tiles[index]) {
        delete out->tiles[index];
        out->tiles[index] = 0;
      }
      CTile *tile = new CTile(x, y, px, py, (const TileWords &)t, ground, top, chest);
      out->tiles[index] = tile;
      tile->SetTerrain(t.terrain == kNoTerrain ? 0 : definitions.terrain[t.terrain]);
      if (t.special != kNoSpecial) tile->SetSpecial(definitions.special[t.special]);
      SetOverlays(tile, sprites);
    }
  }
  return true;
}

// Sides: 0 and 7 top left, 1 and 2 top right, 3 and 4 bottom right, 5 and 6 bottom left.
void TerrainGrid::SetOverlays(CTile *tile, boost::shared_ptr<CTileSprites> sprites) {
  const int kOutside = 4;  // there is no tile
  unsigned x = tile->position.x, y = tile->position.y;
  int own = tile->Ground();
  int nw = x > 0 && y > 0 ? At(x - 1, y - 1).Ground() : kOutside;
  int n = y > 0 ? At(x, y - 1).Ground() : kOutside;
  int ne = y > 0 && x < width - 1 ? At(x + 1, y - 1).Ground() : kOutside;
  int w = x > 0 ? At(x - 1, y).Ground() : kOutside;
  int e = x < width - 1 ? At(x + 1, y).Ground() : kOutside;
  int sw = x > 0 && y < height - 1 ? At(x - 1, y + 1).Ground() : kOutside;
  int s = y < height - 1 ? At(x, y + 1).Ground() : kOutside;
  int se = y < height - 1 && x < width - 1 ? At(x + 1, y + 1).Ground() : kOutside;

  if (n != own && n != kOutside && n == w) {
    if (nw != own || n > own) tile->SetOverlay(0, sprites->Overlay(n, 0), n);
  } else if (nw != own) {
    tile->SetEdge(0, n);
    tile->SetEdge(7, w);
  }
  if (n != own && n == e && n != kOutside) {
    if (n > own || ne != own) tile->SetOverlay(3, sprites->Overlay(n, 3), n);
  } else if (ne != own) {
    tile->SetEdge(1, n);
    tile->SetEdge(2, e);
  }
  if (w != own && w == s && w != kOutside) {
    if (w > own || sw != own) tile->SetOverlay(2, sprites->Overlay(w, 2), w);
  } else if (sw != own) {
    tile->SetEdge(5, s);
    tile->SetEdge(6, w);
  }
  if (e != own && e == s && e != kOutside) {
    if (e > own || se != own) tile->SetOverlay(1, sprites->Overlay(e, 1), e);
  } else if (se != own) {
    tile->SetEdge(3, e);
    tile->SetEdge(4, s);
  }
}
