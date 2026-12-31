// The tower shop of a battle. The CTowerSelectionScreen classes are in the binary, member names are ours.
#pragma once
#include "bloons_screen.h"
#include "systems.h"

class CDynamicScroller;
class CGameScreen;

class CTowerSelectionScreen_Base : public CBloonsBaseScreen {
public:
  CTowerSelectionScreen_Base(const std::string &name, CGameSystemPointers *s);  // 0x5f1898
  virtual ~CTowerSelectionScreen_Base();           // 0x5f18e0
  virtual void vf25() = 0;

  // The buttons of the towers that `file` lists. The name is in the binary.
  void LoadTowerOrder(CGameScreen *game, CDynamicScroller *const list, const std::string &file);  // 0x5f1974
  void UpdatePreferred();                          // 0x5f25a0, the marks of today's preferred monkeys

protected:
  CGameScreen *game;                               // +0x188
  CDynamicScroller *lists[2];                      // +0x190
  void *unknown1a0, *unknown1a8;
};
