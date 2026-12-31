// The panel of the picked tower. CTowerUpgradeScreen is in the binary, member names are ours.
#pragma once
#include "bloons_screen.h"
#include "systems.h"

class CCompoundSprite;
class CGameScreen;

class CTowerUpgradeScreen : public CBloonsBaseScreen {
public:
  CTowerUpgradeScreen(const std::string &name, CGameSystemPointers *systems);  // 0x5f76f0
  virtual ~CTowerUpgradeScreen();             // 0x5f7738
  virtual void Init(IScreenData *data);            // 0x5f7860
  virtual void Uninit();                           // 0x5f79e4

  void UpdateReticule();                           // 0x5f7a14, shows where a mortar aims

protected:
  CBaseTower *tower;                               // +0x188, the picked one
  CGameScreen *screen;                             // +0x190, a guess
  CCompoundSprite *reticule;                       // +0x198
};
