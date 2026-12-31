// After a won co-op battle: do both players go on in freeplay? The other names are ours.
// MATCH 0x5a4c78 _GLOBAL__sub_I_CoopFreeplayChoice.cpp
// MATCH 0x5a5304 _ZN19CCoopFreeplayChoiceC2EP19CGameSystemPointers
// MATCH 0x5a53f0 _ZN19CCoopFreeplayChoiceD2Ev
// MATCH 0x5a53f4 _ZThn392_N19CCoopFreeplayChoiceD1Ev
// MATCH 0x5a53fc _ZN19CCoopFreeplayChoiceD0Ev
// MATCH 0x5a5414 _ZThn392_N19CCoopFreeplayChoiceD0Ev
// MATCH 0x5a5430 _ZN19CCoopFreeplayChoice4InitEP11IScreenData
// MATCH 0x5a5b44 _ZN19CCoopFreeplayChoice11UpdateInputERKf
// MATCH 0x5a5b48 _ZN19CCoopFreeplayChoice6UpdateERKf
// MATCH 0x5a5b94 _ZN19CCoopFreeplayChoice6UninitEv
// MATCH 0x5a5b98 _ZN19CCoopFreeplayChoice6OnBackEv
// MATCH 0x5a5bf0 _ZN19CCoopFreeplayChoice8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x5a5d7c _ZThn392_N19CCoopFreeplayChoice8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x5a5d84 _ZN19CCoopFreeplayChoice12GoToMainMenuEv
// MATCH 0x5a5e80 _ZN14SWinScreenDataD0Ev
// MATCH 0x5a5e84 _ZN17CFreeplayDecisionD0Ev
// MATCH 0x5a5e88 _ZN21STransitionScreenDataD0Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "decision_object.h"
#include "popup.h"
#include "transition_screen.h"
#include "win_screen_data.h"

extern const CColour kColourButton;                // 0xb8521c

class CCoopFreeplayChoice : public CPopupScreenBase {
public:
  CCoopFreeplayChoice(CGameSystemPointers *systems);
  virtual ~CCoopFreeplayChoice() {}
  virtual void Init(IScreenData *data);
  virtual void Uninit();
  virtual void OnBack();
  virtual void Update(const float &dt);
  virtual void UpdateInput(const float &dt);
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);

private:
  void GoToMainMenu();

  SWinScreenData won;                              // +0x400
  CDecisionObject *own, *other;                    // +0x458
  CMainButton *no;                                 // +0x468
  float timeLeft;                                  // +0x470, never counted down
  CTextObject *text;                               // +0x478
  bool decided;                                    // +0x480
};

CCoopFreeplayChoice::CCoopFreeplayChoice(CGameSystemPointers *systems)
    : CPopupScreenBase("CoopFreeplayChoice", systems), decided(false) {
  flags |= STOPS_INPUT;
}

void CCoopFreeplayChoice::Init(IScreenData *data) {
  CPopupScreenBase::Init(data);
  StartUsingAsset(CAssetBag::TEXTURE, "congrats_rewards_popup");
  won = *static_cast<SWinScreenData *>(data);
  unknown1fc = true;
  unknown1fd = true;
  layout.columns = 3;
  layout.at = Vec2(0, 50);
  layout.cell = Vec2(100, 70);
  style.sheet = "newshared";
  style.iconSheet = "congrats_rewards_popup";
  style.colour = kColourButton;
  SetTitle(systems->loc->GetText(365, 0));
  CTextObject *question = AddText(systems->loc->GetText(382, 0), kColourRed);
  question->SetY(130 - CScreen::Instance()->height / 2);
  no = CreateButton("FreeplayNo", "newshared_button_wide", "", systems->loc->GetText(262, 0), Vec2(0, 0));
  AddRow(new CBasePositionableObject, unknown228);
  CreateButton("FreeplayYes", "newshared_button_wide", "", systems->loc->GetText(475, 0), Vec2(0, 0));
  CGameData *game = systems->mode;
  CDecisionObject *object = new CDecisionObject(systems, style.font, true, game->playerNames[0]);
  AddRow(object, unknown228);
  own = object;
  object = new CDecisionObject(systems, style.font, false, game->playerNames[1]);
  AddRow(object, unknown228);
  other = object;
  timeLeft = 30;
  text = new CTextObject(Vec2(0, 0), bigFont, "");
  text->MoveTo(0, CScreen::Instance()->height / 2 - 40);
  AddOnTop(text, 0, true, true);
  Layout();
}

void CCoopFreeplayChoice::UpdateInput(const float &dt) { CPopupScreenBase::UpdateInput(dt); }

void CCoopFreeplayChoice::Update(const float &dt) {
  CPopupScreenBase::Update(dt);
  if (popupState == 2) {
    if (own->decision != UNDECIDED && other->decision != UNDECIDED) {
      if (own->decision == WANTS_FREEPLAY) ClosePopup();
    }
  }
}

void CCoopFreeplayChoice::Uninit() { CPopupScreenBase::Uninit(); }

void CCoopFreeplayChoice::OnBack() {
  CPopupScreenBase::OnBack();
  if (children.empty() && popupState == 2 && !closing) {
    SButtonEvent event;
    OnButton(no, event);
  }
}

void CCoopFreeplayChoice::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (button->name == "FreeplayYes") {
    decided = true;
    systems->events->Send(new CFreeplayDecision(true));
    SAllyFreeplayDecision decision(WANTS_FREEPLAY);
    SendNetworkEvent(decision, queue);
  } else if (button->name == "FreeplayNo") {
    decided = true;
    systems->events->Send(new CFreeplayDecision(false));
    SAllyFreeplayDecision decision(WANTS_TO_LEAVE);
    SendNetworkEvent(decision, queue);
    GoToMainMenu();
  }
}

void CCoopFreeplayChoice::GoToMainMenu() {
  STransitionScreenData data;
  data.screen = CreateScreen("MainMenuScreen", CScreen::Instance()->device, systems);
  screens->Add(new CTransitionScreen(systems), &data, 5, 0);
}
