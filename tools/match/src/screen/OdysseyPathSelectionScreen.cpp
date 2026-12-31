// Where the player picks one of the three paths of an odyssey and sees how far they are
// NEAR 0x69cf7c _ZN27COdysseyPathSelectionScreen15UpdateFixedStepERKf
// NEAR 0x69d430 _ZN27COdysseyPathSelectionScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// NEAR 0x69ded8 _ZN27COdysseyPathSelectionScreen8StartRunEv
// (COdysseyPathSelectionScreen, its name is in the binary; member names are ours). Init isn't written yet.
// NEAR  0x69a824 _ZN27COdysseyPathSelectionScreenC2EP19CGameSystemPointers
// MATCH 0x69a94c _ZN27COdysseyPathSelectionScreenD2Ev
// MATCH 0x69aa80 _ZThn392_N27COdysseyPathSelectionScreenD1Ev
// MATCH 0x69aa88 _ZThn504_N27COdysseyPathSelectionScreenD1Ev
// MATCH 0x69aa90 _ZN27COdysseyPathSelectionScreenD0Ev
// MATCH 0x69aaa8 _ZThn392_N27COdysseyPathSelectionScreenD0Ev
// MATCH 0x69aac4 _ZThn504_N27COdysseyPathSelectionScreenD0Ev
// MATCH 0x69aae0 _ZN27COdysseyPathSelectionScreen4vf19Ev
// MATCH 0x69ce28 _ZN27COdysseyPathSelectionScreen6UninitEv
// NEAR  0x69ceb4 _ZN27COdysseyPathSelectionScreen4vf18ERK9STimeStep
// MATCH 0x69dd84 _ZN27COdysseyPathSelectionScreen11ContinueRunEv
// MATCH 0x69e12c _ZN27COdysseyPathSelectionScreen8ResetRunEv
// MATCH 0x69e2c8 _ZN27COdysseyPathSelectionScreen6NewRunEv
// MATCH 0x69e6f4 _ZThn392_N27COdysseyPathSelectionScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x69e6fc _ZN27COdysseyPathSelectionScreen4vf10Ev
// MATCH 0x69e7bc _ZN30SOdysseyConfirmationScreenDataD2Ev
// MATCH 0x69e8f0 _ZN9CObserverI16CPressedMapEventE7ReceiveEP6IEventPb
// MATCH 0x69e930 _ZN9CObserverI16CPressedMapEventE11ManagerGoneEv
// MATCH 0x69e938 _ZN9CObserverI16CPressedMapEventE2OnEPS0_
// MATCH 0x69e93c _ZN30SOdysseyConfirmationScreenDataD0Ev
// MATCH 0x69e9f0 _ZN9CObserverI16CPressedMapEventED2Ev
// MATCH 0x69ea2c _ZN9CObserverI16CPressedMapEventED0Ev
// MATCH 0x69ea68 _ZN9CObserverI16CPressedMapEventE2OnEPS0_Pb
// MATCH 0x6006e8 _ZN20COdysseyContinueDataD0Ev
#define FILE_NAME "$BUILD/JSON_Read.h"  // see BUILD in match.py
#include "track_selection.h"
#include "analytics.h"

