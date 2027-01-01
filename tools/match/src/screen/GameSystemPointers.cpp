// MATCH 0x39f5e4 _ZN19CGameSystemPointersD2Ev
// MATCH 0x39fbcc _ZN19CGameSystemPointersD0Ev
// MATCH 0x39fbe4 _ZN19CGameSystemPointers5ClearEv
// MATCH 0x39fc50 _ZN19CGameSystemPointers7ConnectEv
// MATCH 0x39fc80 _ZN19CGameSystemPointers6UpdateERKf
// NEAR 0x39fac0 _ZN10CTrackListD2Ev
// The game's managers in one place, which every screen gets. Member names are ours.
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
  ~CRoundManager();                                // 0x4310e4
  void Update(const float &dt);                    // 0x43142c
  void Clear();                                    // 0x4311a0
};
class CPathManager : public CManagedObject {
public:
  void Clear();                                    // 0x55946c
};
class CManualWeaponManager : public CManagedObject {
public:
  void Clear();                                    // 0x52f5b0
};
class COdysseyManager {
public:
  ~COdysseyManager();                              // 0x39f91c
};
class CMasteryManager {
public:
  ~CMasteryManager();                              // 0x418c2c
};
class CDailyRewardsManager {
public:
  ~CDailyRewardsManager();                         // 0x412d0c
};
class CPlayerProfileV1 {
public:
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
  ~BloonAbilityList();                             // 0x3fdcc0
  void Update(const float &dt);                    // 0x3fdcd8
};

class CGameSystemPointers {
public:
  virtual ~CGameSystemPointers();                  // 0x39f5e4
  void Clear();                                    // 0x39fbe4, names are guesses
  void Connect();                                  // 0x39fc50
  void Update(const float &dt);                    // 0x39fc80

  void *shared8[5];                                // +0x8
  CFileSystem *files;                              // +0x30
  void *shared38[10];
  std::shared_ptr<void> unknown88;                 // +0x88
  void *shared98[9];
  CBloonManager *bloons;                           // +0xe0
  CWeaponTaskManager *tasks;                       // +0xe8
  CBattleManager *towers;                          // +0xf0
  CRoundManager *rounds;                           // +0xf8
  CPathManager *paths;                             // +0x100
  CBattleManager *aircraft;                        // +0x108
  CManualWeaponManager *manualWeapons;             // +0x110
  COdysseyManager *odyssey;                        // +0x118
  CMasteryManager *mastery;                        // +0x120
  CManagedObject *quests;                          // +0x128
  CDailyRewardsManager *rewards;                   // +0x130
  CManagedObject *towerFactory, *weaponFactory, *unknown148, *bloonFactory;  // +0x138
  CManagedObject *unknown158, *unknown160, *buildings, *unknown170, *unknown178;  // +0x158
  CPlayerProfileV1 *profile;                       // +0x180
  void *mode, *rules;                              // +0x188
  CMap *map;                                       // +0x198
  void *cloudSave, *ads, *unknown1b0;              // +0x1a0
  CManagedObject *unknown1b8;                      // +0x1b8
  void *unknown1c0;
  CManagedObject *unknown1c8;                      // +0x1c8
  BloonAbilityList *abilities;                     // +0x1d0
  void *unknown1d8[7];
  CManagedObject *unknown210, *skins;              // +0x210
  CTrackList *tracks, *coopTracks;                 // +0x220
};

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
