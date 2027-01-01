// MATCH 0x3a0864 __cxx_global_array_dtor
// MATCH 0x3a0988 __cxx_global_array_dtor.23
// MATCH 0x3a0aac __cxx_global_array_dtor.45
// MATCH 0x39f5e4 _ZN19CGameSystemPointersD2Ev
// MATCH 0x39fbcc _ZN19CGameSystemPointersD0Ev
// MATCH 0x39fbe4 _ZN19CGameSystemPointers5ClearEv
// MATCH 0x39fc50 _ZN19CGameSystemPointers7ConnectEv
// MATCH 0x39fc80 _ZN19CGameSystemPointers6UpdateERKf
// NEAR 0x39f084 _ZN19CGameSystemPointersC2ERK14SSharedSystemsP16CPlayerProfileV1PvS5_P13CBloonManagerP18CWeaponTaskManagerP14CBattleManagerP13CRoundManagerP12CPathManagerSB_P20CManualWeaponManagerP15COdysseyManagerP15CMasteryManagerP12CQuestSystemP20CDailyRewardsManagerP12CBaseFactorySR_SR_SR_SR_SR_SR_P10CObject1b8P16BloonAbilityListSR_P6SOwnerSX_SX_P8SOwner20P7SOwnerAP7SOwnerCSX_
// MATCH 0x39f39c _ZN19CGameSystemPointers5SetupEv
// NEAR 0x39fac0 _ZN10CTrackListD2Ev
// The game's managers in one place, which every screen gets. Member names are ours.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../constants/sound_names.h"
#include "../constants/link_error.h"
#include "../constants/link_names.h"
#include <boost/shared_ptr.hpp>
#include <memory>
#include "track_list.h"

class CFileSystem;

// Only what this file needs of each manager: how it is deleted and updated.
struct CManagedObject {
  virtual ~CManagedObject();
};
struct CBattleManager : CManagedObject {
  virtual void v2();
  virtual void v3();
  virtual void Reset();                            // slot 4
  virtual void Update(const float &dt);            // slot 5
  virtual void v6();
  virtual void SetSystems(class CGameSystemPointers *s);  // slot 7
};
class CBloonManager : public CBattleManager {
public:
  void MakeEffects();                              // 0x3ff9b0
};
class CWeaponTaskManager : public CBattleManager {
public:
  void ForgetGoneTargets();                        // 0x446c58
};
class CRoundManager {
public:
  CGameSystemPointers *systems;
  ~CRoundManager();                                // 0x4310e4
  void Update(const float &dt);                    // 0x43142c
  void Clear();                                    // 0x4311a0
};
class CPathManager : public CManagedObject {
public:
  char pad8[0x28];
  CGameSystemPointers *systems;                    // +0x30
  void Clear();                                    // 0x55946c
};
class CManualWeaponManager : public CManagedObject {
public:
  char pad8[0x28];
  CGameSystemPointers *systems;                    // +0x30
  void Clear();                                    // 0x52f5b0
};
class COdysseyManager {
public:
  void SetSystems(CGameSystemPointers *s);         // 0x422f60
  ~COdysseyManager();                              // 0x39f91c
};
class CMasteryManager {
public:
  CGameSystemPointers *systems;
  ~CMasteryManager();                              // 0x418c2c
};
class CDailyRewardsManager {
public:
  CGameSystemPointers *systems;
  ~CDailyRewardsManager();                         // 0x412d0c
};
class CPlayerProfileV1 {
public:
  CGameSystemPointers *systems;
  ~CPlayerProfileV1();                             // 0x474f60
  void Init(CFileSystem *files);                   // 0x478304
  bool Load(class CBaseFileIO *files, bool reset);  // 0x47db6c
};
class CMap {
public:
  ~CMap();                                         // 0x4562ec
};
class BloonAbilityList {
public:
  class CGameSystemPointers *systems;
  ~BloonAbilityList();                             // 0x3fdcc0
  void Update(const float &dt);                    // 0x3fdcd8
};

struct CQuestSystem : CManagedObject {
  void *pad8;
  class CGameSystemPointers *systems;              // +0x10
};
struct CBaseFactory : CManagedObject {
  char pad8[0x30];
  class CGameSystemPointers *systems;              // +0x38
  void *unknown40;
  CFileSystem *files;                              // +0x48
  inline void Connect(CGameSystemPointers *s);
};
struct SOwner {
  class CGameSystemPointers *systems;
};
struct SOwner20 {
  char pad[0x20];
  class CGameSystemPointers *systems;
  void SetSystems(CGameSystemPointers *s) {
    if (systems != s) systems = s;
  }
};
struct SOwnerA {
  void *pad0;
  class CGameSystemPointers *systems;              // +0x8
  void Changed();                                  // 0x41b100
  void SetSystems(CGameSystemPointers *s) {
    if (systems != s) {
      systems = s;
      Changed();
    }
  }
};
struct SOwnerB {
  void *pad0;
  class CGameSystemPointers *systems;
  void Changed();                                  // 0x42da4c
  void SetSystems(CGameSystemPointers *s) {
    if (systems != s) {
      systems = s;
      Changed();
    }
  }
};
struct SOwnerC {
  void *pad0;
  class CGameSystemPointers *systems;
  void Changed();                                  // 0x41fef4
  void SetSystems(CGameSystemPointers *s) {
    if (systems != s) {
      systems = s;
      Changed();
    }
  }
};
struct CObject1b8 : CManagedObject {
  char pad8[0x98];
  class CGameSystemPointers *systems;              // +0xa0
};