struct SButtonEvent;
class COdysseyPathDisplay;
class CPressedMapEvent : public IEvent {
public:
  int map;                                         // +0x8
};
// The panel about the tapped map.
class COdysseyInfoPanel : public CBasePositionableObject {
public:
  bool IsBusy();                                   // 0x501f9c, the names are guesses
  void SetShown(bool on);                          // 0x5025e4
  void SetLocked(bool on);                         // 0x502648
  bool IsMoving();                                 // 0x502624
  void Hide();                                     // 0x5005e4
  void Fill();                                     // 0x500730
  void Show();                                     // 0x501fb4
  void Refill();                                   // 0x50236c
  void DrawOverlay();                              // 0x502634, name is a guess
  char padc8[0x250 - 0xc8];
  bool scrolled;                                   // +0x250, the name is a guess
  void UpdateTouches(const STimeStep &step);       // 0x501d68
};
class COdysseyResultsPanel : public CBasePositionableObject {
public:
  void Collect(const STimeStep &step);             // 0x5076a8, the step isn't used
  void Begin();                                    // 0x50776c
  char padc8[0x145 - 0xc8];
  bool started, done;                              // +0x145, Begin sets the first
};
// What of the odyssey's manager the screen uses.
class COdysseyManager {
public:
  void SetPath(int path);                          // 0x427cc0
  SGameScreenPacket *BuildGamePacket();            // 0x427db8
  void Track(std::string name);                    // 0x42745c
  void Reset();                                    // 0x42859c
  void Start();                                    // 0x42641c
  void OnMapWon();                                 // 0x427cf8
  int rankRequired;
  int state;                                       // +0x4, above 0 = an odyssey is under way
  char pad8[0x2c0 - 0x8];
  int sessions;                                    // +0x2c0
};
// What the confirmation before going on is given.
class COdysseyContinueData : public IScreenData {
public:
  COdysseyContinueData() : unknown8(false), unknown9(false), unknown10(NULL) {}
  bool unknown8, unknown9;
  void *unknown10;
};

struct SOdysseyConfirmationScreenData : public IScreenData {
  explicit SOdysseyConfirmationScreenData(IButtonDelegate *d) : delegate(d) {}
  virtual ~SOdysseyConfirmationScreenData() {}
  IButtonDelegate *delegate;
  std::string text, title;                         // +0x10, which is which is a guess
  boost::shared_ptr<CFont> font;                   // +0x40
};

class COdysseyPathSelectionScreen : public CBloonsBaseScreen,
                                    public IButtonDelegate,
                                    public CObserver<CPressedMapEvent> {
public:
  COdysseyPathSelectionScreen(CGameSystemPointers *systems);  // 0x69a824
  virtual ~COdysseyPathSelectionScreen();          // 0x69a94c
  virtual void Uninit();                           // 0x69ce28
  virtual void vf10();                             // 0x69e6fc, the back key
  virtual void UpdateFixedStep(const float &dt);   // 0x69cf7c
  virtual void vf18(const STimeStep &step);        // 0x69ceb4
  virtual void vf19();                             // 0x69aae0, draws
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x69d430
  virtual void On(CPressedMapEvent *event, bool *stop);
  void ContinueRun();                              // 0x69dd84, these four names are guesses
  void StartRun();                                 // 0x69ded8
  void ResetRun();                                 // 0x69e12c
  void NewRun();                                   // 0x69e2c8
  void Choose(int path) {
    if (path < 0)
      path = 2;
    else if (path > 2)
      path = 0;
    ++changes;
    wanted = path;
    info->Refill();
  }

  COdysseyContinueData continueData;               // +0x208
  CBuildingName *title;                            // +0x220, the sign at the top
  bool unknown228;
  int unknown22c;
  bool busy, shownUnderWay;                        // +0x230
  CSpriteButton *back, *start, *restart;           // +0x238
  CSpriteButton *left, *right;                     // +0x250
  COdysseyInfoPanel *info;                         // +0x260
  COdysseyResultsPanel *results;                   // +0x268
  boost::shared_ptr<CFont> font;                   // +0x270
  int selected;                                    // +0x280
  COdysseyManager *odyssey;                          // +0x288
  bool finished, collecting, collected, refresh;   // +0x290, names are guesses
  int wanted;                                      // +0x294, the path tapped, -1 = none
  int changes;                                     // +0x298, how often another path was picked
};

COdysseyPathSelectionScreen::COdysseyPathSelectionScreen(CGameSystemPointers *systems)
    : CBloonsBaseScreen("OdysseyPathScreen", systems), title(NULL), unknown228(false), unknown22c(0), busy(false),
      shownUnderWay(false), back(NULL), start(NULL),
      restart(NULL), left(NULL), right(NULL), info(NULL), results(NULL), selected(-1), odyssey(reinterpret_cast<COdysseyManager *>(systems->hunt)),
      changes(0) {
  finished = false;
  collecting = false;
  collected = false;
  refresh = false;
  wanted = -1;
}

