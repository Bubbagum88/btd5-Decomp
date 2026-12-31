// A list that the player scrolls. CDynamicScroller, CDynamicScrollerDelegate and CLocalTimer are in the binary, the other
// names are ours.
#pragma once
#include <vector>
#include "../transition/transitions.h"
#include "base_screen.h"
#include "local_timer.h"
#include "matrix.h"
#include "scroller_item.h"

// These have to be macros: the code computes the arguments twice.
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

class CDynamicScrollerDelegate {
public:
  virtual void OnMiddle(CDynamicScroller *scroller, int item) {}      // another entry is closest to the middle
  virtual void OnTap(CDynamicScroller *scroller, int item) {}
  virtual void OnDoubleTap(CDynamicScroller *scroller, int item) {}
  virtual void OnDragOut(CDynamicScroller *scroller, int item) {}     // dragged off the direction of the list
  virtual void OnTouch(CDynamicScroller *scroller, int item) {}
  virtual void OnKey(CDynamicScroller *scroller, int item) {}
  virtual void OnHold(CDynamicScroller *scroller, int item) {}
};

// In which order the entries are drawn.
class IScrollerOrder {
public:
  virtual void Sort(const std::vector<CBaseScrollerItem *> &items, std::vector<unsigned> &order) = 0;
  virtual ~IScrollerOrder() {}
};

class CDynamicScroller : public CBasePositionableObject {
public:
  enum ELimit {
    ENDLESS,
    LIMIT_ITEMS,                                   // the first and the last entry stop in the middle
    LIMIT_EDGES                                    // and here at the edges
  };

  CDynamicScroller(CScreenSystems *systems, Vec2 at, Vec2 size);  // 0x796580
  virtual ~CDynamicScroller();                     // 0x7967e8
  virtual void Draw(bool withChildren);            // 0x798d40
  virtual void Update(const float &dt);            // 0x798838
  virtual void DeleteChildren();                   // 0x797470
  virtual void OnDeleteChildren();                 // 0x7969a4
  virtual bool IsItemShown(int item);              // 0x7977a0
  virtual void Place();                            // 0x797658
  virtual void UpdateInput(const float &dt);       // 0x797aa0

  void AddDelegate(CDynamicScrollerDelegate *d);   // 0x7969d0
  CBaseScrollerItem *Add(CBaseScrollerItem *item);  // 0x796b38
  CBaseScrollerItem *Insert(CBaseScrollerItem *item, unsigned at);  // 0x796c94
  const std::vector<CBaseScrollerItem *> &GetItems() const { return items; }
  int GetCount() const { return items.size(); }
  void Clear() { items.clear(); }                  // without deleting them
  CBaseScrollerItem *GetItem(int i) const;         // 0x7971a0, past the end it starts again
  void Remove(CBaseScrollerItem *item);            // 0x7971e0
  void Delete(int i);                              // 0x7972b0
  void Delete(CBaseScrollerItem *item);            // 0x79737c
  bool Contains(Vec2 at);                          // 0x797498
  int FindItem(Vec2 at);                           // 0x797504, or -1
  void SetLimit(ELimit limit, Vec2 margin);        // 0x797818
  void SetOrder(IScrollerOrder *o);                // 0x797910, belongs to this afterwards
  void ScrollTo(float offset);                     // 0x797944
  void SetDirection(Vec2 v) {
    direction = v;
    spacing = v.Length();
  }
  void SetHold(float force, float time) {
    holds = true;
    holdForce = force;
    holdTime = time;
  }
  bool IsDragged() const { return dragging; }
  int GetMiddle() const { return middle; }
  void SetEnabled(bool on);                        // 0x797a90
  void SetCanScroll(bool on);                      // 0x797a98
  void StopAnimation();                            // 0x798830
  void Update(const float &dt, bool withItems);    // 0x798840

  struct STap {
    STap(int i, double wait) {
      timer.StartIn(wait);
      item = i;
    }
    CLocalTimer timer;
    int item;                                      // +0x20
  };
  template <class T> static int Find(const std::vector<T> &list, const T &v) {
    typename std::vector<T>::const_iterator i = std::find(list.begin(), list.end(), v);
    if (i != list.end()) return i - list.begin();
    return -1;
  }
  void Number() {
    size_t n = items.size();
    for (unsigned i = 0; i < n; i++) items[i]->index = i;
  }  float GetLimited(bool withOver) const {
    float v = offset;
    float total = margin.x + (withOver ? margin.y : 0);
    switch (limit) {
    case LIMIT_ITEMS: v = MIN(0 + total, MAX(v, -(int)items.size() - total + 1)); break;
    case LIMIT_EDGES: {
      float edge = halfSize.x * scale.x / spacing;
      v = MIN(0 + total - edge, MAX(v, edge + (-(int)items.size() - total) + 1));
      break;
    }
    default: break;
    }
    return v;
  }
  void SetOffset(float v) {
    offset = v;
    pixels = v * spacing;
  }
  void HandleKeys();                               // 0x798744
  void ClearTaps();                                // 0x79692c

  CScreenSystems *systems;                         // +0xc8
  CInput *input;                                   // +0xd0
  CTransitions *transitions;                       // +0xd8
  std::vector<CDynamicScrollerDelegate *> delegates;  // +0xe0
  std::vector<CBaseScrollerItem *> items;          // +0xf8
  ELimit limit;                                    // +0x110
  IScrollerOrder *order;                           // +0x118
  bool enabled;                                    // +0x120
  bool canScroll;                                  // +0x121
  Vec2 direction;                                  // +0x124, from one entry to the next
  float spacing;                                   // +0x12c, the length of it
  float unknown130, unknown134;
  float dragDistance;                              // +0x138, below it a touch is a tap
  float pixels, offset;                            // +0x13c, of the first entry from the middle, in pixels and entries
  float pixelsAtStart;                             // +0x144, of a drag
  Vec2 dragStart;                                  // +0x148
  Vec2 margin;                                     // +0x150, past the limits: for good, and only while it is dragged
  bool touched, dragging;                          // +0x158
  bool snaps;                                      // +0x15a, to an entry
  bool unknown15b;
  bool canDragOut, draggedOut;                     // +0x15c
  bool canDrag;                                    // +0x15e
  float dragOutAngle;                              // +0x160, degrees
  Vec4 drag;                                       // +0x164, along the list and across
  bool canFling;                                   // +0x174
  bool animating;                                  // +0x175
  float speed, speedScale, flingSpeed;             // +0x178
  TRANS_ID animation;                              // +0x184
  int middle, middleBefore;                        // +0x188, entry
  bool doubleTaps;                                 // +0x190
  float doubleTapTime;                             // +0x194
  int tapped;                                      // +0x198
  CLocalTimer sinceTap;                            // +0x1a0
  std::vector<STap *> taps;                        // +0x1c0, that wait whether another one comes
  int touchedItem;                                 // +0x1d8
  double lastMove;                                 // +0x1e0
  bool holds;                                      // +0x1e8
  float holdForce, holdTime;                       // +0x1ec
  float wheelStep;                                 // +0x1f4
  bool wheelPicksItem;                             // +0x1f8
};
