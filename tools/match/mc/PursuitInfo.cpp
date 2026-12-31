// The bloon that an aircraft hunts: what happens to it when the bloon is popped, upgraded or gone.
// MATCH 0x8783c8 _ZN12SPursuitInfo2OnEP18CBloonEscapedEventPb
// MATCH 0x878454 _ZN12SPursuitInfo2OnEP17CBloonPoppedEventPb
// MATCH 0x878470 _ZThn16_N12SPursuitInfo2OnEP17CBloonPoppedEventPb
// MATCH 0x87848c _ZN12SPursuitInfo2OnEP19CBloonUpgradedEventPb
// MATCH 0x8784a8 _ZThn32_N12SPursuitInfo2OnEP19CBloonUpgradedEventPb
// MATCH 0x8784c4 _ZN12SPursuitInfoC2Ev
// MATCH 0x8784f8 _ZN12SPursuitInfo5StartEP13CEventManagerP9CAircraft
// MATCH 0x8786dc _ZN12SPursuitInfoD0Ev
// MATCH 0x878700 _ZThn16_N12SPursuitInfoD1Ev
// MATCH 0x878708 _ZThn16_N12SPursuitInfoD0Ev
// MATCH 0x878730 _ZThn32_N12SPursuitInfoD1Ev
// MATCH 0x878738 _ZThn32_N12SPursuitInfoD0Ev
// NEAR  0x8785d4 _ZN12SPursuitInfo4StopEP13CEventManager
#include "status_effect.h"

SPursuitInfo::SPursuitInfo() : target(0), aircraft(0) {}
void SPursuitInfo::Start(CEventManager *events, CAircraft *a) {
  target = 0;
  aircraft = a;
  CObserver<CBloonEscapedEvent>::Observe(events);
  CObserver<CBloonPoppedEvent>::Observe(events);
  CObserver<CBloonUpgradedEvent>::Observe(events);
}
// The same code. The original names its own source file in the message, that path is left out here.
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
    for (unsigned i = 0; i < a->weapons.size(); ++i) {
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
