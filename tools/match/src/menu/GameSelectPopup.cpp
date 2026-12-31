// CGameSelectPopup: the choice of what to play after "Play". CGameSelectPopup and CQuickPlayBloons are in the binary,
// the member and helper names are ours. Init (0x65db10) and the button handler (0x662668) are not written yet.
// MATCH 0x65cfdc _GLOBAL__sub_I_GameSelectPopup.cpp
// MATCH 0x65d934 _ZN16CGameSelectPopupC2EP19CGameSystemPointers
// MATCH 0x65d9ec _ZN16CGameSelectPopupD1Ev
// MATCH 0x65d9f0 _ZThn392_N16CGameSelectPopupD1Ev
// MATCH 0x65d9f8 _ZN16CGameSelectPopupD0Ev
// MATCH 0x65da10 _ZThn392_N16CGameSelectPopupD0Ev
// MATCH 0x65da2c _ZN16CGameSelectPopup10LoadAssetsEv
// MATCH 0x6608c4 _ZN16CGameSelectPopup6UninitEv
// MATCH 0x6608fc _ZN16CGameSelectPopup6UpdateERKf
// MATCH 0x660a58 _ZN16CGameSelectPopup11AskToResumeEi
// MATCH 0x661714 _ZN16CGameSelectPopup17AskAboutSavedGameEi
// MATCH 0x6618fc _ZN16CGameSelectPopup14ShowMessage336Ei
// MATCH 0x66206c _ZN16CGameSelectPopup14ShowMessage319Ei
// MATCH 0x66225c _ZN16CGameSelectPopup18OpenDailyChallengeEi
// MATCH 0x662314 _ZN16CGameSelectPopup11UpdateInputERKf
// MATCH 0x66237c _ZN16CGameSelectPopup4DrawEv
// NEAR  0x6623ac _ZN16CGameSelectPopup4ShowEv
// MATCH 0x663f40 _ZN16CGameSelectPopup6OnBackEv
// MATCH 0x663fb4 _ZN16CGameSelectPopup13OnChildScreenERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEb
// MATCH 0x664ca0 _ZN16CGameSelectPopup8SetStateEi
// MATCH 0x664e38 _ZN37SDailyChallengeSelectDifficultyPacketD0Ev
// MATCH 0x664e3c _ZN5boost6detail8function15functor_managerINSt6__ndk19binder1stINS3_10mem_fun1_tIv16CGameSelectPopupiEEEEE6manageERKNS1_15function_bufferERSA_NS1_30functor_manager_operation_typeE
// MATCH 0x664eec _ZN5boost6detail8function26void_function_obj_invoker1INSt6__ndk19binder1stINS3_10mem_fun1_tIv16CGameSelectPopupiEEEEviE6invokeERNS1_15function_bufferEi
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../constants/link_error.h"
#include "../constants/link_names.h"
#include <functional>
#include "../ability/file_system.h"
#include "../coop/popup.h"
#include "../hud/font.h"
#include "../transition/transitions.h"

class COdysseyManager {
public:
  bool IsEndingSoon() const;                       // 0x42a12c, name is a guess
};

// Bloons to pop while the screen is open.
class CQuickPlayBloons : public CBasePositionableObject, public CBaseButton {
public:
  bool IsPopping() const;                          // 0x50e39c, name is a guess
  bool IsHeld() const;                             // 0x50e4f4, name is a guess
  void Hide();                                     // 0x50e794, name is a guess
  void Appear();                                   // 0x50f0b4, name is a guess
  virtual void UpdateInput(const float &dt);       // slot 48, name is a guess
};

// The main menu's two virtuals that this calls. What they are in it isn't traced.
struct IMainMenuPause {
  virtual void slot0();  virtual void slot1();  virtual void slot2();  virtual void slot3();  virtual void slot4();
  virtual void slot5();  virtual void slot6();  virtual void slot7();  virtual void slot8();  virtual void slot9();
  virtual void slot10(); virtual void slot11(); virtual void slot12(); virtual void slot13(); virtual void slot14();
  virtual void slot15(); virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
  virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23(); virtual void slot24();
  virtual void slot25();
  virtual void Pause();                            // slot 26, name is a guess
};

struct SDailyChallengeSelectDifficultyPacket : public IScreenData {};

struct SConfirmationScreenData : public IScreenData {
  SConfirmationScreenData(IButtonDelegate *d, std::string a, std::string b)
      : delegate(d), title(b), text(a), unknown40(0), offset(0, 0), unknown4c(0, 0) {}
  virtual ~SConfirmationScreenData() {}            // 0x59a314
  IButtonDelegate *delegate;
  std::string title, text;                         // +0x10
  int unknown40;
  Vec2 offset, unknown4c;
};

class CGameSelectPopup : public CPopupScreenBase {
public:
  CGameSelectPopup(CGameSystemPointers *systems);
  virtual ~CGameSelectPopup();
  virtual void LoadAssets();
  virtual void Init(IScreenData *data);
  virtual void Uninit();
  virtual void Show();
  virtual void OnBack();
  virtual void OnChildScreen(const std::string &name, bool opens);
  virtual void Update(const float &dt);
  virtual void UpdateInput(const float &dt);
  virtual void Draw();
  virtual void SetState(int state);
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);

