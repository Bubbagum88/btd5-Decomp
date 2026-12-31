// Sends events to the observers of their type.
// MATCH 0xbae844 _ZN13CEventManagerC2Ev
// MATCH 0xbae924 _ZN13CEventManagerD2Ev
// MATCH 0xbaec6c _ZN13CEventManager9SubscribeEP9IObserverRKSt9type_info
// MATCH 0xbaee40 _ZN13CEventManager14SubscribeLaterEP9IObserverRKSt9type_info
// MATCH 0xbaf03c _ZN13CEventManager11UnsubscribeEP9IObserverRKSt9type_info
// MATCH 0xbaf140 _ZN13CEventManager16UnsubscribeLaterEP9IObserverRKSt9type_info
// MATCH 0xbaf354 _ZN13CEventManager15RemoveObserversEv
// NEAR  0xbaf478 _ZN13CEventManager4SendEP6IEvent
// MATCH 0xbaf5e8 _ZN13CEventManager7DeliverEP6IEventb
// MATCH 0xbaf75c _ZN13CEventManager4PostEP6IEvent
// MATCH 0xbaf85c _ZN13CEventManager6UpdateEv
#include "event_manager.h"
#include "mc_min.h"

void ReportError(int level, const char *text, const char *file, const char *function, int line);  // 0xb66724

CEventManager::CEventManager() : sending(0), queues(), current(0), isDummy(false) {}

CEventManager::~CEventManager() {
  for (Observers::iterator i = observers.begin(); i != observers.end(); ++i) {
    std::vector<Slot> &slots = i->second;
    unsigned n = slots.size();
    for (unsigned j = 0; j < n; ++j)
      if (slots[j].first) slots[j].second->ManagerGone();
    slots.clear();
  }
}

void CEventManager::Subscribe(IObserver *observer, const std::type_info &type) {
  if (isDummy) {
    ReportError(0, "Something has tried to subscribe to a dummy event manager", "Events/EventManager.cpp",
                "void CEventManager::Subscribe(IObserver *, const std::type_info &)", 44);
  }
  if (sending > 0) {
    SubscribeLater(observer, type);
    return;
  }
  std::vector<Slot> &slots = observers[&type];
  for (unsigned i = 0; i < slots.size(); ++i)
    if (slots[i].second == observer) return;
  slots.push_back(Slot(true, observer));
}

void CEventManager::SubscribeLater(IObserver *observer, const std::type_info &type) {
  Observers::iterator slots = observers.find(&type);
  bool found = false;
  for (std::vector<IObserver *>::iterator i = removed.begin(); i != removed.end();) {
    if (*i == observer) {
      if (slots != observers.end()) {
        for (std::vector<Slot>::iterator j = slots->second.begin(); j != slots->second.end(); ++j) {
          if (j->second == observer) {
            j->first = true;
            found = true;
            break;
          }
        }
      }
      i = removed.erase(i);
    } else {
      ++i;
    }
  }
  if (!found) added.push_back(NewObserver(observer, type));
}

void CEventManager::Unsubscribe(IObserver *observer, const std::type_info &type) {
  if (sending > 0) {
    UnsubscribeLater(observer, type);
    return;
  }
  Observers::iterator slots = observers.find(&type);
  if (slots != observers.end()) {
    for (std::vector<Slot>::iterator i = slots->second.begin(); i != slots->second.end(); ++i) {
      if (i->second == observer) {
        slots->second.erase(i);
        break;
      }
    }
  }
}

void CEventManager::UnsubscribeLater(IObserver *observer, const std::type_info &type) {
  bool found = false;
  Observers::iterator slots = observers.find(&type);
  if (slots != observers.end()) {
    for (std::vector<Slot>::iterator i = slots->second.begin(); i != slots->second.end(); ++i) {
      if (i->second == observer) {
        i->first = false;
        found = true;
        break;
      }
    }
  }
  for (std::vector<NewObserver>::iterator i = added.begin(); i != added.end();) {
    if (i->observer == observer) {
      i = added.erase(i);
      found = false;
    } else {
      ++i;
    }
  }
  if (found) removed.push_back(observer);
}

// Takes them away from every type of event, not only from the one they unsubscribed from.
void CEventManager::RemoveObservers() {
  for (std::vector<IObserver *>::iterator r = removed.begin(); r != removed.end(); ++r) {
    for (Observers::iterator i = observers.begin(); i != observers.end(); ++i) {
      for (std::vector<Slot>::iterator j = i->second.begin(); j != i->second.end();) {
        if (j->second == *r) j = i->second.erase(j);
        else ++j;
      }
    }
  }
  removed.clear();
}

void CEventManager::Send(IEvent *event) {
  if (!event) return;
  ++sending;
  Observers::iterator slots = observers.find(&typeid(*event));
  if (slots != observers.end()) {
    bool stop = false;
    for (std::vector<Slot>::iterator i = slots->second.begin(); !stop && i != slots->second.end(); ++i) {
      if (i->first) {
        i->second->Receive(event, &stop);
      }
    }
  }
  delete event;
  if (--sending == 0) {
    RemoveObservers();
    AddObservers();
  }
}

bool CEventManager::Deliver(IEvent *event, bool mayWait) {
  ++sending;
  bool heard = false;
  Observers::iterator slots = observers.find(&typeid(*event));
  if (slots != observers.end()) {
    bool stop = false;
    for (std::vector<Slot>::iterator i = slots->second.begin(); !stop && i != slots->second.end(); ++i) {
      if (i->first) {
        i->second->Receive(event, &stop);
        heard = true;
      }
    }
  }
  if (!mayWait || !event->CanWait() || heard) {
    delete event;
    event = 0;
  }
  --sending;
  return event == 0;
}

void CEventManager::Post(IEvent *event) {
  boost::unique_lock<boost::recursive_mutex> lock(mutex);
  queues[current].push_back(event);
}

// Holds the lock while the events are handled.
void CEventManager::Update() {
  boost::unique_lock<boost::recursive_mutex> lock(mutex);
  std::vector<IEvent *> waiting;
  unsigned short last = current;
  current = last == 0;
  for (; !queues[last].empty(); queues[last].pop_front()) {
    IEvent *event = queues[last].front();
    if (event && !Deliver(event, true)) waiting.push_back(event);
  }
  for (std::vector<IEvent *>::iterator i = waiting.begin(); i != waiting.end(); ++i) queues[current].push_back(*i);
  if (sending == 0) {
    RemoveObservers();
    AddObservers();
  }
}
