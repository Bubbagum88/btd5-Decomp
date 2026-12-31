// After a lost co-op battle: do both players try again? CCoopGameOverScreen is in the binary, the other names are ours.
// MATCH 0x5a67c0 _GLOBAL__sub_I_CoopGameOverScreen.cpp
// MATCH 0x5a7348 _ZN19CCoopGameOverScreenC2EP19CGameSystemPointers
// MATCH 0x5a73e4 _ZN5boost6detail18sp_counted_impl_pdIPNS_2io18basic_altstringbufIcNSt6__ndk111char_traitsIcEENS4_9allocatorIcEEEENS2_22basic_oaltstringstreamIcS6_S8_E5No_OpEED0Ev
// MATCH 0x5a73e8 _ZThn392_N19CCoopGameOverScreenD1Ev
// MATCH 0x5a73f0 _ZN19CCoopGameOverScreenD0Ev
// MATCH 0x5a7408 _ZThn392_N19CCoopGameOverScreenD0Ev
// MATCH 0x5a7424 _ZN19CCoopGameOverScreen4DrawEv
// MATCH 0x5a7428 _ZN19CCoopGameOverScreen8SetStateEi
// MATCH 0x5a748c _ZN19CCoopGameOverScreen10LoadAssetsEv
// MATCH 0x5a750c _ZN19CCoopGameOverScreen4InitEP11IScreenData
// MATCH 0x5a8268 _ZN19CCoopGameOverScreen11UpdateInputERKf
// MATCH 0x5a826c _ZN19CCoopGameOverScreen6UpdateERKf
// MATCH 0x5a82c0 _ZN19CCoopGameOverScreen6UninitEv
// MATCH 0x5a83d0 _ZN19CCoopGameOverScreen6OnBackEv
// MATCH 0x5a8428 _ZN19CCoopGameOverScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x5a862c _ZN19CCoopGameOverScreen12GoToMainMenuEi
// MATCH 0x5a8728 _ZThn392_N19CCoopGameOverScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x5a8730 _ZN19CCoopGameOverScreen4ShowEv
// MATCH 0x5a8734 _ZN5boost6detail8function15functor_managerINSt6__ndk19binder1stINS3_10mem_fun1_tIv19CCoopGameOverScreeniEEEEE6manageERKNS1_15function_bufferERSA_NS1_30functor_manager_operation_typeE
// MATCH 0x5a87e4 _ZN5boost6detail8function26void_function_obj_invoker1INSt6__ndk19binder1stINS3_10mem_fun1_tIv19CCoopGameOverScreeniEEEEviE6invokeERNS1_15function_bufferEi
// MATCH 0x597834 _ZN5boost9function1IviED2Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../constants/sound_names.h"
#include <functional>
#include "../bloon/string_helper.h"
#include "decision_object.h"
#include "popup.h"
#include "transition_screen.h"

extern const CColour kColourButton;                // 0xb8521c
static const float kSkullX = 142;

class CGameMusicManager {
public:
  static CGameMusicManager *Instance();            // 0x415970
  void Unmute();                                   // 0x416048
};
struct SGameScreenPart : public CBaseScreen {
  char pad158[0x2e8 - 0x158];
};
class CGameScreen : public SGameScreenPart, public ITransitionLoader {};  // the other bases are left out

class CCoopGameOverScreen : public CPopupScreenBase {
public:
  CCoopGameOverScreen(CGameSystemPointers *systems);
  virtual void LoadAssets();
  virtual void Init(IScreenData *data);
  virtual void Uninit();
  virtual void Show();
  virtual void OnBack();
  virtual void Update(const float &dt);
  virtual void UpdateInput(const float &dt);
  virtual void Draw();
  virtual void SetState(int state);
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);

private:
  void GoToMainMenu(int);

  int next;                                        // +0x400, 0 = the menu, 2 = again, not set by the constructor
  CMainButton *home;                               // +0x408
  CDecisionObject *own, *other;                    // +0x410
};

CCoopGameOverScreen::CCoopGameOverScreen(CGameSystemPointers *systems) : CPopupScreenBase("CoopGameOverScreen", systems) {
  unknown1fc = true;
  unknown1fd = true;
  flags |= STOPS_INPUT;
}

void CCoopGameOverScreen::Draw() { CPopupScreenBase::Draw(); }

void CCoopGameOverScreen::SetState(int state) {
  CPopupScreenBase::SetState(state);
  if (state == 2 && systems->recorder->IsRecording()) {
    CGameMusicManager::Instance()->Unmute();
    systems->recorder->Stop();
  }
}

void CCoopGameOverScreen::LoadAssets() {
  CPopupScreenBase::LoadAssets();
  StartUsingAsset(CAssetBag::TEXTURE, "game_over_popup");
}

