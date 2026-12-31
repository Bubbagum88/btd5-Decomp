// The wooden borders beside the map on a tablet.
// MATCH 0x5dad9c _GLOBAL__sub_I_InGameBorders.cpp
// MATCH 0x5db2e8 _ZN14CInGameBordersC2EP19CGameSystemPointers
// MATCH 0x5db3a0 _ZN14CInGameBordersD2Ev
// MATCH 0x5db430 _ZN14CInGameBordersD0Ev
// MATCH 0x5db4c8 _ZN14CInGameBorders4DrawEv
// MATCH 0x5db544 _ZN14CInGameBorders4InitEP11IScreenData
// MATCH 0x5db954 _ZN14CInGameBorders6UninitEv
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "in_game_borders.h"
#include "coloured_quad.h"
#include "screen.h"
#include "sprite.h"

CInGameBorders::CInGameBorders(CGameSystemPointers *s)
    : CBloonsBaseScreen("InGameBorders", s), shown(false), screen(0), left(0), right(0), leftFill(0), rightFill(0) {}

CInGameBorders::~CInGameBorders() {}

void CInGameBorders::Init(IScreenData *data) {
  CBaseScreen::Init(data);
  screen = static_cast<SInGameBordersData *>(data)->screen;
  float edge = screen->edge;
  shown = CScreen::Instance()->device == 1 && edge != 0;
  if (!shown) return;
  float width = CScreen::Instance()->width;
  std::string name = edge > 40 ? "in_game_edge" : "in_game_edge_wood";
  StartUsingAsset(CAssetBag::TEXTURE, "in_game_edges");
  left = new CSprite(edge, 0, textures->GetSpriteInfoPtr("in_game_edges", name + "_left"), false);
  left->SetAnchors(2, 3);
  right = new CSprite(width - edge, 0, textures->GetSpriteInfoPtr("in_game_edges", name + "_right"), false);
  right->SetAnchors(1, 3);
  leftFill = new CColouredQuad(Vec2(edge, 0), Vec2(100, CScreen::Instance()->height));
  leftFill->SetAnchors(2, 3);
  leftFill->SetRGB(0x87, 0x5a, 0x1f, CColouredQuad::ALL);
  rightFill = new CColouredQuad(Vec2(width - edge, 0), Vec2(100, CScreen::Instance()->height));
  rightFill->SetAnchors(1, 3);
  rightFill->SetRGB(0x87, 0x5a, 0x1f, CColouredQuad::ALL);
}

void CInGameBorders::Uninit() {
  CBaseScreen::Uninit();
  if (left) {
    delete left;
    left = 0;
  }
  if (right) {
    delete right;
    right = 0;
  }
  if (leftFill) {
    delete leftFill;
    leftFill = 0;
  }
  if (rightFill) {
    delete rightFill;
    rightFill = 0;
  }
}

void CInGameBorders::Draw() {
  if (!shown) return;
  if (leftFill) leftFill->Draw(true);
  if (rightFill) rightFill->Draw(true);
  if (left) left->Draw(true);
  if (right) right->Draw(true);
}
