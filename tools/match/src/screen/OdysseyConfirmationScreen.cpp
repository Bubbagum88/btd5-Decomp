// The odyssey's "are you sure" pop-up (COdysseyConfirmationScreen, its name is in the binary; member names are
// NEAR 0x699bdc _ZN26COdysseyConfirmationScreen4vf10Ev
// ours). Init (0x69954c) isn't written yet.
// MATCH 0x699268 _ZN26COdysseyConfirmationScreenC2EP19CGameSystemPointers
// MATCH 0x69932c _ZN26COdysseyConfirmationScreenD2Ev
// MATCH 0x6993b0 _ZThn392_N26COdysseyConfirmationScreenD1Ev
// MATCH 0x699434 _ZN26COdysseyConfirmationScreenD0Ev
// MATCH 0x6994c0 _ZThn392_N26COdysseyConfirmationScreenD0Ev
// MATCH 0x699bd4 _ZN26COdysseyConfirmationScreen4vf18ERK9STimeStep
// MATCH 0x699bd8 _ZN26COdysseyConfirmationScreen15UpdateFixedStepERKf
// MATCH 0x699c30 _ZN26COdysseyConfirmationScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x699c78 _ZThn392_N26COdysseyConfirmationScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
#define FILE_NAME "$BUILD/JSON_Read.h"  // see BUILD in match.py
#include "track_selection.h"

class COdysseyConfirmationScreen : public CPopupScreenBase {
public:
  COdysseyConfirmationScreen(CGameSystemPointers *systems);  // 0x699268
  virtual ~COdysseyConfirmationScreen();           // 0x69932c
  virtual void Init(IScreenData *data);            // 0x69954c
  virtual void vf10();                             // 0x699bdc, the back key
  virtual void UpdateFixedStep(const float &dt) { CPopupScreenBase::UpdateFixedStep(dt); }  // 0x699bd8
  virtual void vf18(const STimeStep &step) { CPopupScreenBase::vf18(step); }  // 0x699bd4
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x699c30

  boost::shared_ptr<CFont> font;                   // +0x400
  void *unknown410;
  CMainButton *yes, *no;                           // +0x418
  IButtonDelegate *delegate;                       // +0x428
  float unknown430[8];                             // +0x430
};

COdysseyConfirmationScreen::COdysseyConfirmationScreen(CGameSystemPointers *systems)
    : CPopupScreenBase("OdysseyConfirmationScreen", systems), unknown410(NULL), yes(NULL), no(NULL), delegate(NULL) {
  flags |= 8;
}

COdysseyConfirmationScreen::~COdysseyConfirmationScreen() {}

void COdysseyConfirmationScreen::vf10() {
  if (popupState == 2) {
    SButtonEvent event;
    if (no)
      OnButton(no, event);
    else
      OnButton(yes, event);
  }
}

void COdysseyConfirmationScreen::OnButton(CBaseButton *button, const SButtonEvent &event) {
  ClosePopup();
  if (delegate) delegate->OnButton(button, event);
}
