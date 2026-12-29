// Game/Objects/UI/CollectionTimer.cpp (path from the assert string): the income of
// banana farms and bloon inflation factories. CCollectionTimer::Collect is named in
// the binary, other names are ours.
// MATCH 0x8a76d4 _ZN16CCollectionTimer5ResetEv
// MATCH 0x8a7834 _ZN16CCollectionTimer7CollectEv
// MATCH 0x8a79dc _ZNK16CCollectionTimer10GetPendingERKm
// MATCH 0x8a7c88 _ZN16CCollectionTimer12SetRemainderEi
// MATCH 0x8a808c _ZL9GetIncomeRKmP8BuildingiRiS3_ibi
// NEAR 0x8a8b30 _ZN11ReportEvent3AddERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEm
// NEAR 0x8a8d7c _ZN11ReportEvent3AddERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEi
// MATCH 0x8a7ad4 _ZN16CCollectionTimer11CollectCashEi
#include "buildings.h"
#include "fixed_formulae.h"
#include "profile.h"
#include "special_events.h"

using BMCSpecialEvents::MultiplierPrefabEvent;

void PlaySoundEffect(SoundPlayer *player, int sound);   // 0xc9521c
void *GetLogger();                                      // 0xbec934
void LogError(void *logger, const char *file, const char *function, int line, const char *text);  // 0xbeca2c

enum IncomeKind { kFarm = 0, kFactory = 1 };

class CCollectionTimer {
public:
  void Reset();
  bool Collect();
  int GetPending(const unsigned long &now) const;
  bool CollectCash(int amount);
  void SetRemainder(int amount);

  char pad0[0xc8];
  GameSystems *systems;              // +0xc8
  int sound;                         // +0xd0
  char padd4[0x2c];
  Building *building;                // +0x100
  ObfuscatedInt factoryLimit;        // +0x108
  ObfuscatedInt farmLimit;           // +0x118
  char pad128[4];
  int kind;                          // +0x12c, IncomeKind
};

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
static __attribute__((noinline)) void GetIncome(const unsigned long &now, Building *building, int kind, int &produced, int &unused,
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
      CCity &city = systems->profile->CurrentCity();
      int free = systems->cityManager->bloontoniumCapacity.Get() - (int)city.bloontonium.Get();
      Building *b = building;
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
  CCity &city = systems->profile->CurrentCity();
  int room = systems->cityManager->GetCashCapacity() - (int)city.cash.Get();
  if (room < amount) {
    if (room > 0) {
      systems->bus->Post(new CFreezeHUDBarsEvent(true));
      city.AddCash(room);
      SetRemainder(amount - room);
      systems->bus->Post(new CFreezeHUDBarsEvent(false));
    } else {
      systems->bus->Post(new CCityCashUpdated(true));
      return false;
    }
  } else {
    systems->bus->Post(new CFreezeHUDBarsEvent(true));
    city.AddCash(amount);
    building->lastCollected = g_clock.Seconds();
    systems->bus->Post(new CFreezeHUDBarsEvent(false));
  }
  return true;
}

// Moves the last collection back, so that the given amount is waiting again.
void CCollectionTimer::SetRemainder(int amount) {
  Building *b = building;
  unsigned long now = g_clock.Seconds();
  CSpecialEvents::SpecialEvent *active = SpecialEventManager::Get()->FindActive(kBountifulHarvest, ServerClock::Get()->Now());
  MultiplierPrefabEvent *e = dynamic_cast<MultiplierPrefabEvent *>(active);
  float perCash = b->level == 1 ? 10.f : 5.f;
  if (e && (int)systems->profile->CurrentCity().level.Get() >= e->minLevel && systems->online->EventsActive() != 0)
    perCash /= e->multiplier;
  b->lastCollected = now - (long)(int)(amount * perCash);
}