COdysseyPathSelectionScreen::~COdysseyPathSelectionScreen() {}

void COdysseyPathSelectionScreen::vf19() {
  if (info) {
    info->Draw(1);
    if (info) info->DrawOverlay();
  }
  if (results) results->Draw(1);
  if (start) start->Draw(1);
  if (restart) restart->Draw(1);
  if (back) back->Draw(1);
  if (title) title->Draw(1);
  if (left) left->Draw(1);
  if (right) right->Draw(1);
}

template <class T> static inline void Delete(T *&object) {
  if (object) {
    delete object;
    object = NULL;
  }
}

void COdysseyPathSelectionScreen::Uninit() {
  CBaseScreen::Uninit();
  Delete(title);
  Delete(left);
  Delete(info);
  Delete(back);
  Delete(right);
}

void COdysseyPathSelectionScreen::vf18(const STimeStep &step) {
  if (busy) return;
  if (odyssey->state > 0) {
    if (right) right->UpdateTouches(step.seconds);
  } else {
    if (start) start->UpdateTouches(step.seconds);
    if (restart) restart->UpdateTouches(step.seconds);
  }
  if (back) back->UpdateTouches(step.seconds);
  if (left) left->UpdateTouches(step.seconds);
  if (info) info->UpdateTouches(step);
  if (results) results->Collect(step);
}

void COdysseyPathSelectionScreen::UpdateFixedStep(const float &dt) {
  CBaseScreen::UpdateFixedStep(dt);
  if (!info) return;
  if (!systems->profile->HasSeen(name)) {
    systems->profile->SetViewedScreenHelp(name, true);
    systems->profile->SaveTo(files, true, true);
    SConfirmationScreenData data(this);
    data.title = systems->loc->GetText(321, 0);
    data.text = systems->loc->GetText(322, 0);
    data.unknown40 = 1;
    data.x44 = 0;
    data.y44 = 70;
    data.x4c = 0;
    data.y4c = -40;
    Add(GetScreenForParadigm("ConfirmationScreen", CScreen::Instance()->device, systems), &data, -7, 0);
  }
  if (!shownUnderWay && !screens->Find("LoadingScreen")) {
    shownUnderWay = true;
    title->SetName(loc->GetText(291, 0));
    title->SetColour(CColour::kWhite, 0);
    title->Show();
    info->Show();
  }
  if (wanted != -1 && wanted != selected && !info->IsBusy()) {
    selected = wanted;
    if (odyssey->state <= 0) odyssey->SetPath(wanted);
    info->Hide();
    info->Fill();
    info->Show();
  }
  if (refresh) {
    refresh = false;
    info->SetShown(true);
    info->SetLocked(true);
  }
  if (finished && !collected && !info->IsMoving()) {
    if (collecting) {
      collected = true;
      results->Begin();
    } else if (!info->IsBusy()) {
      info->SetShown(false);
      collecting = true;
    }
  }
  if (collected && results && results->done) info->SetLocked(false);
  if (title) title->Update(dt);
  if (back) back->Update(dt);
  if (start) start->Update(dt);
  if (restart) restart->Update(dt);
  if (left) left->Update(dt);
  if (right) right->Update(dt);
  if (info) info->Update(dt);
  if (results) results->Update(dt);
}

void COdysseyPathSelectionScreen::vf10() {
  CBloonsBaseScreen::vf10();
  if (screenCount) return;
  if (screens->FindBelow("LoadingScreen")) return;
  SButtonEvent event;
  OnButton(back, event);
}

