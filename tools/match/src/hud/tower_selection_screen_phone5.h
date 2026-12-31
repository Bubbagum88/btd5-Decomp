// The tower shop of wide phones, beside the map and always open. CTowerSelectionScreen_Phone5 is in the binary, member names
// are ours.
#pragma once
#include "button.h"
#include "dynamic_scroller.h"
#include "events.h"
#include "game_screen.h"
#include "systems.h"
#include "tower_selection_screen_phone.h"

class CGameSystemPointers;
class CSprite;
class CSpriteButton;
class CTowerSelectionButtons;
class CWeapon;
struct SSpriteInfo;

class CTowerSelectionScreen_Phone5 : public CTowerSelectionScreen_Base,
                                     public CDynamicScrollerDelegate,
                                     public IButtonDelegate,
                                     public CObserver<CTowerPlacementDone>,
                                     public CObserver<CTowerUnlockedEvent> {
public:
  CTowerSelectionScreen_Phone5(CGameSystemPointers *s);  // 0x726a8c
  virtual void Init(IScreenData *data);            // 0x726b7c
  virtual void Uninit();                           // 0x728768
  virtual void Update(const float &dt);            // 0x728ef8
  virtual void UpdateInput(const float &dt);       // 0x728e2c
  virtual void Draw();                             // 0x728a9c
  virtual Vec2 GetFirstTowerPosition();            // 0x72a15c
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x7288b4
  virtual void OnDragOut(CDynamicScroller *list, int item);  // 0x728fdc, the player takes a tower
  virtual void OnTouch(CDynamicScroller *list, int item);    // 0x729414, shows its name and price
  virtual void OnHold(CDynamicScroller *list, int item);     // 0x729778, opens the screen about it
  virtual void On(CTowerPlacementDone *event, bool *stop);  // 0x729ba4
  virtual void On(CTowerUnlockedEvent *event, bool *stop);  // 0x729ef0

  void MakeLists();                                // 0x7279d0
  void UpdateLists(const float &dt);               // 0x727f68, both rows scroll together
  void UpdateStates(CDynamicScroller *list);       // 0x7280fc
  int GetState(const CTowerSelectionButtons *tower) const;  // 0x7298e4, CTowerSelectionButtons::EState
  bool IsUnlocked(unsigned long type) const {
    STowerInfo *info = systems->towerFactory->GetInfoByType(type);
    return info && systems->profile->level >= info->unlockLevel &&
           systems->profile->IsTowerUnlocked((unsigned long)info->tower->type);
  }
  bool IsAllowed(const unsigned long &type) const;  // 0x729af8

private:
  void *unknown248;
  CBasePositionableObject *panel;                  // +0x250, has no picture of its own
  CSpriteButton *infoButton;                       // +0x258
  CSprite *nameBox;                                // +0x260
  CSprite *priceBox;                               // +0x268, never made
  CTextObject *nameText, *priceText;               // +0x270
  CSpriteButton *leftButton, *rightButton;         // +0x280, up and down here
  CTowerSelectionButtons *selected;                // +0x290
  SSpriteInfo *box, *greyBox;                      // +0x298, the same picture
};
