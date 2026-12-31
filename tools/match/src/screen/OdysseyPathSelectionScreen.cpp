// Where the player picks one of the three paths of an odyssey and sees how far they are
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
// MATCH 0x69e6fc _ZN27COdysseyPathSelectionScreen4vf10Ev
// MATCH 0x69e8f0 _ZN9CObserverI16CPressedMapEventE7ReceiveEP6IEventPb
// MATCH 0x69e930 _ZN9CObserverI16CPressedMapEventE11ManagerGoneEv
// MATCH 0x69e938 _ZN9CObserverI16CPressedMapEventE2OnEPS0_
// MATCH 0x69e9f0 _ZN9CObserverI16CPressedMapEventED2Ev
// MATCH 0x69ea2c _ZN9CObserverI16CPressedMapEventED0Ev
// MATCH 0x69ea68 _ZN9CObserverI16CPressedMapEventE2OnEPS0_Pb
#define FILE_NAME "$BUILD/JSON_Read.h"  // see BUILD in match.py
#include "track_selection.h"

struct SButtonEvent;
class COdysseyPathDisplay;
class CPressedMapEvent : public IEvent {
public:
  int map;                                         // +0x8
};
// The panel about the tapped map.
class COdysseyInfoPanel : public CBasePositionableObject {
public:
  void DrawOverlay();                              // 0x502634, name is a guess
  void UpdateTouches(const STimeStep &step);       // 0x501d68
};
class COdysseyResultsPanel : public CBasePositionableObject {
public:
  void Collect(const STimeStep &step);             // 0x5076a8, the step isn't used
};
struct SOdysseyState {
  int rankRequired;
  int state;                                       // +0x4, above 0 = an odyssey is under way
};
// What the confirmation before going on is given.
class COdysseyContinueData : public IScreenData {
public:
  COdysseyContinueData() : unknown8(false), unknown9(false), unknown10(NULL) {}
  bool unknown8, unknown9;
  void *unknown10;
};

class COdysseyPathSelectionScreen : public CBloonsBaseScreen,
                                    public IButtonDelegate,
                                    public CObserver<CPressedMapEvent> {
public:
  COdysseyPathSelectionScreen(CGameSystemPointers *systems);  // 0x69a824
  virtual ~COdysseyPathSelectionScreen();          // 0x69a94c
  virtual void Uninit();                           // 0x69ce28
  virtual void vf10();                             // 0x69e6fc, the back key
  virtual void vf18(const STimeStep &step);        // 0x69ceb4
  virtual void vf19();                             // 0x69aae0, draws
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x69d430
  virtual void On(CPressedMapEvent *event, bool *stop);

  COdysseyContinueData continueData;               // +0x208
  CBasePositionableObject *path;                   // +0x220, the list of maps
  bool unknown228;
  int unknown22c;
  bool busy, unknown231;                           // +0x230
  CSpriteButton *back, *start, *restart;           // +0x238
  CSpriteButton *left, *right;                     // +0x250
  COdysseyInfoPanel *info;                         // +0x260
  COdysseyResultsPanel *results;                   // +0x268
  boost::shared_ptr<CFont> font;                   // +0x270
  int selected;                                    // +0x280
  SOdysseyState *odyssey;                          // +0x288
  int unknown290, unknown294;                      // +0x290
  float unknown298;                                // +0x298
};

COdysseyPathSelectionScreen::COdysseyPathSelectionScreen(CGameSystemPointers *systems)
    : CBloonsBaseScreen("OdysseyPathScreen", systems), path(NULL), unknown228(false), unknown22c(0), busy(false),
      unknown231(false), back(NULL), start(NULL),
      restart(NULL), left(NULL), right(NULL), info(NULL), results(NULL), selected(-1), odyssey(reinterpret_cast<SOdysseyState *>(systems->hunt)),
      unknown290(0), unknown294(-1), unknown298(0) {}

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
  if (path) path->Draw(1);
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
  CBloonsBaseScreen::Uninit();
  Delete(path);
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

void COdysseyPathSelectionScreen::vf10() {
  CBloonsBaseScreen::vf10();
  if (screenCount) return;
  if (screens->FindBelow("LoadingScreen")) return;
  SButtonEvent event;
  OnButton(back, event);
}
