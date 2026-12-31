// CBaseUnlockPopup: a pop-up with a row of things to page through with two arrows. The class name is in the binary,
// member names are ours.
#pragma once
#include "../coop/popup.h"
#include "../hud/dynamic_scroller.h"

class CBaseUnlockPopup : public CPopupScreenBase, public CDynamicScrollerDelegate {
public:
  CBaseUnlockPopup(const std::string &name, CGameSystemPointers *systems);  // 0x601e90
  virtual ~CBaseUnlockPopup();                     // 0x601f34
  virtual void Init(IScreenData *data);            // 0x6022a0
  virtual void Uninit();                           // 0x6025ac
  virtual void OnBack();                           // 0x60260c
  virtual void Update(const float &dt);            // 0x602434
  virtual void UpdateInput(const float &dt);       // 0x6023c4
  virtual void Draw();                             // 0x601f74
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x602658
  void AddArrows();                                // 0x601f78, name is a guess

  CDynamicScroller *scroller;                      // +0x408, made by the screens that derive from this
  CSpriteButton *prev, *next;                      // +0x410
  bool scrolling;                                  // +0x420, an arrow was pressed
  int target;                                      // +0x424, the entry it scrolls to
  CBasePositionableObject *top;                    // +0x428, 80 above the middle
  CBasePositionableObject *bottom;                 // +0x430, 100 below `top`, holds the arrows
  int scroll;                                      // +0x438, transition
};
