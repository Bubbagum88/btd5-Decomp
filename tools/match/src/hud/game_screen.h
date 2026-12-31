// The screen of a battle, with only the members that the interface on it needs. src/screen/ has the whole class.
#pragma once
#include "bloons_screen.h"

class CBaseTower;
class CColouredQuad;
class CGameData;
class CGameRules;
class CMap;
class CTextObject;

class CGameScreen : public CBloonsBaseScreen {
public:
  enum { SANDBOX = 3 };
  double GetBuildTime();                           // 0x5d3b88, when a tower placed now is ready for both players
  void OnTowerPlaced(CBaseTower *t);               // 0x5cde28

  char pad188[0x3bc];
  int kind;                                        // +0x544
  char pad548[0x198];
  int side;                                        // +0x6e0, 0 = right
  bool coop;                                       // +0x6e4
  char pad6e5[0xd3];
  float edge;                                      // +0x7b8, width of the border at each side
  int unknown7bc;
  CColouredQuad *otherSide;                        // +0x7c0, blinks when a tower is held over it
  CTextObject *otherSideText;                      // +0x7c8
  char pad7d0[0x48];
  CMap *map;                                       // +0x818
  CGameRules *rules;                               // +0x820
  void *unknown828;
  CGameData *data;                                 // +0x830
};
