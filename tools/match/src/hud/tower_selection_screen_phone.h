// The tower shop of phones, a panel at the bottom of the screen. The CTowerSelectionScreen classes are in the binary, member
// names are ours.
#pragma once
#include "button.h"
#include "dynamic_scroller.h"
#include "events.h"
#include "game_screen.h"
#include "systems.h"
#include "tower_selection_screen.h"

class CGameSystemPointers;
class CSprite;
class CSpriteButton;
class CTowerSelectionButtons;
class CWeapon;
struct SSpriteInfo;

// Which tower the screen about towers shows first.
struct STowerInfoScreenData : public IScreenData {
  STowerInfoScreenData() : unknown8(false), unknown9(false), type(2) {}
  bool unknown8, unknown9;
  unsigned long type;                              // +0x10
  CGameScreen *screen;                             // +0x18
};

class CTowerSelectionScreen_Phone : public CTowerSelectionScreen_Base,
                                    public CDynamicScrollerDelegate,
                                    public IButtonDelegate,
                                    public CObserver<CRoundEndedEvent>,
                                    public CObserver<CLostGameEvent> {
public:
  CTowerSelectionScreen_Phone(CGameSystemPointers *s);  // 0x72204c
  virtual ~CTowerSelectionScreen_Phone();          // 0x725cc4
  virtual void Init(IScreenData *data);            // 0x722158
  virtual void Uninit();                           // 0x7240d8
  virtual void Show();                             // 0x725874
  virtual void OnPause();                              // 0x725890
  virtual void OnBack();                           // 0x725c28
  virtual void Update(const float &dt);            // 0x724cbc
  virtual void UpdateInput(const float &dt);       // 0x7248a8
  virtual void Draw();                             // 0x724500
  virtual Vec2 GetFirstTowerPosition();            // 0x725c74
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x724244
  virtual void OnDragOut(CDynamicScroller *list, int item);  // 0x7250e0, the player takes a tower
  virtual void OnTouch(CDynamicScroller *list, int item);    // 0x7254e8, shows its name and price
  virtual void On(CRoundEndedEvent *event, bool *stop);  // 0x725b6c
  virtual void On(CLostGameEvent *event, bool *stop);    // 0x725b74

  void MakeLists();                                // 0x7232e8
  void UpdateLists(const float &dt);               // 0x7238ec, both rows scroll together
  void UpdateStates(CDynamicScroller *list);       // 0x723a80
  void SlideOut();                                 // 0x7244a4
  int GetState(const CTowerSelectionButtons *tower) const;  // 0x7258ac, CTowerSelectionButtons::EState
  bool IsUnlocked(unsigned long type) const {
    STowerInfo *info = systems->towerFactory->GetInfoByType(type);
    return info && systems->profile->level >= info->unlockLevel &&
           systems->profile->IsTowerUnlocked((unsigned long)info->tower->type);
  }
  int GetPrice(unsigned long type) const {
    STowerInfo *info = systems->towerFactory->GetInfoByType(type);
    return info ? game->rules->GetTowerPrice(info->tower, info) : -1;
  }
  bool IsAllowed(const unsigned long &type) const;  // 0x725ac0
  // Fires an ability weapon, if the player can pay for it.
  bool TryActivate(CWeapon *weapon, CGameScreen *screen, CGameSystemPointers *systems, const Vec2 &at);  // 0x725c60

private:
  void *unknown248;
  CSprite *panel;                                  // +0x250
  CSpriteButton *closeButton;                      // +0x258
  CSpriteButton *otherCloseButton;                 // +0x260, never visible
  CSpriteButton *infoButton;                       // +0x268
  CSprite *nameBox;                                // +0x270
  CTextObject *nameText, *priceText;               // +0x278
  boost::shared_ptr<CFont> priceFont;              // +0x288
  CSpriteButton *leftButton, *rightButton;         // +0x298
  CTowerSelectionButtons *selected;                // +0x2a8
  SSpriteInfo *box, *greyBox;                      // +0x2b0, the same picture
  TRANS_ID slide;                                  // +0x2c0, 0 = below the screen, 1 = open
};
