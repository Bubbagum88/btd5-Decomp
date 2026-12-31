// The maps of one odyssey path in a sideways list (COdysseyPathDisplay, its name is in the binary; member names are
// ours). Its constructor isn't written yet.
// MATCH 0x5049c8 _ZNSt6__ndk16vectorIP29COdysseyTrackInfoScrollerItemNS_9allocatorIS2_EEED2Ev
// MATCH 0x5049e0 _ZN19COdysseyPathDisplayD2Ev
// MATCH 0x504b0c _ZThn208_N19COdysseyPathDisplayD1Ev
// MATCH 0x504b14 _ZN19COdysseyPathDisplayD0Ev
// MATCH 0x504b2c _ZThn208_N19COdysseyPathDisplayD0Ev
// MATCH 0x504b48 _ZN19COdysseyPathDisplay4vf46Ev
// MATCH 0x504b4c _ZN19COdysseyPathDisplay4DrawEi
// MATCH 0x504bd8 _ZN19COdysseyPathDisplay6UpdateERKf
// MATCH 0x504e48 _ZN19COdysseyPathDisplay8OnMiddleEP16CDynamicScrolleri
// MATCH 0x504e4c _ZThn200_N19COdysseyPathDisplay8OnMiddleEP16CDynamicScrolleri
// MATCH 0x504e50 _ZN19COdysseyPathDisplay5OnTapEP16CDynamicScrolleri
// MATCH 0x504e9c _ZThn200_N19COdysseyPathDisplay5OnTapEP16CDynamicScrolleri
// MATCH 0x504ee8 _ZN19COdysseyPathDisplay8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x504eec _ZThn208_N19COdysseyPathDisplay8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x505480 _ZN16CPressedMapEventD0Ev
#define FILE_NAME "$BUILD/JSON_Read.h"  // see BUILD in match.py
#include "track_selection.h"

class COdysseyTrackInfoScrollerItem : public CBaseScrollerItem {
public:
  virtual ~COdysseyTrackInfoScrollerItem();
  void DrawLabels();                               // 0x50b4a8
};

// Sent when a map of the path is tapped.
class CPressedMapEvent : public IEvent {
public:
  CPressedMapEvent(int map) : map(map) {}
  int map;                                         // +0x8
};

class COdysseyPathDisplay : public CBasePositionableObject, public CDynamicScrollerDelegate, public IButtonDelegate {
public:
  virtual ~COdysseyPathDisplay();
  virtual void Draw(int layer);
  virtual void Update(const float &dt);
  virtual void vf46() {}
  virtual void OnMiddle(CDynamicScroller *list, int item) {}
  virtual void OnTap(CDynamicScroller *list, int item);
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event) {}

  CDynamicScroller *scroller;                      // +0x140
  bool unknown148, isDimmed;                       // +0x148
  CGameSystemPointers *systems;                    // +0x150
  void *unknown158;
  COdysseyTrackInfoScrollerItem *endItem;          // +0x160
  CColouredQuad *dim;                              // +0x168
  int state;                                       // +0x170, 0 = done appearing
  std::vector<COdysseyTrackInfoScrollerItem *> items;  // +0x178
  std::vector<int> appearing;                      // +0x190
  int dimming;                                     // +0x1a8
};

COdysseyPathDisplay::~COdysseyPathDisplay() {
  for (size_t i = 0; i < appearing.size(); ++i) systems->sequencer->DeleteTransition(appearing[i]);
  appearing.clear();
  for (size_t i = 0; i < items.size(); ++i)
    if (items[i]) delete items[i];
}

void COdysseyPathDisplay::Draw(int layer) {
  if (visible) {
    CBasePositionableObject::Draw(1);
    for (size_t i = 0; i < items.size(); ++i) items[i]->DrawLabels();
    if (isDimmed) {
      dim->DrawParts(1);
      endItem->Draw(1);
    }
  }
}

void COdysseyPathDisplay::Update(const float &dt) {
  bool all = state != 0 && appearing.size() == items.size();
  bool done = true;
  for (size_t i = 0; i < items.size(); ++i) {
    COdysseyTrackInfoScrollerItem *item = items[i];
    item->Update(dt);
    if (all) {
      item->ScaleTo(systems->sequencer->Value(appearing[i]));
      done = systems->sequencer->IsOver(appearing[i]) && done;
    }
  }
  if (all && done) state = 0;
  if (isDimmed && dimming != -1) {
    if (!systems->sequencer->IsOver(dimming)) {
      float alpha = systems->sequencer->Value(dimming);
      dim->SetColour(0, 0, 0, alpha, 4);
    }
  }
}

void COdysseyPathDisplay::OnTap(CDynamicScroller *list, int item) {
  scroller->StopAnimating();
  systems->events->Dispatch(new CPressedMapEvent(item));
}