// What is handed on to the pointers ready made.
struct SSharedSystems {
  void *shared8[5];                                // this+0x8
  CFileSystem *files;                              // this+0x30
  void *shared38[10];
  std::shared_ptr<void> unknown88;                 // this+0x88
  void *shared98[9];
};

class CGameSystemPointers : public SSharedSystems {
public:
  CGameSystemPointers(const SSharedSystems &shared, CPlayerProfileV1 *profile, void *cloudSave, void *ads, CBloonManager *bloons,
                      CWeaponTaskManager *tasks, CBattleManager *towers, CRoundManager *rounds, CPathManager *paths,
                      CBattleManager *aircraft, CManualWeaponManager *manualWeapons, COdysseyManager *odyssey, CMasteryManager *mastery,
                      CQuestSystem *quests, CDailyRewardsManager *rewards, CBaseFactory *towerFactory, CBaseFactory *weaponFactory,
                      CBaseFactory *bloonFactory, CBaseFactory *unknown158, CBaseFactory *unknown160, CBaseFactory *buildings,
                      CBaseFactory *unknown170, CObject1b8 *unknown1b8, BloonAbilityList *abilities, CBaseFactory *unknown178,
                      SOwner *unknown1d8, SOwner *unknown1e0, SOwner *unknown1f8, SOwner20 *unknown1e8, SOwnerA *unknown1f0,
                      SOwnerC *unknown200, SOwner *unknown208);  // 0x39f084
  void Setup();                                    // 0x39f39c
  virtual ~CGameSystemPointers();                  // 0x39f5e4
  void Clear();                                    // 0x39fbe4, names are guesses
  void Connect();                                  // 0x39fc50
  void Update(const float &dt);                    // 0x39fc80

  CBloonManager *bloons;                           // +0xe0
  CWeaponTaskManager *tasks;                       // +0xe8
  CBattleManager *towers;                          // +0xf0
  CRoundManager *rounds;                           // +0xf8
  CPathManager *paths;                             // +0x100
  CBattleManager *aircraft;                        // +0x108
  CManualWeaponManager *manualWeapons;             // +0x110
  COdysseyManager *odyssey;                        // +0x118
  CMasteryManager *mastery;                        // +0x120
  CQuestSystem *quests;                          // +0x128
  CDailyRewardsManager *rewards;                   // +0x130
  CBaseFactory *towerFactory, *weaponFactory, *unknown148, *bloonFactory;  // +0x138
  CBaseFactory *unknown158, *unknown160, *buildings, *unknown170, *unknown178;  // +0x158
  CPlayerProfileV1 *profile;                       // +0x180
  void *mode, *rules;                              // +0x188
  CMap *map;                                       // +0x198
  void *cloudSave, *ads, *unknown1b0;              // +0x1a0
  CObject1b8 *unknown1b8;                          // +0x1b8
  void *unknown1c0;
  CManagedObject *unknown1c8;                      // +0x1c8
  BloonAbilityList *abilities;                     // +0x1d0
  SOwner *unknown1d8, *unknown1e0;
  SOwner20 *unknown1e8;
  SOwnerA *unknown1f0;
  SOwnerB *unknown1f8;
  SOwnerC *unknown200;
  SOwner *unknown208;
  CManagedObject *unknown210, *skins;              // +0x210
  CTrackList *tracks, *coopTracks;                 // +0x220
};

inline void CBaseFactory::Connect(CGameSystemPointers *s) {
  systems = s;
  files = s->files;
  unknown40 = s->shared8[0];
}

