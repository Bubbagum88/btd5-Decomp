// The systems block behind most managers, and events. Class names of the events come from their
// typeinfo, the rest is ours.
#pragma once
#include <string>
#include "mc_min.h"
#include "event_base.h"

class CCityManager;
class CBloonBeaconManager;
class CMVMManager;
class CContestedTerritoriesManager;
class CRoundGeneratorV2;
class RoundManager;
struct BattleTerrains;
struct CSpecialItemManager;
class CPlayerProfile;

class SoundPlayer;

// The object behind systems+0x20. Its class and the other functions are not traced.
class OnlineStatus {
public:
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
  virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
  virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
  virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
  virtual int EventsActive();   // +0x80, special events count only if not 0
  char pad8[0x114];
  int version;                  // +0x11c, of the game
};

class CBaseFileIO;

// The start of every definition factory, for the callers that only load one.
struct DefinitionFile {
  virtual ~DefinitionFile() {}
  virtual void Load(const std::string &file) = 0;
};

// Two base classes: the asset classes get a pointer to the second one.
struct SystemsHead { void *unknown0; };
struct AssetSystems { class CTextureManager *textures; };  // +0x8
struct GameSystems : SystemsHead, AssetSystems {
  CTextureManager *Textures() const { return textures; }
  CBaseFileIO *Files() const { return files; }
  char pad10[0x10];
  OnlineStatus *online;     // +0x20
  char pad28[8];
  CBaseFileIO *files;       // +0x30
  class CScreenManager *screens;  // +0x38
  char pad40[0x10];
  SoundPlayer *sound;       // +0x50
  class CStoreInterface *store;  // +0x58
  char pad60[0x58];
  class CLoc *texts;        // +0xb8
  char padc0[8];
  CEventManager *bus;            // +0xc8
  char padd0[0x28];
  RoundManager *rounds;         // +0xf8
  char pad100[0x18];
  CCityManager *cityManager;    // +0x118
  class CPlayerTaskManager *questManager;  // +0x120
  char pad128[8];
  struct {
    char pad0[0x38];
    struct Flags { unsigned char offline, b, c, d; };
    Flags GetFlags() const { return flags; }
    Flags flags;
  } *online130;  // +0x130, what the flag means isn't traced
  BattleTerrains *terrains;     // +0x138
  CMVMManager *mvm;             // +0x140
  CContestedTerritoriesManager *contested;  // +0x148
  char pad150[0x18];
  class CBloonFactory *bloonTypes;  // +0x168
  char pad170[0x10];
  DefinitionFile *knowledge;    // +0x180
  DefinitionFile *bounties;     // +0x188
  char pad190[8];
  CSpecialItemManager *modifiers;     // +0x198
  CRoundGeneratorV2 *generator; // +0x1a0
  CPlayerProfile *profile;             // +0x1a8
  char pad1b0[0x30];
  class CBattleGoals *goals;    // +0x1e0, name guessed
  char pad1e8[8];
  class CAnalytics *analytics;  // +0x1f0
  char pad1f8[0x18];
  CBloonBeaconManager *beacons; // +0x210
  char pad218[0x18];
  class CBloonBeacon *beacon;   // +0x230
};

class CCityCashUpdated : public IEvent {
public:
  CCityCashUpdated(bool full = false) : bankFull(full), b(false) {}
  virtual ~CCityCashUpdated() {}
  bool bankFull, b;
};
class CCityPopupEvent : public IEvent {
public:
  CCityPopupEvent(int k) : kind(k) {}
  virtual ~CCityPopupEvent() {}
  int kind;
};
class CCityLeveledUp : public CCityPopupEvent {
public:
  CCityLeveledUp(unsigned long l) : CCityPopupEvent(2), level(l) {}
  virtual ~CCityLeveledUp() {}
  unsigned long level;
};
class CRankUpdated : public IEvent {
public:
  CRankUpdated(bool p = false) : player(p) {}
  virtual ~CRankUpdated() {}
  bool player;
};
class CBloontoniumUpdated : public IEvent {
public:
  CBloontoniumUpdated(float v, float c) : value(v), capacity(c) {}
  virtual ~CBloontoniumUpdated() {}
  float value, capacity;
};
class CBloonstonesUpdated : public IEvent {
public:
  virtual ~CBloonstonesUpdated() {}
};
class CEventCurrencyUpdated : public IEvent {
public:
  virtual ~CEventCurrencyUpdated() {}
};
class CShowBloonstoneEventRewardPanel : public IEvent {
public:
  virtual ~CShowBloonstoneEventRewardPanel() {}
};
class CMoneyUpdatedEvent : public IEvent {
public:
  CMoneyUpdatedEvent(double m) : money(m) {}
  virtual ~CMoneyUpdatedEvent() {}
  double money;
};
class CFreezeHUDBarsEvent : public IEvent {
public:
  CFreezeHUDBarsEvent(bool f) : freeze(f) {}
  virtual ~CFreezeHUDBarsEvent() {}
  bool freeze;
};
class CRoundSetEvent : public CBaseRoundEvent {
public:
  CRoundSetEvent(int r) : CBaseRoundEvent(r, 0) {}
  virtual ~CRoundSetEvent() {}
};
class CRoundStartedEvent : public CBaseRoundEvent {
public:
  CRoundStartedEvent(int r, const float &d) : CBaseRoundEvent(r, d) {}
  virtual ~CRoundStartedEvent() {}
};
class CActiveWallTypeUpdated : public IEvent {
public:
  virtual ~CActiveWallTypeUpdated() {}
};
class CPowerUpdated : public IEvent {
public:
  CPowerUpdated() {}
  virtual ~CPowerUpdated() {}
};
struct CBuildingData;
class CHonorUpdated : public IEvent {
public:
  CHonorUpdated() {}
  virtual ~CHonorUpdated() {}
};
class CUpdateBuildingGraphic : public IEvent {
public:
  CUpdateBuildingGraphic(CBuildingData *b) : building(b) {}
  virtual ~CUpdateBuildingGraphic() {}
  CBuildingData *building;
};

// The game's clock object; the pointer comes from the GOT.
struct GameClock {
  char pad0[0x18];
  long now;                 // +0x18, seconds; also what srand gets
  long offset;              // +0x20, kept in the profile; a guess
  unsigned long nowMs;      // +0x28
  unsigned long Seconds() const { return nowMs / 1000; }
};
extern GameClock g_clock __attribute__((visibility("default")));
