// The Bloonvasion event's screen (CBloonvasionScreen, its name is in the binary; member names are ours).
// NEAR 0x605fb4 _ZN18CBloonvasionScreen3vf2Ev
// Init (0x6061ac), AddRewardIcons (0x608680) and the functions that fill the screen aren't written yet.
// NEAR  0x605cd0 _ZN18CBloonvasionScreenC2EP19CGameSystemPointers
// MATCH 0x605e6c _ZN18CBloonvasionScreenD2Ev
// MATCH 0x605f30 _ZThn392_N18CBloonvasionScreenD1Ev
// MATCH 0x605f38 _ZThn1024_N18CBloonvasionScreenD1Ev
// MATCH 0x605f40 _ZThn1040_N18CBloonvasionScreenD1Ev
// MATCH 0x605f48 _ZN18CBloonvasionScreenD0Ev
// MATCH 0x605f60 _ZThn392_N18CBloonvasionScreenD0Ev
// MATCH 0x605f7c _ZThn1024_N18CBloonvasionScreenD0Ev
// MATCH 0x605f98 _ZThn1040_N18CBloonvasionScreenD0Ev
// MATCH 0x608678 _ZN18CBloonvasionScreen6UninitEv
// MATCH 0x60867c _ZN18CBloonvasionScreen3vf5Ev
// MATCH 0x609324 _ZN18CBloonvasionScreen4vf10Ev
// MATCH 0x609338 _ZN18CBloonvasionScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x60995c _ZThn392_N18CBloonvasionScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x609964 _ZN18CBloonvasionScreen4vf18ERK9STimeStep
// MATCH 0x609968 _ZN18CBloonvasionScreen15UpdateFixedStepERKf
// MATCH 0x609f50 _ZN18CBloonvasionScreen2OnEP29CBloonvasionEventChangedEventPb
// MATCH 0x609f80 _ZThn1024_N18CBloonvasionScreen2OnEP29CBloonvasionEventChangedEventPb
// MATCH 0x609fc0 _ZN18CBloonvasionScreen2OnEP27CBloonvasionDayChangedEventPb
// MATCH 0x609ff0 _ZThn1040_N18CBloonvasionScreen2OnEP27CBloonvasionDayChangedEventPb
// MATCH 0x60a030 _ZN9CObserverI29CBloonvasionEventChangedEventE7ReceiveEP6IEventPb
// MATCH 0x60a070 _ZN9CObserverI29CBloonvasionEventChangedEventE11ManagerGoneEv
// MATCH 0x60a078 _ZN9CObserverI29CBloonvasionEventChangedEventE2OnEPS0_
// MATCH 0x60a07c _ZN9CObserverI27CBloonvasionDayChangedEventE7ReceiveEP6IEventPb
// MATCH 0x60a0bc _ZN9CObserverI27CBloonvasionDayChangedEventE11ManagerGoneEv
// MATCH 0x60a0c4 _ZN9CObserverI27CBloonvasionDayChangedEventE2OnEPS0_
// MATCH 0x60a134 _ZN9CObserverI29CBloonvasionEventChangedEventED2Ev
// MATCH 0x60a170 _ZN9CObserverI29CBloonvasionEventChangedEventED0Ev
// MATCH 0x60a1ac _ZN9CObserverI29CBloonvasionEventChangedEventE2OnEPS0_Pb
// MATCH 0x60a1b8 _ZN9CObserverI27CBloonvasionDayChangedEventED2Ev
// MATCH 0x60a1f4 _ZN9CObserverI27CBloonvasionDayChangedEventED0Ev
// MATCH 0x60a230 _ZN9CObserverI27CBloonvasionDayChangedEventE2OnEPS0_Pb
#define FILE_NAME "$BUILD/JSON_Read.h"  // see BUILD in match.py
#include "track_selection.h"

class GameTime;
class CTransitionHelper {
public:
  CTransitionHelper(CTransitions *transitions, const std::string &name, CEventManager *events);  // 0x85e308
  ~CTransitionHelper();                            // 0x85e3d0
  void Process(const GameTime &time);              // 0x85f128
  char pad0[0x60];
};

// Names of the fonts the screen loads.
extern const std::string kBloonvasionFont1, kBloonvasionFont2, kBloonvasionFont3;  // 0xbc2360, 0xbc2378, 0xbc2390
extern const std::string kBloonvasionFont4, kBloonvasionFont5, kBloonvasionFont6;  // 0xbc23b0, 0xbc23d0, 0xbc23f0

CBloonvasionScreen::CBloonvasionScreen(CGameSystemPointers *s)
    : CPopupScreenBase("CBloonvasionScreen", s), manager(s->bloonvasion), profile(s->profile), day(NULL), rewards(NULL),
      clock(NULL), unknown450(NULL), unknown458(NULL), unknown460(NULL), clockEnd(0), unknown484(-1), unknown488(-1) {
  flags |= 8;
  unknown1fc = true;
  unknown1fd = true;
  helper = new CTransitionHelper(s->sequencer, "CBloonvasionScreen", NULL);
}

CBloonvasionScreen::~CBloonvasionScreen() {
  if (helper) {
    delete helper;
    helper = NULL;
  }
}

void CBloonvasionScreen::vf2() {
  CPopupScreenBase::vf2();
  StartUsingAsset(CAssetBag::FONT, kBloonvasionFont1);
  StartUsingAsset(CAssetBag::FONT, kBloonvasionFont2);
  StartUsingAsset(CAssetBag::FONT, kBloonvasionFont3);
  StartUsingAsset(CAssetBag::FONT, kBloonvasionFont4);
  StartUsingAsset(CAssetBag::FONT, kBloonvasionFont5);
  StartUsingAsset(CAssetBag::FONT, kBloonvasionFont6);
  StartUsingAsset(CAssetBag::TEXTURE, "newshared");
  StartUsingAsset(CAssetBag::TEXTURE, "shared_sheet");
  StartUsingAsset(CAssetBag::TEXTURE, "prize_sheet");
  StartUsingAsset(CAssetBag::TEXTURE, "quest_icons");
}

void CBloonvasionScreen::vf10() {
  if (popupState == 2) ClosePopup();
}

void CBloonvasionScreen::UpdateFixedStep(const float &dt) {
  static float seconds;  // since the times were written
  CPopupScreenBase::UpdateFixedStep(dt);
  helper->Process(reinterpret_cast<const GameTime &>(dt));
  manager->Update(dt);
  seconds += dt;
  if (seconds > 1) {
    seconds = 0;
    UpdateTimes();
  }
  if (popupState == 2) {
    CSpriteTimeline *animation = clock->animation;
    if (clockEnd > animation->time && !animation->IsPlaying()) {
      animation->Play(false);
      clock->animation->LoopChildren(true);
    }
    if (clock->animation->time >= clockEnd) clock->animation->StopAll();
    if (!manager->isRunning) ClosePopup();
  }
}

void CBloonvasionScreen::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (button == closeButton) ClosePopup();
  if (button->name == "play" && manager->GetSecondsToNextTry() <= 0) {
    systems->bloonvasion->CacheCurrentPrizes();
    Play();
  }
}

void CBloonvasionScreen::On(CBloonvasionEventChangedEvent *event, bool *stop) { Refresh(); }

void CBloonvasionScreen::On(CBloonvasionDayChangedEvent *event, bool *stop) { Refresh(); }
