// A tower in the shop of a battle. CTowerSelectionButtons is in the binary, member names are ours.
#pragma once
#include <boost/shared_ptr.hpp>
#include <string>
#include "../transition/transitions.h"
#include "scroller_item.h"

class CCompoundSprite;
class CFont;
class CGameSystemPointers;
class CSprite;
class CTextObject;
struct SSpriteInfo;

class CTowerSelectionButtons : public CBaseScrollerItem {
public:
  // `price` is drawn over the tower and belongs to this afterwards.
  CTowerSelectionButtons(unsigned long type, SSpriteInfo *icon, SSpriteInfo *box, const std::string &file, const std::string &name,
                         const boost::shared_ptr<CFont> &font, CBasePositionableObject *price, CGameSystemPointers *systems);  // 0x5244c4
  virtual ~CTowerSelectionButtons();               // 0x524cec
  virtual void Draw(bool withChildren);            // 0x5250f4
  virtual void Update(const float &dt);            // 0x524e74
  virtual void UpdateTouch(const float &dt, const Vec2 &at);  // 0x525274

  void DrawTexts();                                // 0x5251d8
  void SetHidden(bool hidden);                     // 0x52521c, the tower pops up when it is shown again
  bool IsPreferred() const;                        // 0x525444
  void StartPreferred();                           // 0x525464
  void ShowPreferred();                            // 0x5254b8, without the animation
  void EndPreferred();                             // 0x525508
  unsigned long GetType() const { return type; }
  void Setup(const char &k, CGameSystemPointers *s) {
    systems = s;
    key = k;
    hasKey = true;
  }

  enum EState {
    AVAILABLE,
    TOO_EXPENSIVE,
    NOT_ALLOWED,                                   // by the rules of the battle
    LOCKED,
  };

  bool CanShrink() const;

  CGameSystemPointers *systems;                    // +0xe8
  bool showsBox;                                   // +0xf0
  CSprite *cross;                                  // +0xf8, not available
  CSprite *lock;                                   // +0x100
  CSprite *icon, *box;                             // +0x108
  CBasePositionableObject *price;                  // +0x118
  CCompoundSprite *preferredIn, *preferredOut;     // +0x120, the mark of a preferred monkey
  unsigned long type;                              // +0x130
  std::string file, name;                          // +0x138
  unsigned state;                                  // +0x168, the icon only shrinks in the first two
  bool unknown16c;
  CTextObject *freeOwned;                          // +0x170, free towers of the player
  CTextObject *freeHere;                           // +0x178, and of this battle
  SSpriteInfo *normalIcon, *greyIcon;              // +0x180, found when they are needed
  TRANS_ID pop;                                    // +0x190, the scale of the icon
};
