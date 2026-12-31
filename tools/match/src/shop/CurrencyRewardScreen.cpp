// Monkey Money or tokens that fly into the button with the player's sum. The class names are in the binary, the rest is ours.
// MATCH 0x632c4c _GLOBAL__sub_I_CurrencyRewardScreen.cpp
// MATCH 0x633198 _ZN21CCurrencyRewardScreenC2EP19CGameSystemPointers
// MATCH 0x633288 _ZN21CCurrencyRewardScreenD2Ev
// MATCH 0x63332c _ZN21CCurrencyRewardScreenD0Ev
// MATCH 0x6333d8 _ZN21CCurrencyRewardScreen4DrawEv
// MATCH 0x6333e4 _ZN21CCurrencyRewardScreen4InitEP11IScreenData
// MATCH 0x633a68 _ZN21CCurrencyRewardScreen6UpdateERKf
// MATCH 0x633e18 _ZN21CCurrencyRewardScreen4ShowEv
// MATCH 0x633e58 _ZN21CCurrencyRewardScreen6UninitEv
// MATCH 0x633eb0 _ZN25SCurrencyRewardScreenDataD0Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "currency_reward_screen.h"
#include "../hud/events.h"
#include "../hud/font.h"
#include "../hud/sprite.h"
#include "../hud/systems.h"
#include "../transition/transitions.h"

extern const CColour kColourTokens;                // 0xb851ec
extern const CColour kColourMoney;                 // 0xb851f0
std::string FormatNumber(int number, const std::string &separator);  // 0x83d148, with one between the thousands

// The class name is in the binary.
class CMonkeyMoneyUpdated : public IEvent {
public:
  CMonkeyMoneyUpdated(const unsigned long &m) : money(m) {}
  virtual ~CMonkeyMoneyUpdated() {}
  unsigned long money;
};

CCurrencyRewardScreen::CCurrencyRewardScreen(CGameSystemPointers *systems)
    : CBloonsBaseScreen("CurrencyRewardScreen", systems), sprite(0), text(0), move(-1) {}

void CCurrencyRewardScreen::Draw() { root.Draw(true); }

void CCurrencyRewardScreen::Init(IScreenData *d) {
  CBloonsBaseScreen::Init(d);
  boost::shared_ptr<CFont> font = fonts->GetFont("oetztype_30_black_stroke");
  StartUsingAsset(CAssetBag::TEXTURE, "shared_sheet");
  StartUsingAsset(CAssetBag::FONT, "oetztype_30_black_stroke");
  data = *static_cast<SCurrencyRewardScreenData *>(d);
  root.SetPosition(data.from.x, data.from.y);
  root.SetScale(Vec2(0, 0));
  if (static_cast<SCurrencyRewardScreenData *>(d)->kind == SCurrencyRewardScreenData::TOKENS) {
    sprite = new CSprite(0, 0, textures->GetSpriteInfoPtr("shared_sheet", "tokens_icon_shared"), false);
    sprite->SetParent(&root);
    std::string s = FormatNumber(data.amount, loc->GetText(2, 0));
    text = new CTextObject(Vec2(0, 0), font, s);
    text->SetAnchors(1, 0);
    text->SetParent(&root);
    text->SetColour(kColourTokens, 0);
  } else {
    sprite = new CSprite(0, 0, textures->GetSpriteInfoPtr("shared_sheet", "monkey_money_icon_shared"), false);
    sprite->SetParent(&root);
    std::string s = "$" + FormatNumber(data.amount, loc->GetText(2, 0));
    text = new CTextObject(Vec2(0, 0), font, s);
    text->SetAnchors(1, 0);
    text->SetParent(&root);
    text->SetColour(kColourMoney, 0);
  }
  move = transitions->Create(0, true);
  transitions->AddStep(move, 0, 0, 1, 0.5f, TRANSITION_TYPE(0));
  transitions->AddStep(move, 0, 1, 1, 1, TRANSITION_TYPE(3));
  transitions->AddStep(move, 1, 1, 1, 0.5f, TRANSITION_TYPE(0));
  transitions->Pause(move);
  grow = transitions->Create(0, true);
  transitions->AddStep(grow, 0, 1, 1, 0.2f, TRANSITION_TYPE(6));
  transitions->Pause(grow);
}

void CCurrencyRewardScreen::Update(const float &dt) {
  if (grow != -1 && !transitions->IsPaused(grow)) {
    root.SetScale(Vec2(transitions->GetValue(grow)));
    if (transitions->IsOver(grow)) transitions->Pause(grow);
  }
  if (move != -1) {
    if (transitions->IsOver(move)) {
      if (data.button) {
        if (data.kind == SCurrencyRewardScreenData::TOKENS) {
          data.button->Show(FormatNumber(systems->profile->tokens, loc->GetText(2, 0)));
        } else {
          data.button->Show("$" + FormatNumber(systems->profile->money, loc->GetText(2, 0)));
        }
      } else {
        systems->events->Send(new CMonkeyMoneyUpdated(systems->profile->money));
      }
    } else {
      Vec2 way = data.to - data.from;
      Vec2 at = data.from + way * transitions->GetValue(move);
      root.SetPosition(at.x, at.y);
      return;
    }
  }
  Close(this);
}

void CCurrencyRewardScreen::Show() {
  CBloonsBaseScreen::Show();
  if (move != -1) transitions->Resume(move);
  if (grow != -1) transitions->Resume(grow);
}

void CCurrencyRewardScreen::Uninit() {
  CBloonsBaseScreen::Uninit();
  if (sprite) {
    delete sprite;
    sprite = 0;
  }
  if (text) {
    delete text;
    text = 0;
  }
  transitions->DeleteTransition(move);
  transitions->DeleteTransition(grow);
}