CGameSystemPointers::CGameSystemPointers(
    const SSharedSystems &shared, CPlayerProfileV1 *profile, void *cloudSave, void *ads, CBloonManager *bloons, CWeaponTaskManager *tasks,
    CBattleManager *towers, CRoundManager *rounds, CPathManager *paths, CBattleManager *aircraft, CManualWeaponManager *manualWeapons,
    COdysseyManager *odyssey, CMasteryManager *mastery, CQuestSystem *quests, CDailyRewardsManager *rewards, CBaseFactory *towerFactory,
    CBaseFactory *weaponFactory, CBaseFactory *bloonFactory, CBaseFactory *unknown158, CBaseFactory *unknown160, CBaseFactory *buildings,
    CBaseFactory *unknown170, CObject1b8 *unknown1b8, BloonAbilityList *abilities, CBaseFactory *unknown178, SOwner *unknown1d8,
    SOwner *unknown1e0, SOwner *unknown1f8, SOwner20 *unknown1e8, SOwnerA *unknown1f0, SOwnerC *unknown200, SOwner *unknown208)
    : SSharedSystems(shared), bloons(bloons), tasks(tasks), towers(towers), rounds(rounds), paths(paths), aircraft(aircraft),
      manualWeapons(manualWeapons), odyssey(odyssey), mastery(mastery), quests(quests), rewards(rewards), towerFactory(towerFactory),
      weaponFactory(weaponFactory), bloonFactory(bloonFactory), unknown158(unknown158), unknown160(unknown160),
      buildings(buildings), unknown170(unknown170), unknown178(unknown178), profile(profile), mode(0), rules(0), map(0), cloudSave(cloudSave),
      ads(ads), unknown1b0(0), unknown1b8(unknown1b8), unknown1c0(0), unknown1c8(0), abilities(abilities), unknown1d8(unknown1d8),
      unknown1e0(unknown1e0), unknown1e8(unknown1e8), unknown1f0(unknown1f0), unknown1f8((SOwnerB *)unknown1f8), unknown200(unknown200),
      unknown208(unknown208), unknown210(0), skins(0), tracks(0), coopTracks(0) {
  unknown148 = 0;
  tracks = new CTrackList;
  tracks->Load(this->files, "tracklist.json");
  coopTracks = new CTrackList;
  coopTracks->Load(this->files, "coop_tracklist.json");
  Setup();
}

void CGameSystemPointers::Setup() {
  bloons->SetSystems(this);
  tasks->SetSystems(this);
  towers->SetSystems(this);
  rounds->systems = this;
  paths->systems = this;
  aircraft->SetSystems(this);
  manualWeapons->systems = this;
  odyssey->SetSystems(this);
  mastery->systems = this;
  quests->systems = this;
  rewards->systems = this;
  towerFactory->Connect(this);
  if (weaponFactory) weaponFactory->Connect(this);
  if (unknown148) unknown148->Connect(this);
  bloonFactory->Connect(this);
  unknown158->Connect(this);
  unknown160->Connect(this);
  buildings->Connect(this);
  unknown170->Connect(this);
  profile->systems = this;
  unknown1b8->systems = this;
  abilities->systems = this;
  unknown178->Connect(this);
  unknown1d8->systems = this;
  unknown1e8->SetSystems(this);
  unknown1f0->SetSystems(this);
  unknown1e0->systems = this;
  unknown1f8->SetSystems(this);
  unknown200->SetSystems(this);
  unknown208->systems = this;
}

#define SAFE_DELETE(p) \
  if (p) {             \
    delete p;          \
    p = 0;             \
  }

CGameSystemPointers::~CGameSystemPointers() {
  SAFE_DELETE(bloons);
  SAFE_DELETE(tasks);
  SAFE_DELETE(towers);
  SAFE_DELETE(rounds);
  SAFE_DELETE(paths);
  SAFE_DELETE(aircraft);
  SAFE_DELETE(manualWeapons);
  SAFE_DELETE(odyssey);
  SAFE_DELETE(mastery);
  SAFE_DELETE(quests);
  SAFE_DELETE(rewards);
  SAFE_DELETE(towerFactory);
  SAFE_DELETE(weaponFactory);
  SAFE_DELETE(unknown148);
  SAFE_DELETE(bloonFactory);
  SAFE_DELETE(unknown158);
  SAFE_DELETE(unknown160);
  SAFE_DELETE(buildings);
  SAFE_DELETE(unknown170);
  SAFE_DELETE(profile);
  SAFE_DELETE(map);
  SAFE_DELETE(unknown1c8);
  SAFE_DELETE(unknown210);
  SAFE_DELETE(skins);
  SAFE_DELETE(tracks);
  SAFE_DELETE(coopTracks);
  SAFE_DELETE(unknown1b8);
  SAFE_DELETE(unknown178);
  SAFE_DELETE(abilities);
}

void CGameSystemPointers::Clear() {
  tasks->Reset();
  bloons->Reset();
  aircraft->Reset();
  towers->Reset();
  rounds->Clear();
  paths->Clear();
  manualWeapons->Clear();
  map = 0;
}

void CGameSystemPointers::Connect() {
  bloons->MakeEffects();
  profile->Init(files);
  profile->Load((CBaseFileIO *)files, true);
}

void CGameSystemPointers::Update(const float &dt) {
  bloons->Update(dt);
  tasks->Update(dt);
  towers->Update(dt);
  rounds->Update(dt);
  aircraft->Update(dt);
  abilities->Update(dt);
  tasks->ForgetGoneTargets();
}