void COdysseyPathSelectionScreen::OnButton(CBaseButton *button, const SButtonEvent &event) {
  const std::string &name = button->name;
  if (name == "Home") {
    if (odyssey->state <= 0 && info) {
      CTracking *tracking = CTracking::Get();
      CTrackingEvent report("OdysseySelection");
      tracking->Send(report << "Started" << "false" << "PathChange" << changes << "PathScroll" << info->scrolled, true, 0, 2);
    }
    STransitionScreenData data;
    data.screen = GetScreenForParadigm("MainMenuScreen", CScreen::Instance()->device, systems);
    screens->Add(new CTransitionScreen(systems), &data, 5, 0);
  } else if (name == "Back") {
    STransitionScreenData data;
    data.screen = GetScreenForParadigm("MainMenuScreen", CScreen::Instance()->device, systems);
    screens->Add(new CTransitionScreen(systems), &data, 5, 0);
  } else if (name == "Next") {
    if (!info->IsBusy()) Choose(selected + 1);
  } else if (name == "Prev") {
    if (!info->IsBusy()) Choose(selected - 1);
  } else if (name == "Continue") {
    if (odyssey->state > 0)
      ContinueRun();
    else
      StartRun();
  } else if (name == "Reset") {
    std::string message("");
    message = systems->loc->GetText(324, 0);
    SConfirmationScreenData data(this);
    data.title = systems->loc->GetText(323, 0);
    data.text = message.c_str();
    data.unknown40 = 0;
    data.x44 = 0;
    data.y44 = 10;
    data.x4c = 0;
    data.y4c = -20;
    Add(GetScreenForParadigm("ConfirmationScreen", CScreen::Instance()->device, systems), &data, -7, 0);
  } else if (name == "ConfirmOk") {
    if (!info) {
      STransitionScreenData data;
      data.screen = GetScreenForParadigm("MainMenuScreen", CScreen::Instance()->device, systems);
      screens->Add(new CTransitionScreen(systems), &data, 5, 0);
    }
  } else if (name == "ConfirmYes") {
    if (odyssey->state > 0)
      ResetRun();
    else
      NewRun();
  }
}

void COdysseyPathSelectionScreen::ContinueRun() {
  if (!continueData.unknown8) ++odyssey->sessions;
  SGameScreenPacket *packet = odyssey->BuildGamePacket();
  packet->mode = 4;
  STransitionScreenData data;
  data.screen = GetScreenForParadigm("GameScreen", CScreen::Instance()->device, systems);
  data.data = packet;
  data.unknown20 = dynamic_cast<ITransitionLoader *>(data.screen);
  screens->Add(new CTransitionScreen(systems), &data, -1, 0);
}

void COdysseyPathSelectionScreen::ResetRun() {
  odyssey->Track("OdysseyReset");
  odyssey->Reset();
  odyssey->Start();
  STransitionScreenData data;
  data.screen = GetScreenForParadigm("OdysseyPathSelectionScreen", CScreen::Instance()->device, systems);
  screens->Add(new CTransitionScreen(systems), &data, 5, 0);
}

void COdysseyPathSelectionScreen::StartRun() {
  SOdysseyConfirmationScreenData data(this);
  data.title = systems->loc->GetText(311, NULL);
  data.text = systems->loc->GetText(312, NULL);
  data.font = font;
  Add(GetScreenForParadigm("OdysseyConfirmationScreen", CScreen::Instance()->device, systems), &data, -7, 0);
}

void COdysseyPathSelectionScreen::NewRun() {
  odyssey->Track("OdysseyStart");
  if (info)
    CTracking::Get()->Send(CTrackingEvent("OdysseySelection") << "Started" << "true" << "PathChange" << changes
                               << "PathScroll" << info->scrolled,
                           true, 0, 2);
  odyssey->OnMapWon();
  systems->profile->SaveTo(files, true, true);
  SGameScreenPacket *packet = odyssey->BuildGamePacket();
  packet->mode = 4;
  STransitionScreenData data;
  data.screen = GetScreenForParadigm("GameScreen", CScreen::Instance()->device, systems);
  data.data = packet;
  data.unknown20 = dynamic_cast<ITransitionLoader *>(data.screen);
  screens->Add(new CTransitionScreen(systems), &data, -1, 0);
}
