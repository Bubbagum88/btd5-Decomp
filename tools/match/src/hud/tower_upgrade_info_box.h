// The text that slides out of the upgrade panel of a phone. CTowerUpgradeInfoBox is in the binary, member names are ours.
#pragma once
#include <string>
#include "../transition/transitions.h"
#include "positionable.h"

class CGameSystemPointers;
class CTextObject;

class CTowerUpgradeInfoBox : public CBasePositionableObject {
public:
  // It slides along `direction` by `length`, which then follows the text.
  CTowerUpgradeInfoBox(CGameSystemPointers *systems, Vec2 direction, float length, const bool &mirrored, const bool &narrow);  // 0x526ae4
  virtual ~CTowerUpgradeInfoBox();                 // 0x526f08
  virtual void Draw(bool withChildren);            // 0x5278f4
  virtual void Update(const float &dt);            // 0x52773c

  void SetTextId(const std::string &id);           // 0x526fc0
  void Layout();                                   // 0x5270d0
  void SetText(const std::string &text);           // 0x5273a8
  void SetMargin(Vec2 m);                          // 0x527480
  void SetLength(float length);                    // 0x5274ac
  void Open(float seconds);                        // 0x527540, and close again after `seconds` if that is above 0
  void Close();                                    // 0x527638

  float GetLength() const { return length; }
  float GetHeight() const { return panel->GetScaledHeight(); }
  bool IsOpen() const { return state == OPEN; }
  bool IsClosed() const { return state == CLOSED; }

private:
  enum { CLOSED, OPENS, OPEN, CLOSES };
  static Vec2 startMargin;                         // 0xba4468
  void Place() { panel->MoveTo(direction * length * transitions->GetValue(part)); }

  CGameSystemPointers *systems;                    // +0xc8
  CTransitions *transitions;                       // +0xd0
  int state;                                       // +0xd8
  Vec2 margin;                                     // +0xdc, around the text
  std::string textId;                              // +0xe8, of the language file
  std::string text;                                // +0x100
  Vec2 direction;                                  // +0x118
  float length;                                    // +0x120
  TRANS_ID part;                                   // +0x124, how much of it is out
  CBasePositionableObject *panel;                  // +0x128
  CTextObject *textObject;                         // +0x130
  bool mirrored;                                   // +0x138
  float closesIn;                                  // +0x13c, seconds, below 0 = stays open
};
