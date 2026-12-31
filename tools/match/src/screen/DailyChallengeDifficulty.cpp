// The menu where the daily challenge's difficulty is picked (CDailyChallengeSelectDifficulty, its name is in the
// binary; member names are ours). Init (0x63ea30) isn't written yet.
// MATCH 0x64142c _ZN31CDailyChallengeSelectDifficulty8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x63e6c8 _ZN31CDailyChallengeSelectDifficultyC2EP19CGameSystemPointers
// MATCH 0x63e79c _ZN31CDailyChallengeSelectDifficultyD2Ev
// MATCH 0x63e810 _ZN31CDailyChallengeSelectDifficultyD0Ev
// MATCH 0x63e894 _ZN31CDailyChallengeSelectDifficulty3vf2Ev
// MATCH 0x641374 _ZN31CDailyChallengeSelectDifficulty4vf19Ev
// MATCH 0x641378 _ZN31CDailyChallengeSelectDifficulty15UpdateFixedStepERKf
// MATCH 0x64137c _ZN31CDailyChallengeSelectDifficulty4vf18ERK9STimeStep
// MATCH 0x641380 _ZN31CDailyChallengeSelectDifficulty6UninitEv
// MATCH 0x6413d4 _ZN31CDailyChallengeSelectDifficulty4vf10Ev
// MATCH 0x64172c _ZN31CDailyChallengeSelectDifficulty4OpenEi
// MATCH 0x64187c _ZThn392_N31CDailyChallengeSelectDifficulty8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x641884 _ZN25SDailyChallengeScreenDataD0Ev
#define FILE_NAME "$BUILD/JSON_Read.h"  // see BUILD in match.py
#include "track_selection.h"

void ResetPopupPause();                             // 0x6a5e30, name is a guess

struct SDailyChallengeScreenData : public IScreenData {
  SDailyChallengeScreenData(int difficulty) : difficulty(difficulty) {}
  int difficulty;                                  // +0x8
};

class CDailyChallengeSelectDifficulty : public CPopupScreenBase {
public:
  CDailyChallengeSelectDifficulty(CGameSystemPointers *systems);  // 0x63e6c8
  virtual ~CDailyChallengeSelectDifficulty();      // 0x63e79c
  virtual void vf2();                              // 0x63e894, loads the fonts
  virtual void Init(IScreenData *data);            // 0x63ea30
  virtual void Uninit();                           // 0x641380
  virtual void vf10();                             // 0x6413d4, the back key
  virtual void UpdateFixedStep(const float &dt) { CPopupScreenBase::UpdateFixedStep(dt); }  // 0x641378
  virtual void vf18(const STimeStep &step) { CPopupScreenBase::vf18(step); }  // 0x64137c
  virtual void vf19() { CPopupScreenBase::vf19(); }  // 0x641374
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x64142c
  void Open(int difficulty);                       // 0x64172c, name is a guess

  int picked;                                      // +0x400, name is a guess
  void *unknown408, *unknown410, *unknown418, *unknown420;
  std::vector<int> transitions;                    // +0x428
};

CDailyChallengeSelectDifficulty::CDailyChallengeSelectDifficulty(CGameSystemPointers *systems)
    : CPopupScreenBase("DailyChallengeSelectDifficultyScreen", systems), picked(4), unknown408(NULL), unknown410(NULL),
      unknown418(NULL), unknown420(NULL) {
  flags |= 8;
}

CDailyChallengeSelectDifficulty::~CDailyChallengeSelectDifficulty() {}

void CDailyChallengeSelectDifficulty::vf2() {
  StartUsingAsset(CAssetBag::FONT, "oetztype_30_black_stroke");
  StartUsingAsset(CAssetBag::FONT, "oetztype_30");
  StartUsingAsset(CAssetBag::FONT, "oetztype_24_black_stroke");
  StartUsingAsset(CAssetBag::FONT, "oetztype_22_black_stroke");
}

void CDailyChallengeSelectDifficulty::Uninit() {
  CPopupScreenBase::Uninit();
  for (unsigned i = 0; i < transitions.size(); ++i) sequencer->DeleteTransition(transitions[i]);
}

void CDailyChallengeSelectDifficulty::vf10() {
  CBaseScreen::vf10();
  if (screenCount == 0 && popupState == 2 && !closing) {
    SButtonEvent event;
    OnButton(closeButton, event);
  }
}

void CDailyChallengeSelectDifficulty::OnButton(CBaseButton *button, const SButtonEvent &event) {
  const std::string &name = button->name;
  if (name == "DailyChallengeSelectDiffiulty_Close") {
    touch->Reset();
    ClosePopup();
  }
  if (name == "EasyChallenge") {
    HideAllButtons(boost::function1<void, int>());
    Open(0);
  }
  if (name == "MediumChallenge") {
    HideAllButtons(boost::function1<void, int>());
    Open(1);
  }
  if (name == "HardChallenge") {
    HideAllButtons(boost::function1<void, int>());
    Open(2);
  }
  if (name == "ImpoppableChallenge") {
    HideAllButtons(boost::function1<void, int>());
    Open(3);
  }
}

void CDailyChallengeSelectDifficulty::Open(int difficulty) {
  SDailyChallengeScreenData *challenge = new SDailyChallengeScreenData(difficulty);
  STransitionScreenData data;
  data.screen = GetScreenForParadigm("DailyChallengeScreen", CScreen::Instance()->device, systems);
  data.data = challenge;
  data.unknown20 = dynamic_cast<ITransitionLoader *>(data.screen);
  screens->Add(new CTransitionScreen(systems), &data, -1, 0);
  ResetPopupPause();
}
