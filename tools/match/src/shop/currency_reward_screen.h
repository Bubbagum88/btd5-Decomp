// Monkey Money or tokens that fly into the button with the player's sum. The class names are in the binary, the rest is ours.
#pragma once
#include "../hud/bloons_screen.h"
#include "../hud/currency_button.h"
#include "../hud/text_object.h"

struct SCurrencyRewardScreenData : public IScreenData {
  enum EKind { MONEY, TOKENS };
  int amount;                                      // +0x8
  int kind;                                        // +0xc
  Vec2 from, to;                                   // +0x10
  CPlayerCurrencyButton *button;                   // +0x20, shows the new sum, else an event tells it
};
class CCurrencyRewardScreen : public CBloonsBaseScreen {
public:
  CCurrencyRewardScreen(CGameSystemPointers *systems);  // 0x633198
  virtual ~CCurrencyRewardScreen() {}
  virtual void Draw();
  virtual void Init(IScreenData *data);
  virtual void Update(const float &dt);
  virtual void Show();
  virtual void Uninit();

private:
  SCurrencyRewardScreenData data;                  // +0x188
  CBasePositionableObject root;                    // +0x1b0
  class CSprite *sprite;                           // +0x278
  CTextObject *text;
  int grow, move;                                  // +0x288, transitions
};
