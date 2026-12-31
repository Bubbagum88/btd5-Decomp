// The wooden borders beside the map on a tablet. CInGameBorders is in the binary, other names are ours.
#pragma once
#include "bloons_screen.h"
#include "game_screen.h"

class CColouredQuad;
class CSprite;

struct SInGameBordersData : public IScreenData {
  CGameScreen *screen;                             // +0x8
};

class CInGameBorders : public CBloonsBaseScreen {
public:
  CInGameBorders(CGameSystemPointers *systems);    // 0x5db2e8
  virtual ~CInGameBorders() {}                     // 0x5db3a0
  virtual void Init(IScreenData *data);            // 0x5db544
  virtual void Uninit();                           // 0x5db954
  virtual void Draw();                             // 0x5db4c8

private:
  bool shown;                                      // +0x188
  CGameScreen *screen;                             // +0x190
  CSprite *left, *right;                           // +0x198, the edges
  CColouredQuad *leftFill, *rightFill;             // +0x1a8, what is beyond them
};
