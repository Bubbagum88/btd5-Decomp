// The player drags a tower to another place, for the Redeploy ability of the heli pilot. CInGameTowerSelectionScreen and
// SInGameTowerSelectionData are in the binary, other names are ours.
#pragma once
#include "bloons_screen.h"
#include "events.h"
#include "systems.h"

class CColouredQuad;
class CCompoundSprite;
class CGameScreen;
class CTextObject;

struct SInGameTowerSelectionData : public IScreenData {
  CBaseTower *tower;                               // +0x8
  CWeapon *weapon;                                 // +0x10
};

class CInGameTowerSelectionScreen : public CBloonsBaseScreen,
                                    public CObserver<CRoundEndedEvent>,
                                    public CObserver<CLostGameEvent>,
                                    public CObserver<CTowerRemovedEvent> {
public:
  CInGameTowerSelectionScreen(CGameSystemPointers *systems);  // 0x5ddf3c
  virtual ~CInGameTowerSelectionScreen() {}        // 0x5df64c
  virtual void Init(IScreenData *data);            // 0x5de03c
  virtual void Uninit();                           // 0x5de564
  virtual void OnPause();                          // 0x5df304
  virtual void OnBack();                           // 0x5df364
  virtual void UpdateInput(const float &dt);       // 0x5dee4c
  virtual void Draw();                             // 0x5de8c0
  virtual void On(CRoundEndedEvent *event, bool *stop);    // 0x5df3bc
  virtual void On(CLostGameEvent *event, bool *stop);      // 0x5df4b0
  virtual void On(CTowerRemovedEvent *event, bool *stop);  // 0x5df568

  // The towers that can be moved, within `radius` or all with a radius below 0.
  void GetTowers(std::vector<CBaseTower *> &out, Vec2 at, float radius);  // 0x5de5b0

private:
  void Leave() {
    CBaseScreen::Close(this);
    input->Reset();
  }
  // Without a tower the ability can be used again.
  void Cancel() {
    Leave();
    if (weapon) weapon->ResetCooldown();
  }

  CBaseTower *tower;                               // +0x1b8, whose ability it is
  CWeapon *weapon;                                 // +0x1c0
  CBaseTower *target;                              // +0x1c8
  CCompoundSprite *reticule;                       // +0x1d0
  bool fits;                                       // +0x1d8
  CMap *map;                                       // +0x1e0
  float textX;                                     // +0x1e8
  boost::shared_ptr<CFont> textFont;               // +0x1f0
  std::string text;                                // +0x200
  int dragging;                                    // +0x218, 0 = no tower picked yet
  CGameScreen *screen;                             // +0x220
  CColouredQuad *otherSide;                        // +0x228
  CTextObject *otherSideText;                      // +0x230
  float blink;                                     // +0x238
};
