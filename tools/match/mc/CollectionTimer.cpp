// Game/Objects/UI/CollectionTimer.cpp (path from the assert string): the income of
// banana farms and bloon inflation factories. CCollectionTimer::Collect is named in
// the binary, other names are ours.
// MATCH 0x8a76d4 _ZN16CCollectionTimer5ResetEv
// MATCH 0x8a7834 _ZN16CCollectionTimer7CollectEv
// MATCH 0x8a79dc _ZNK16CCollectionTimer10GetPendingERKm
// MATCH 0x8a7c88 _ZN16CCollectionTimer12SetRemainderEi
// MATCH 0x8a808c _ZL9GetIncomeRKmP13CBuildingDataiRiS3_ibi
// NEAR 0x8a8b30 _ZN11ReportEvent3AddERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEm
// NEAR 0x8a8d7c _ZN11ReportEvent3AddERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEi
// MATCH 0x8a856c _ZN16CCollectionTimer6UpdateERKfb
// MATCH 0x8a8ab8 _ZN16CCollectionTimer4DrawEi
// MATCH 0x8a7ad4 _ZN16CCollectionTimer11CollectCashEi
// MATCH 0x8a8b2c _ZN19CFreezeHUDBarsEventD0Ev
#include "buildings.h"
#include "fixed_formulae.h"
#include "profile.h"
#include "special_events.h"
#include "collection_timer.h"
#include "text_object.h"

using BMCSpecialEvents::MultiplierPrefabEvent;

void PlaySoundEffect(SoundPlayer *player, int sound);   // 0xc9521c
float GetLoudness(SoundPlayer *player, int sound);      // 0xc950f8, 0 when it isn't playing; the meaning is a guess
void *GetLogger();                                      // 0xbec934
void LogError(void *logger, const char *file, const char *function, int line, const char *text);  // 0xbeca2c

class CLoc {
public:
  std::string GetText(int id, void *unknown) const;   // 0xbe9d58, named in the binary
};

enum IncomeKind { kFarm = 0, kFactory = 1 };

template <class T> std::string Format(const std::string &format, T value);   // 0x69165c u64, 0x697650 int
template <> std::string Format(const std::string &format, unsigned long value);
template <> std::string Format(const std::string &format, int value);

// An analytics or error event with named values. In Add the order in which temporary
// strings are destroyed still differs.
class ReportEvent {
public:
  ReportEvent(const std::string &name);           // 0xb7f6d8
  ~ReportEvent();                                 // 0xb7f7b0
  ReportEvent &Add(const std::string &key, unsigned long value);
  ReportEvent &Add(const std::string &key, int value);
  void *pad0[12];
  std::map<std::string, std::string> values;      // +0x60
};

ReportEvent &ReportEvent::Add(const std::string &key, unsigned long value) {
  values.insert(std::make_pair(key, Format(std::string("%lu"), value)));
  return *this;
}
ReportEvent &ReportEvent::Add(const std::string &key, int value) {
  values.insert(std::make_pair(key, Format(std::string("%d"), value)));
  return *this;
}

class Reporter {
public:
  static Reporter *Get();                         // 0xb7e248
  void Send(ReportEvent &event, int, int, int);   // 0xb7ee5c
};

// Income at time now. The number of farms is passed in but not used, so the compiler
// removed that parameter. noinline stands in for its other callers, which are not here yet.
static __attribute__((noinline)) void GetIncome(const unsigned long &now, CBuildingData *building, int kind, int &produced, int &unused,
                      int cityLevel, bool eventsActive, int /*bananaBarns*/) {
  long last = building->lastCollected;
  long elapsed = now - last;
  double seconds = elapsed;
  if (elapsed < 0) {   // the clock went back
    static bool reported;
    if (!reported) {
      reported = true;
      ReportEvent e("CollectionTimerError");
      e.Add("now", now);
      e.Add("last_collected", now);   // sic
      e.Add("city_level", cityLevel);
      Reporter::Get()->Send(e, 1, 2, 2);
    }
    seconds = 0;
    building->lastCollected = now;
  }
  produced = 0;
  unused = 0;
  SpecialEventManager *events = SpecialEventManager::Get();
  switch (kind) {
    case kFarm: {
      CSpecialEvents::SpecialEvent *active = events->FindActive(kBountifulHarvest, ServerClock::Get()->Now());
      MultiplierPrefabEvent *e = dynamic_cast<MultiplierPrefabEvent *>(active);
      float perCash = building->level == 1 ? 10.f : 5.f;
      if (e && cityLevel >= e->minLevel && eventsActive) perCash /= e->multiplier;
      produced = seconds / perCash;
      break;
    }
    case kFactory: {
      CSpecialEvents::SpecialEvent *active = events->FindActive(kMeltdown, ServerClock::Get()->Now());
      MultiplierPrefabEvent *e = dynamic_cast<MultiplierPrefabEvent *>(active);
      float multiplier = 1;
      if (e && cityLevel >= e->minLevel && eventsActive) multiplier = e->multiplier;
      produced = CITY_FORMULA::BloontoniumMade(seconds, multiplier);
      break;
    }
  }
}