private:
  void OpenDailyChallenge(int);                    // 0x66225c, name is a guess
  void AskAboutSavedGame(int);                     // 0x661714, name is a guess
  void ShowMessage336(int);                        // 0x6618fc, texts 336 and 337, name is a guess
  void ShowMessage319(int);                        // 0x66206c, texts 319 and 320, name is a guess
  void StartNewGame();                             // 0x660c40, name is a guess
  void AskToResume(int);                           // 0x660a58, name is a guess
  void StartQuickPlay();                           // 0x660450, name is a guess
  bool IsPopping() const { return quickPlay != NULL && (quickPlay->IsHeld() || quickPlay->IsPopping()); }

  CBaseButton *yesButton;                          // +0x400, the names of these buttons are guesses
  CMainButton *playButton, *resumeButton, *coopButton, *missionsButton, *challengeButton, *huntButton, *odysseyButton;
  void *newSashes[2];                              // +0x440
  CBasePositionableObject *unknown450;
  CQuickPlayBloons *quickPlay;                     // +0x458
  int transition;                                  // +0x460, of the bloons
  bool unknown464;
  bool askingToResume;                             // +0x465, name is a guess
};

CGameSelectPopup::CGameSelectPopup(CGameSystemPointers *systems)
    : CPopupScreenBase("GameSelectionScreen", systems), yesButton(NULL), playButton(NULL), resumeButton(NULL), coopButton(NULL),
      missionsButton(NULL), challengeButton(NULL), huntButton(NULL), odysseyButton(NULL), newSashes(), unknown450(NULL),
      quickPlay(NULL), askingToResume(false) {
  flags |= STOPS_INPUT;
}

CGameSelectPopup::~CGameSelectPopup() {}

void CGameSelectPopup::LoadAssets() {
  CPopupScreenBase::LoadAssets();
  StartUsingAsset(CAssetBag::FONT, "oetztype_24_black_stroke");
  StartUsingAsset(CAssetBag::FONT, "main_menu_font");
}

void CGameSelectPopup::Uninit() {
  CPopupScreenBase::Uninit();
  transitions->DeleteTransition(transition);
  if (quickPlay != NULL) {
    delete quickPlay;
    quickPlay = NULL;
  }
}

void CGameSelectPopup::Update(const float &dt) {
  CPopupScreenBase::Update(dt);
  if (quickPlay == NULL) return;
  quickPlay->SetY(transitions->GetValue(transition));
  quickPlay->Update(dt);
  if (quickPlay->IsPopping() && quickPlay->visible) {
    quickPlay->visible = false;
    const std::string save("Game.save");
    if (files->Exists(save, files->policy)) {
      HideAllButtons(std::bind1st(std::mem_fun(&CGameSelectPopup::AskToResume), this));
    } else {
      StartNewGame();
      ClosePopup();
    }
  }
}

void CGameSelectPopup::UpdateInput(const float &dt) {
  CPopupScreenBase::UpdateInput(dt);
  if (popupState == 2 && !IsPopping() && quickPlay != NULL) quickPlay->UpdateInput(dt);
}

void CGameSelectPopup::Draw() {
  CPopupScreenBase::Draw();
  if (quickPlay != NULL) quickPlay->Draw(true);
}

void CGameSelectPopup::Show() {
  CPopupScreenBase::Show();
  reinterpret_cast<IMainMenuPause *>(screens->FindFromSelf("MainMenuScreen"))->Pause();
  if (systems->odyssey->IsEndingSoon() && odysseyButton != NULL) {
    CSprite *sash = odysseyButton->AddSprite(systems->textures->GetSpriteInfoPtr("shared_sheet", "new_sash"), 0, 0, Vec2(25, -25));
    sash->SetScale(0.65f, 0.65f);
    odysseyButton->AddText(fonts->GetFont("oetztype_24_black_stroke"), "!", Vec2(25, -25), kColourWhite);
  }
}

void CGameSelectPopup::AskToResume(int) {
  SConfirmationScreenData data(this, systems->loc->GetText(96, 0), systems->loc->GetText(97, 0));
  Add(CreateScreen("ConfirmationScreen", CScreen::Instance()->device, systems), &data, -1, 0);
}

void CGameSelectPopup::AskAboutSavedGame(int) {
  SConfirmationScreenData data(this, systems->loc->GetText(96, 0), systems->loc->GetText(98, 0));
  Add(CreateScreen("ConfirmationScreen", CScreen::Instance()->device, systems), &data, -1, 0);
}

void CGameSelectPopup::ShowMessage336(int) {
  SConfirmationScreenData data(this, systems->loc->GetText(336, 0), systems->loc->GetText(337, 0));
  data.unknown40 = 1;
  Add(CreateScreen("ConfirmationScreen", CScreen::Instance()->device, systems), &data, -1, 0);
}

void CGameSelectPopup::ShowMessage319(int) {
  SConfirmationScreenData data(this, systems->loc->GetText(319, 0), systems->loc->GetText(320, 0));
  data.unknown40 = 1;
  Add(CreateScreen("ConfirmationScreen", CScreen::Instance()->device, systems), &data, -1, 0);
}

void CGameSelectPopup::OpenDailyChallenge(int) {
  SDailyChallengeSelectDifficultyPacket data;
  Add(CreateScreen("DailyChallengeSelectDifficulty", CScreen::Instance()->device, systems), &data, -1, 0);
}

void CGameSelectPopup::OnBack() {
  CPopupScreenBase::OnBack();
  if (popupState == 2 && !closing && !IsPopping() && children.empty()) {
    SButtonEvent event;
    OnButton(closeButton, event);
  }
}

void CGameSelectPopup::OnChildScreen(const std::string &name, bool opens) {
  if (opens) return;
  if (name != "ConfirmationScreen" || !askingToResume) ShowAllButtons();
  if (quickPlay->IsPopping()) {
    StartQuickPlay();
    quickPlay->Appear();
  }
}

void CGameSelectPopup::SetState(int state) {
  CPopupScreenBase::SetState(state);
  switch (popupState) {
    case 1:
      quickPlay->Appear();
      break;
    case 3:
    case 4:
      quickPlay->Hide();
      break;
    case 5:
      quickPlay->Hide();
      break;
  }
}