void CCoopGameOverScreen::Init(IScreenData *data) {
  CPopupScreenBase::Init(data);
  data->Delete();
  titleColour = kColourRed;
  layout.cell = Vec2(100, 70);
  layout.columns = 3;
  layout.at = Vec2(0, 20);
  style.colour = kColourButton;
  CTextObject *title = SetTitle(systems->loc->GetText(358, 0));
  std::string round = StringHelper::Format("%d", systems->rounds->round);
  std::string text = StringHelper::Format(systems->loc->GetText(364, 0), round.c_str());
  CTextObject *roundText = new CTextObject(Vec2(0, 0), bigFont, text);
  roundText->SetY(100 - CScreen::Instance()->height / 2);
  roundText->SetColour(kColourRed, 0);
  AddRow(new CBasePositionableObject, unknown228);
  AddRow(roundText, unknown228);
  AddRow(new CBasePositionableObject, unknown228);

  float y = title->GetY() + 20;
  {
    CSprite *left = new CSprite(0, 0, textures->GetSpriteInfoPtr("game_over_popup", "skull"), false);
    left->MoveTo(Vec2(-kSkullX, y));
    AddOnTop(left, 0, true, true);
    CSprite *right = new CSprite(0, 0, textures->GetSpriteInfoPtr("game_over_popup", "skull"), false);
    right->MoveTo(Vec2(kSkullX, y));
    right->SetScaleX(-1);
    AddOnTop(right, 0, true, true);
    left->AddChild(new CSprite(-9, 0, textures->GetSpriteInfoPtr("game_over_popup", "eye_glow"), false));
    left->AddChild(new CSprite(11, -3, textures->GetSpriteInfoPtr("game_over_popup", "eye_glow"), false));
    right->AddChild(new CSprite(-9, 0, textures->GetSpriteInfoPtr("game_over_popup", "eye_glow"), false));
    right->AddChild(new CSprite(11, -3, textures->GetSpriteInfoPtr("game_over_popup", "eye_glow"), false));
  }

  style.sheet = "newshared";
  style.iconSheet = "game_over_popup";
  AddRow(new CBasePositionableObject, unknown228);
  CTextObject *question = new CTextObject(Vec2(0, 0), smallFont, systems->loc->GetText(160, 0));
  question->SetColour(kColourRed, 0);
  AddRow(question, unknown228);
  AddRow(new CBasePositionableObject, unknown228);
  home = CreateModeButton("Home", "newshared_button_wide", "", systems->loc->GetText(262, 0), Vec2(0, 0));
  AddRow(new CBasePositionableObject, unknown228);
  CreateModeButton("Retry", "newshared_button_wide", "", systems->loc->GetText(261, 0), Vec2(0, 0));
  CGameData *game = systems->mode;
  CDecisionObject *object = new CDecisionObject(systems, style.font, true, game->playerNames[0]);
  AddRow(object, unknown228);
  own = object;
  CDecisionObject *object2 = new CDecisionObject(systems, style.font, false, game->playerNames[1]);
  AddRow(object2, unknown228);
  other = object2;
  Layout();
  ++systems->profile->coopGames;
  systems->profile->Save(files, true, true);
}

void CCoopGameOverScreen::UpdateInput(const float &dt) { CPopupScreenBase::UpdateInput(dt); }

void CCoopGameOverScreen::Update(const float &dt) {
  CPopupScreenBase::Update(dt);
  if (popupState == 2) {
    if (own->decision != UNDECIDED && other->decision != UNDECIDED) {
      if (own->decision == WANTS_FREEPLAY) {
        next = 2;
        ClosePopup();
      }
    }
  }
}

void CCoopGameOverScreen::Uninit() {
  CPopupScreenBase::Uninit();
  if (next != 0) {
    STransitionScreenData data;
    data.screen = 0;
    data.loader = static_cast<CGameScreen *>(screens->Find("GameScreen"));
    screens->Add(new CTransitionScreen(systems), &data, 5, 0);
  }
  input->Reset();
}

void CCoopGameOverScreen::OnBack() {
  CPopupScreenBase::OnBack();
  if (children.empty() && popupState == 2 && !closing) {
    SButtonEvent event;
    OnButton(home, event);
  }
}

void CCoopGameOverScreen::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (button->name == "Home") {
    systems->events->Send(new CFreeplayDecision(false));
    SAllyFreeplayDecision decision(WANTS_TO_LEAVE);
    SendNetworkEvent(decision, queue);
    systems->profile->Save(files, true, true);
    next = 0;
    HideAllButtons(std::bind1st(std::mem_fun(&CCoopGameOverScreen::GoToMainMenu), this));
  } else if (button->name == "Retry") {
    systems->events->Send(new CFreeplayDecision(true));
    SAllyFreeplayDecision decision(WANTS_FREEPLAY);
    SendNetworkEvent(decision, queue);
  }
}

void CCoopGameOverScreen::GoToMainMenu(int) {
  STransitionScreenData data;
  data.screen = CreateScreen("MainMenuScreen", CScreen::Instance()->device, systems);
  screens->Add(new CTransitionScreen(systems), &data, 5, 0);
}

void CCoopGameOverScreen::Show() { CPopupScreenBase::Show(); }
