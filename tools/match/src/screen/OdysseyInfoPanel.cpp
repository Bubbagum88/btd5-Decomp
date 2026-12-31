// The panel beside the odyssey's path (COdysseyInfoPanel, its name is in the binary; member names are ours).
// NEAR 0x501a64 _ZN17COdysseyInfoPanel6UpdateERKf
// Only the small methods are written; the constructor (0x4ff294), Build (0x4ffe6c), Fill (0x500730) and others aren't.
// MATCH 0x4ffd7c _ZN17COdysseyInfoPanel5ClearEv
// MATCH 0x501034 _ZN17COdysseyInfoPanelD2Ev
// MATCH 0x50116c _ZN17COdysseyInfoPanelD0Ev
// MATCH 0x501f9c _ZNK17COdysseyInfoPanel6IsBusyEv
// MATCH 0x5025e4 _ZN17COdysseyInfoPanel8SetShownEb
// MATCH 0x5025f8 _ZN17COdysseyInfoPanel8ParkListEv
// MATCH 0x502624 _ZN17COdysseyInfoPanel10UpdateListEv
// MATCH 0x502634 _ZN17COdysseyInfoPanel11DrawOverlayEv
// MATCH 0x502648 _ZN17COdysseyInfoPanel9SetLockedEb
// MATCH 0x5026e0 _ZN17COdysseyInfoPanel10PlaceSignsEv
#define FILE_NAME "$BUILD/JSON_Read.h"  // see BUILD in match.py
#include "game_screen.h"

// The list of maps beside the panel (COdysseyPathDisplay), only what the panel calls.
class COdysseyPathDisplay : public CBasePositionableObject {
public:
  bool IsStopped() const;                          // 0x505470, name is a guess
  void SetDimmed(bool on);                         // 0x504fac, name is a guess
  void RefreshEnd();                               // 0x505074, name is a guess
};

class COdysseyInfoPanel : public CBasePositionableObject {
public:
  virtual ~COdysseyInfoPanel();                    // 0x501034
  virtual void Update(const float &dt);            // 0x501a64
  void Clear();                                    // 0x4ffd7c
  void UpdateItems();                              // 0x501184, name is a guess
  bool IsBusy() const;                             // 0x501f9c
  void SetShown(bool on);                          // 0x5025e4
  void ParkList();                                 // 0x5025f8, name is a guess
  void UpdateList();                               // 0x502624, name is a guess
  void DrawOverlay();                              // 0x502634
  void SetLocked(bool delayed);                    // 0x502648
  void PlaceSigns();                               // 0x5026e0, name is a guess

  CGameSystemPointers *systems;                    // +0xc8
  char padd0[0xe8 - 0xd0];
  boost::shared_ptr<CFont> font, smallFont;        // +0xe8
  CBasePositionableObject *back, *list;            // +0x108
  CBasePositionableObject *overlay, *unknown120;   // +0x118
  CBasePositionableObject *reward, *rewardText;    // +0x128
  CBasePositionableObject *topSign;                // +0x138
  CBasePositionableObject *unknown140, *glow, *unknown150;  // +0x140
  CBasePositionableObject *pulse;                  // +0x158
  CBasePositionableObject *ribbon, *stamp, *shade;  // +0x160
  CBasePositionableObject *bottomSign;             // +0x178
  char pad180[0x198 - 0x180];
  COdysseyPathDisplay *path;                       // +0x198
  char pad1a0[0x1b8 - 0x1a0];
  CTextObject *locked;                             // +0x1b8
  char pad1c0[0x1e8 - 0x1c0];
  std::vector<CBasePositionableObject *> items;    // +0x1e8
  char pad200[0x21d - 0x200];
  bool sliding;                                    // +0x21d
  char pad21e[0x228 - 0x21e];
  int state;                                       // +0x228
  char pad22c[0x230 - 0x22c];
  std::vector<int> itemMoves;                      // +0x230
  int move;                                        // +0x248
  int lockedFade;                                  // +0x24c
  bool scrolled;                                   // +0x250
};

// Over, or nothing left to run.
static inline bool IsOver(CTransitions *t, int id) {
  if (!t->Resolve(&id, false)) return false;
  CTransitions::Sequence *s = t->sequences[id];
  if (s->current < 0 || s->current >= (int)s->steps.size()) return true;
  return (s->steps[s->current]->state & ~1) == 2;
}

COdysseyInfoPanel::~COdysseyInfoPanel() {
  Clear();
  DeleteChildren();
}

void COdysseyInfoPanel::Clear() {
  for (size_t i = 0; i < itemMoves.size(); ++i) systems->sequencer->DeleteTransition(itemMoves[i]);
  itemMoves.clear();
  systems->sequencer->DeleteTransition(move);
  if (stamp) {
    delete stamp;
    stamp = NULL;
  }
  if (ribbon) {
    delete ribbon;
    ribbon = NULL;
  }
  if (shade) {
    delete shade;
    shade = NULL;
  }
  if (rewardText) {
    delete rewardText;
    rewardText = NULL;
  }
  RemoveChild(path);
  if (path) {
    delete path;
    path = NULL;
  }
}

void COdysseyInfoPanel::Update(const float &dt) {
  if (state != 0) {
    bool all = true;
    bool matched = itemMoves.size() == items.size();
    for (size_t i = 0; i < items.size(); ++i) {
      if (matched) {
        items[i]->ScaleTo(systems->sequencer->Value(itemMoves[i]));
        all &= IsOver(systems->sequencer, itemMoves[i]);
      }
    }
    if (matched) {
      if (!IsOver(systems->sequencer, move))
        pulse->ScaleTo(systems->sequencer->Value(move));
      else if (all)
        state = 0;
    }
  }
  if (lockedFade != -1 && locked && !IsOver(systems->sequencer, lockedFade)) {
    locked->SetAlpha(systems->sequencer->Value(lockedFade));
  }
  if (shade) shade->Update(dt);
  if (reward) reward->Update(dt);
  if (rewardText) rewardText->Update(dt);
  if (glow) glow->UpdateAll(dt);
  if (overlay) overlay->UpdateAll(dt);
  path->Update(dt);
  UpdateItems();
}

bool COdysseyInfoPanel::IsBusy() const { return state != 0 || path->IsStopped(); }

void COdysseyInfoPanel::SetShown(bool on) {
  if (path) path->SetDimmed(on);
}

void COdysseyInfoPanel::ParkList() {
  list->SetY(-50);
  sliding = false;
}

void COdysseyInfoPanel::UpdateList() {
  if (path) path->RefreshEnd();
}

void COdysseyInfoPanel::DrawOverlay() { overlay->Draw(1); }

void COdysseyInfoPanel::SetLocked(bool delayed) {
  if (lockedFade != -1) return;
  lockedFade = systems->sequencer->Create(0, 1, 0.5f, 0, 0, true);
  if (delayed) systems->sequencer->SetDelay(lockedFade, 1, 1);
  locked->SetAlpha(0);
  locked->SetVisible(true);
}

void COdysseyInfoPanel::PlaceSigns() {
  topSign->SetPosition(CScreen::Instance()->width / 2 - 50, 20 - CScreen::Instance()->height / 2);
  bottomSign->SetPosition(CScreen::Instance()->width / 2 - 10, 20 - CScreen::Instance()->height / 2);
}
