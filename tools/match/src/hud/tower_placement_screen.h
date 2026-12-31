// The player holds a new tower. CTowerPlacementScreen, STowerPlacementData and SManualTargetData are in the binary, member
// names are ours.
#pragma once
#include "bloons_screen.h"
#include "events.h"
#include "screen.h"
#include "sprite_button.h"
#include "systems.h"

class CColouredQuad;
class CGameScreen;
class CTextObject;

struct STowerPlacementData : public IScreenData {
  std::string tower;                               // +0x8
  Vec2 at;                                         // +0x20
  bool placesAtOnce;                               // +0x28
  bool unknown29;                                  // for the screen that aims the tower
};
struct SManualTargetData : public IScreenData {
  SManualTargetData(CBaseTower *t, bool u) : tower(t), unknown10(u) {}
  CBaseTower *tower;
  bool unknown10;
};

class CTowerPlacementScreen : public CBloonsBaseScreen,
                              public IButtonDelegate,
                              public CObserver<CRoundEndedEvent>,
                              public CObserver<CLostGameEvent> {
public:
  CTowerPlacementScreen(CGameSystemPointers *systems);  // 0x5ed464
  virtual ~CTowerPlacementScreen();                // 0x5f0004
  virtual void Init(IScreenData *data);            // 0x5ed60c
  virtual void Uninit();                           // 0x5eeba0
  virtual void Show();                             // 0x5ee3d8
  virtual void OnPause();                          // 0x5eff54
  virtual void OnBack();                           // 0x5efe38
  virtual void UpdateInput(const float &dt);       // 0x5eee00
  virtual void Draw();                             // 0x5eec60
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x5efe4c
  virtual void On(CRoundEndedEvent *event, bool *stop);  // 0x5eff6c
  virtual void On(CLostGameEvent *event, bool *stop);    // 0x5effd8

  void AddBlocked(const FloatRect &r);             // 0x5ee120
  void Follow(bool fits);                          // 0x5ee228, the mouse
  void Place(CBaseTower *t, bool unknown);         // 0x5ee480
  void Cancel();                                   // 0x5ef354
  void Drag(bool fits);                            // 0x5ef5b0, with a finger
  void TryPlaceTower(bool fits, CMapMaskModifier *const on);  // 0x5ef818

private:
  // Whether the tower can stand where it is.
  bool Fits(CMapMaskModifier *&on) {
    if (twoButtons || CScreen::Instance()->device != 1) {
      for (size_t i = 0; i < blocked.size(); i++) {
        if (IsInRect(tower->GetPosition(), blocked[i])) return false;
      }
    }
    return map->Fits(tower, &on);
  }
  // Whether the button to throw the tower away is on the screen. Towers have none on a wide phone.
  bool HasTrash() {
    if (!tower) return false;
    if (tower->type == ROAD_SPIKES || tower->type == PINEAPPLE) return true;
    if (CScreen::Instance()->device == 1) return false;
    if (CScreen::Instance()->device == 0 &&
        CScreen::Instance()->width / CScreen::Instance()->unknown2c >= CScreen::Instance()->unknown4c)
      return false;
    return true;
  }
  void Aim() {
    tower->MoveMade(tower->GetPosition());
    tower->TurnMade(90);
    switch (tower->targetMode) {
    case CBaseTower::AIMS_RIGHT: tower->SetAim(tower->GetPosition() + Vec2(1, 0)); break;
    case CBaseTower::AIMS_UP: tower->SetAim(tower->GetPosition() - Vec2(0, 1)); break;
    }
  }
  enum { ROAD_SPIKES = 0x80000, PINEAPPLE = 0x100000 };

  CGameScreen *screen;                             // +0x218
  CBaseTower *tower;                               // +0x220
  CMap *map;                                       // +0x228
  std::string file;                                // +0x230
  CSpriteButton *confirm, *cancel;                 // +0x248, with two buttons
  CSpriteButton *trash;                            // +0x258
  bool letGo;                                      // +0x260, the next touch has to begin on the tower
  Vec2 lastTouch;                                  // +0x264
  bool touched;                                    // +0x26c
  bool placesAtOnce;                               // +0x26d
  bool twoButtons;                                 // +0x26e
  std::vector<FloatRect> blocked;                  // +0x270, the other player's side
  bool wasInside;                                  // +0x288
  char pad289[7];
  bool unknown290;
  CColouredQuad *otherSide;                        // +0x298
  CTextObject *otherSideText;                      // +0x2a0
  float blink;                                     // +0x2a8
};
