// The screen of a battle, with only the members that the interface on it needs. src/screen/ has the whole class.
#pragma once
#include "bloons_screen.h"
#include "systems.h"

class CBaseTower;
class CColouredQuad;
class CGameData;
class CGameRules;
class CMap;
class CTextObject;

class CGameScreen : public CBloonsBaseScreen {
public:
  virtual ~CGameScreen();                          // 0x5bd6d4
  enum { SANDBOX = 3 };
  double GetBuildTime();                           // 0x5d3b88, when a tower placed now is ready for both players
  void OnTowerPlaced(CBaseTower *t);               // 0x5cde28
  void Pause(bool menu);                           // 0x5c3ce4
  void Resume();                                   // 0x5c499c
  void OnTowerSold(CBaseTower *t);                 // 0x5cdbc8
  static void SendTowerUpgraded(CGameSystemPointers *systems, CBaseTower *t);  // 0x5d5928, to the other player
  void StartRound(bool wait);                      // 0x5ca25c
  void ToggleFastForward();                        // 0x5c49b8
  bool IsPartnerDone();                            // 0x5d38f0
  FloatRect GetPlayArea(const int &side);          // 0x5c4968

  char pad188[0x340];
  CBloon *boss;                                    // +0x4c8
  char pad4d0[0x74];
  int kind;                                        // +0x544
  char pad548[0x198];
  int side;                                        // +0x6e0, 0 = right
  bool coop;                                       // +0x6e4
  char pad6e5[0xd3];
  float edge;                                      // +0x7b8, width of the border at each side
  int unknown7bc;
  CColouredQuad *otherSide;                        // +0x7c0, blinks when a tower is held over it
  CTextObject *otherSideText;                      // +0x7c8
  char pad7d0[8];
  float speed;                                     // +0x7d8, above 1 = fast forward
  char pad7dc[0x3c];
  CMap *map;                                       // +0x818
  CGameRules *rules;                               // +0x820
  void *unknown828;
  CGameData *data;                                 // +0x830
};
