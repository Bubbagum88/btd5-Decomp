// BTD5
// MATCH 0x4b52a4 __cxx_global_array_dtor
// MATCH 0x4b53c8 __cxx_global_array_dtor.23
// MATCH 0x4b54ec _GLOBAL__sub_I_PursuitInfo.cpp
// MATCH 0x4b576c _ZN12SPursuitInfo2OnEP18CBloonEscapedEventPb
// MATCH 0x4b5814 _ZN12SPursuitInfo2OnEP17CBloonPoppedEventPb
// MATCH 0x4b5834 _ZThn16_N12SPursuitInfo2OnEP17CBloonPoppedEventPb
// MATCH 0x4b5854 _ZN12SPursuitInfo2OnEP19CBloonUpgradedEventPb
// MATCH 0x4b5874 _ZThn32_N12SPursuitInfo2OnEP19CBloonUpgradedEventPb
// MATCH 0x4b5894 _ZN12SPursuitInfoC2Ev
// MATCH 0x4b58b8 _ZN12SPursuitInfo5StartEP13CEventManagerP9CAircraft
// MATCH 0x4b5988 _ZN12SPursuitInfo4StopEP13CEventManager
// MATCH 0x4b5a8c _ZN12SPursuitInfoD0Ev
// MATCH 0x4b5b20 _ZThn16_N12SPursuitInfoD1Ev
// MATCH 0x4b5bb4 _ZThn16_N12SPursuitInfoD0Ev
// MATCH 0x4b5bbc _ZThn32_N12SPursuitInfoD1Ev
// MATCH 0x4b5c5c _ZThn32_N12SPursuitInfoD0Ev
// The bloon that an aircraft hunts: what happens to it when the bloon is popped, upgraded or gone.
#include "../constants/pixel_formats.h"
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "aircraft.h"

SPursuitInfo::SPursuitInfo() : target(0), aircraft(0) {}
void SPursuitInfo::Start(CEventManager *events, CAircraft *a) {
  target = 0;
  aircraft = a;
  CObserver<CBloonEscapedEvent>::Observe(events);
  CObserver<CBloonPoppedEvent>::Observe(events);
  CObserver<CBloonUpgradedEvent>::Observe(events);
}
void SPursuitInfo::Stop(CEventManager *events) {
  if (!events) return;
  CObserver<CBloonEscapedEvent>::Unsubscribe(events);
  CObserver<CBloonPoppedEvent>::Unsubscribe(events);
  CObserver<CBloonUpgradedEvent>::Unsubscribe(events);
}
void SPursuitInfo::On(CBloonEscapedEvent *event, bool *stop) {
  if (event->bloon == target) target = 0;
  CAircraft *a = aircraft;
  if (a) {
    for (unsigned i = 0, n = a->weapons.size(); i < n; ++i) {
      CWeapon *w = a->weapons[i]->GetWeapon();
      if (w && w->target == event->bloon) w->target = 0;
    }
  }
}
void SPursuitInfo::On(CBloonPoppedEvent *event, bool *stop) {
  if (event->bloon == target) target = event->next;
}
void SPursuitInfo::On(CBloonUpgradedEvent *event, bool *stop) {
  if (event->bloon == target) target = event->next;
}