void CCollectionTimer::Reset() { building->lastCollected = g_clock.Seconds(); }

bool CCollectionTimer::Collect() {
  int amount = GetPending(g_clock.Seconds());
  int room = systems->cityManager->GetCashCapacity() - (unsigned)systems->profile->CurrentCity().cash.Get();
  if (amount > 0 && room > 0) PlaySoundEffect(systems->sound, sound);
  switch (kind) {
    case kFarm:
      return CollectCash(amount);
    case kFactory: {
      CCityProfile &city = systems->profile->CurrentCity();
      int free = systems->cityManager->bloontoniumCapacity.Get() - (int)city.bloontonium.Get();
      CBuildingData *b = building;
      b->lastCollected = g_clock.Seconds();
      if (free < amount) {
        if (free <= 0) return false;
        city.AddBloontonium(free);
      } else {
        city.AddBloontonium(amount);
      }
      return true;
    }
    default:
      LogError(GetLogger(), "Game/Objects/UI/CollectionTimer.cpp", "bool CCollectionTimer::Collect()", 0x69,
               "CCollectionTimer::Collect() called on invalid building type");
      return false;
  }
}

int CCollectionTimer::GetPending(const unsigned long &now) const {
  int produced = 0, unused = 0;
  GetIncome(now, building, kind, produced, unused, systems->profile->CurrentCity().level.Get(),
            systems->online->EventsActive() != 0, systems->cityManager->bananaBarns.Get());
  if (kind == kFarm) {
    if (produced > farmLimit.Get()) produced = farmLimit.Get();
  } else {
    if (produced > factoryLimit.Get()) produced = factoryLimit.Get();
  }
  return produced;
}

bool CCollectionTimer::CollectCash(int amount) {
  CCityProfile &city = systems->profile->CurrentCity();
  int room = systems->cityManager->GetCashCapacity() - (int)city.cash.Get();
  if (room < amount) {
    if (room > 0) {
      systems->bus->Send(new CFreezeHUDBarsEvent(true));
      city.AddCash(room);
      SetRemainder(amount - room);
      systems->bus->Send(new CFreezeHUDBarsEvent(false));
    } else {
      systems->bus->Send(new CCityCashUpdated(true));
      return false;
    }
  } else {
    systems->bus->Send(new CFreezeHUDBarsEvent(true));
    city.AddCash(amount);
    building->lastCollected = g_clock.Seconds();
    systems->bus->Send(new CFreezeHUDBarsEvent(false));
  }
  return true;
}

// Moves the last collection back, so that the given amount is waiting again.
void CCollectionTimer::SetRemainder(int amount) {
  CBuildingData *b = building;
  unsigned long now = g_clock.Seconds();
  CSpecialEvents::SpecialEvent *active = SpecialEventManager::Get()->FindActive(kBountifulHarvest, ServerClock::Get()->Now());
  MultiplierPrefabEvent *e = dynamic_cast<MultiplierPrefabEvent *>(active);
  float perCash = b->level == 1 ? 10.f : 5.f;
  if (e && (int)systems->profile->CurrentCity().level.Get() >= e->minLevel && systems->online->EventsActive() != 0)
    perCash /= e->multiplier;
  b->lastCollected = now - (long)(int)(amount * perCash);
}

// The sign over the building: how much waits, and whether the store is full. A Bloontonium factory shows the city's
// Bloontonium instead, and counts as full from 100.
void CCollectionTimer::Update(const float &dt, bool collect) {
  int produced, unused;
  std::string text;
  switch (kind) {
    case kFarm:
      text = Format(std::string("%i"), GetPending(g_clock.Seconds()));
      break;
    case kFactory:
      text = Format(systems->texts->GetText(0x9c9, 0), systems->profile->CurrentCity().bloontonium.Get());
      break;
  }
  amount->SetText(text);
  working->SetY(-15.f - GetLoudness(systems->sound, sound));
  working->Update(dt);
  full->SetY(-15.f - GetLoudness(systems->sound, sound));
  full->Update(dt);
  if (automatic) {
    produced = unused = 0;
    GetIncome(g_clock.Seconds(), building, kind, produced, unused, systems->profile->CurrentCity().level.Get(),
              systems->online->EventsActive() != 0, systems->cityManager->bananaBarns.Get());
    if (produced > 0 && collect) Collect();
  }
  int pending = GetPending(g_clock.Seconds());
  bool ready = pending >= factoryLimit.Get();
  if (kind == kFarm) {
    int more = factoryLimit.Get() * (float)systems->cityManager->bananaBarns.Get() * 0.1f;
    farmLimit = factoryLimit.Get() + more;
    ready = pending >= farmLimit.Get();
  } else if (kind == kFactory) {
    ready = systems->profile->CurrentCity().bloontonium.Get() >= 100;
  }
  working->visible = !ready;
  full->visible = ready;
}

void CCollectionTimer::Draw(int pass) {
  if (!visible) return;
  CBasePositionableObject::Draw(0);
  working->Draw(1);
  full->Draw(1);
  amount->Draw(1);
}
