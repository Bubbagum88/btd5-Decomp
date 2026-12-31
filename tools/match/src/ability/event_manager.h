// The event manager with its members. Names of members are ours, except Subscribe.
#pragma once
#define MC_EVENT_MANAGER
#include "event_base.h"
#include <boost/thread/recursive_mutex.hpp>
#include <boost/thread/lock_types.hpp>
#include <deque>
#include <map>
#include <vector>

struct BeforeType {
  bool operator()(const std::type_info *a, const std::type_info *b) const { return a->before(*b); }
};

// An observer that came while an event was being sent.
struct NewObserver {
  NewObserver(IObserver *o, const std::type_info &t) : observer(o), type(t) {}
  // The type can't be copied, so after an `erase` the ones behind have the wrong type.
  NewObserver &operator=(const NewObserver &o) {
    observer = o.observer;
    return *this;
  }
  IObserver *observer;
  const std::type_info &type;
};

class CEventManager {
public:
  CEventManager();                                                    // 0xbae844
  ~CEventManager();                                                   // 0xbae924
  void Subscribe(IObserver *observer, const std::type_info &type);    // 0xbaec6c
  void Unsubscribe(IObserver *observer, const std::type_info &type);  // 0xbaf03c
  void Send(IEvent *event);                                           // 0xbaf478
  void Post(IEvent *event);                                           // 0xbaf75c, sent by the next Update
  void Update();                                                      // 0xbaf85c

private:
  typedef std::pair<bool, IObserver *> Slot;  // false = no longer wanted
  typedef std::map<const std::type_info *, std::vector<Slot>, BeforeType> Observers;
  void SubscribeLater(IObserver *observer, const std::type_info &type);    // 0xbaee40
  void UnsubscribeLater(IObserver *observer, const std::type_info &type);  // 0xbaf140
  void RemoveObservers();                                                  // 0xbaf354
  bool Deliver(IEvent *event, bool mayWait);                               // 0xbaf5e8, true if it's gone
  void AddObservers() {
    if (added.empty()) return;
    for (std::vector<NewObserver>::iterator i = added.begin(); i != added.end(); ++i) Subscribe(i->observer, i->type);
    added.clear();
  }

  Observers observers;
  std::vector<NewObserver> added;     // +0x18
  std::vector<IObserver *> removed;   // +0x30
  int sending;                        // +0x48, events being sent now
  boost::recursive_mutex mutex;                 // +0x4c
  std::deque<IEvent *> queues[2];     // +0x78
  unsigned short current;             // +0xd8, the queue that Post adds to
  bool isDummy;                       // +0xda
};
