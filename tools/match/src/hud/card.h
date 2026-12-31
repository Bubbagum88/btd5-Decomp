// Cards that the player picks from a list. CCard, CCardUpgrades and CDeck are in the binary, member names are ours.
#pragma once
#include <boost/shared_ptr.hpp>
#include "button.h"
#include "dynamic_scroller.h"
#include "font.h"
#include "sprite.h"
#include "sprite_button.h"
#include "text_object.h"
#include "toggle_button.h"

class CGameSystemPointers;
class CToggleButton;

// A card with two sides that can turn around, grow and shrink.
class CCard : public CBaseScrollerItem {
public:
  CCard(CBasePositionableObject *background, CGameSystemPointers *systems);  // 0x4cf30c
  virtual ~CCard();                                // 0x4cf630
  void DrawCard();                                 // 0x4cf9a8, name is a guess
  virtual void Update(const float &dt);            // 0x4cf9e8
  virtual void OnDeleteChildren();                 // 0x4cf9a0
  virtual void vf49() {}                           // 0x4c1a70
  virtual void DisableButtons(bool on);            // 0x4d0600, the names from here on are ours
  virtual bool IsBusy();                           // 0x4cf6f4, or its deck is
  virtual bool IsAnimating();                      // 0x4cf730
  virtual void OnTransition(TRANS_ID id);          // 0x4d0604, one of its transitions is over
  bool IsDeckSeen() const;                         // 0x4cf980
  void Hide(bool slowly, bool bounces);            // 0x4d02fc, turns or fades away
  void Show(bool delayed, bool bounces);           // 0x4d03d8
  void Grow();                                     // 0x4d04e0
  void Shrink();                                   // 0x4d0570

  CBasePositionableObject *background;             // +0xe8
  CGameSystemPointers *systems;                    // +0xf0
  TRANS_ID bounce;                                 // +0xf8, its scale after it was turned
  TRANS_ID turnIn, turnOut;                        // +0xfc, the width of a side
  TRANS_ID slowOut;                                // +0x104, then it is hidden
  TRANS_ID wait;                                   // +0x108, then it is shown
  bool bouncesIn, bouncesOut;                      // +0x10c
  TRANS_ID grow, shrink;                           // +0x110
  bool wantsToGrow, wantsToShrink, isBig, isSmall;  // +0x118
  float scaleBefore;                               // +0x11c
  bool scalesByPlace;                              // +0x120, smaller away from the middle of the screen
};

// A card with a title, an icon, a text on its back and a button.
class CCardUpgrades : public CCard, public IButtonDelegate {
public:
  CCardUpgrades(CSprite *icon, boost::shared_ptr<CFont> font, CCompoundSprite *background, CGameSystemPointers *systems,
                IButtonDelegate *delegate, std::string title, std::string buttonText, SSpriteInfo *progressIcon,
                boost::shared_ptr<CFont> progressFont, Vec2 iconAt);  // 0x4d1020
  virtual ~CCardUpgrades();                        // 0x4d239c
  virtual void Draw(bool withChildren);            // 0x4d25d8
  virtual void Update(const float &dt);            // 0x4d26d8
  virtual void OnDeleteChildren();                 // 0x4d25bc
  virtual void DisableButtons(bool on);            // 0x4d2bc0
  virtual void OnTransition(TRANS_ID id);          // 0x4d2978
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x4d2c6c, slot 54

  void ShowControls();                             // 0x4d2328, only one of the three
  void SetMessage(bool on, std::string s);         // 0x4d263c, instead of the button
  void Turn();                                     // 0x4d27e0
  void SetTitle(std::string s, bool onBack);       // 0x4d2994
  void SetBackText(std::string s, Vec2 at);        // 0x4d29e4
  void SetToggle(bool on);                         // 0x4d2a34
  void SetButtonText(std::string s);               // 0x4d2ad0
  void AddButtonIcon(SSpriteInfo *info, Vec2 at);  // 0x4d2b08
  void MoveIcon(Vec2 at);                          // 0x4d2c54

  IButtonDelegate *delegate;                       // +0x198
  CGameSystemPointers *systems2;                   // +0x1a0
  CTextObject *title;                              // +0x1a8
  CSprite *icon;                                   // +0x1b0
  CTextObject *backTitle, *backText;               // +0x1b8
  CBasePositionableObject *front, *back, *both;    // +0x1c8, what is on each side and on both
  CBasePositionableObject *frontTop, *backTop, *bothTop;  // +0x1e0, above that
  CSpriteButton *button;                           // +0x1f8, "InfoButton"
  CSpriteButton *backButton;                       // +0x200
  CSpriteButton *cardButton;                       // +0x208
  CToggleButton *toggle;                           // +0x210
  CTextObject *buttonText, *message;               // +0x218
  CCompoundSprite *progress;                       // +0x228
  CSprite *progressIcon;                           // +0x230
  CTextObject *progressText;                       // +0x238
  bool usesToggle, showsBack, showsMessage, locked;  // +0x240
  Vec2 iconAt;                                     // +0x244
};

// Cards side by side, with a button for the next and the previous one.
class CDeck : public CDynamicScroller {
public:
  CDeck(CScreenSystems *systems, Vec2 at, Vec2 size);  // 0x4e32c4
  virtual ~CDeck();                                // 0x4e35e8
  bool IsBusy();                                   // 0x4e3684, the names from here on are ours
  virtual void UpdateInput(const float &dt);       // 0x4e3834
  void UpdateInput(const float &dt, CInput *input);  // 0x4e3840
  void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x4e3a60
  using CDynamicScroller::MoveTo;
  virtual void MoveTo(Vec2 to);                    // 0x4e3b74
  void RaiseOut();                                 // 0x4e3b88
  void Gather();                                   // 0x4e3bdc
  void WaitThenDrop();                             // 0x4e3c30
  void WaitThenSpread();                           // 0x4e3c84
  void MoveToTarget(const float &dt);              // 0x4e3cd8
  virtual void Update(const float &dt);            // 0x4e3e0c
  virtual void Draw(bool withChildren);            // 0x4e4030
  void DisableButtons(bool on);                    // 0x4e4668
  void Reset();                                    // 0x4e46d0
  void UpdateCards();                              // 0x4e47a8
  using CDynamicScroller::SetScale;
  virtual void SetScale(float s, bool canMirror);  // 0x4e4808
  void GoTo(int item);                             // 0x4e4838
  void AddArrows(IButtonDelegate *delegate);       // 0x4e4850
  void Refresh();                                  // 0x4e4c84, after the screen changed its size
  void SetCountsClicks(bool on);                   // 0x4e4db8

  bool animates;                                   // +0x1f9, else the arrows do nothing
  bool isMoving;                                   // +0x1fa
  int target;                                      // +0x1fc
  int before;                                      // +0x200, the card in the middle when the touch began
  int step;                                        // +0x204, cards for a click
  bool countsClicks;                               // +0x208, quick clicks go further
  SNoTime clicked, clickedBefore, now;             // +0x210
  int cardWidth;                                   // +0x2a0
  bool scalesCards;                                // +0x2a4
  TRANS_ID dropIn, raiseOut;                       // +0x2a8, the part of the screen's height
  TRANS_ID spread, close;                          // +0x2b0, the part of the distance between the cards
  TRANS_ID spreadWait, dropWait;                   // +0x2b8
  Vec2 home;                                       // +0x2c0
  CSpriteButton *previous, *next;                  // +0x2c8
};
