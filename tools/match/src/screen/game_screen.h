// The screen of a game. Class names are in the binary; most member names are ours.
#pragma once
class CGameSystemPointers;
#include "events.h"
#include "colour.h"
#include "sprite.h"
#include "particles.h"
#include "json_reader.h"
#include "game_rules.h"
#include "game_setup.h"
#include <boost/optional.hpp>
#include <boost/shared_ptr.hpp>
#include <map>
#include <queue>
#include <random>

typedef std::linear_congruential_engine<unsigned, 48271, 0, 2147483647> MinStd;

class CTowerFactory;
class CPreferredMonkeyManager;
class CTheCrucibleManager;
class CMixNMatchManager;
class CPropManager;
class CBloonAbilityList {
public:
  void Clear();  // 0x3fddc4
};
class CMonkeyTeamManager;
class CSocial;
struct CFilePolicy { char pad0[8]; };  // size not known
class CFileSystem {
public:
  bool Exists(const std::string &name, const CFilePolicy &policy);  // 0x7598e8
  bool FileDelete(const std::string &name, const CFilePolicy &policy);  // 0x759ae0
  char pad0[0x58];
  CFilePolicy policy;                 // +0x58, the usual one
};
class CWeapon {
public:
  virtual ~CWeapon();
  virtual void vf2();
  virtual void vf3();
  virtual void vf4();
  virtual void vf5();
  virtual void vf6();
  virtual void vf7();
  virtual void vf8();
  virtual void vf9();
  virtual void vf10();
  virtual void vf11();
  virtual void vf12();
  virtual void Fire();                   // slot 13
  virtual bool Activate(CBloon *target);  // slot 14
  char pad8[0x5c - 0x8];
  int kind;  // +0x5c
};
class CWeaponSlot {
public:
  CWeapon *GetWeapon();  // 0x4befc4
  char pad0[0x10];
  bool active;  // +0x10
};

// Anything with a place on the map.
class CBasePositionable {
public:
  virtual ~CBasePositionable();
  virtual void vf2();
  virtual void vf3();
  virtual void vf4();
  virtual void vf5();
  virtual void vf6();
  virtual void vf7();
  virtual void vf8();
  virtual void vf9();
  virtual void vf10();
  virtual void SetPosition(Vec2 at);  // slot 11
  virtual void SetPosition(float x, float y);  // slot 12
  virtual void vf13();
  virtual void vf14();
  virtual void vf15();
  virtual void vf16();
  virtual void vf17();
  virtual void vf18();
  virtual void vf19();
  virtual void vf20();
  virtual void vf21();
  virtual void vf22();
  virtual void vf23();
  virtual void vf24();
  virtual void vf25();
  virtual void vf26();
  virtual void vf27();
  virtual void vf28();
  virtual void vf29();
  virtual void vf30();
  virtual void vf31();
  virtual void vf32();
  virtual const Vec2 &GetPosition();  // slot 33
};

class CBloon : public CBasePositionable {
public:
  char pad8[0x2ac - 0x8];
  bool paysWhenHit;  // +0x2ac
};

class CBaseTower : public CBasePositionable {
public:
  virtual ~CBaseTower();
  void SetTargetMode(int mode, bool all);  // 0x4b72a0
  void SetTargetPoint(Vec2 at);   // 0x4b7b64
  void SetRangeColour(CColour c);   // 0x4b7944
  void ResetWeapons();                     // 0x4b73fc
  void RefreshWeapons();                   // 0x4b7448
  void Seed(unsigned s) {
    random.seed(s);
    seed = s;
  }
  void SeedAll(const unsigned &s) {
    Seed(s);
    for (unsigned i = 0; i < parts.size(); i++) parts[i]->Seed(s);
  }
  char pad8[0xe8 - 0x8];
  unsigned seed;                      // +0xe8
  char padec[0xf9 - 0xec];
  bool wasFree;                       // +0xf9, came from the premium free towers
  char padfa[0x100 - 0xfa];
  int id;                             // +0x100
  char pad104[4];
  unsigned long type;                 // +0x108
  char pad110[0x118 - 0x110];
  std::vector<CBaseTower *> parts;    // +0x118
  char pad130[0x135 - 0x130];
  bool unknown135;                    // +0x135
  char pad136[0x148 - 0x136];
  bool unknown148;                    // +0x148
  char pad149[0x164 - 0x149];
  unsigned rangeColour;               // +0x164
  char pad168[0x184 - 0x168];
  bool sold;                          // +0x184
  char pad185[0x190 - 0x185];
  int level[2];                       // +0x190
  unsigned spent;                     // +0x198
  int unknown19c;                     // +0x19c
  char pad1a0[0x1e0 - 0x1a0];
  std::vector<CWeaponSlot *> weapons;  // +0x1e0
  char pad1f8[0x2e8 - 0x1f8];
  MinStd random;            // +0x2e8
  char pad2ec[2];
  bool unknown2ee;                    // +0x2ee
  char pad2ef[0x2f4 - 0x2ef];
  int owner;                          // +0x2f4, player
};
class CAircraft : public CBaseTower {
public:
  virtual ~CAircraft();
  void SetFlightPath(int path, bool send);   // 0x4b3d94
  void SetFlightMode(int mode);              // 0x4b3e60
  void SetFollowPoint(Vec2 at);     // 0x4b4ba8
  int flightMode;                            // +0x2f8
  int lastFlightMode;                        // +0x2fc
  char pad300[0x340 - 0x300];
  int carried;                               // +0x340
  Vec2 redeployTo;                           // +0x344
  bool unknown34c, unknown34d;               // +0x34c
  int unknown350;                            // +0x350
  char pad354[4];
  void *unknown358;                          // +0x358
  bool redeploying;                          // +0x360
  char pad361[0x368 - 0x361];
  void SetPatrol(Vec2 from, Vec2 to) {
    patrolFrom = from;
    patrolTo = to;
    patrolLeg = 0;
  }
  Vec2 patrolFrom, patrolTo;                 // +0x368
  int patrolLeg;                             // +0x378
  char pad37c[0x3d0 - 0x37c];
  CBaseTower *padTower;                      // +0x3d0
};

struct NewTower {
  float wait;          // until it starts to work, -1 = never
  CBaseTower *tower;
};
class CTowerManager {
public:
  CBaseTower *Find(int id);         // 0x440a60
  CBaseTower *FindWaiting(int id);  // 0x440a8c
  void LoadSounds();                // 0x44178c
  void Sort();                      // 0x440a44
  void UpgradeTower(CBaseTower *tower, int path, bool free);          // 0x441010
  virtual ~CTowerManager();
#define V(n) virtual void vf##n();
  virtual void Add(CBaseTower *tower);  // slot 2
  V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10)
#undef V
  virtual void AddTargetPoints(SGameNetTick *tick);  // slot 11
  std::vector<CBaseTower *> towers;  // +0x8
  char pad20[0x58 - 0x20];
  std::vector<NewTower> waiting;     // +0x58
};
class CWeaponTask;
class CCollectableTask {
public:
  bool IsClaimable();   // 0x56b948
  bool IsCollected();   // 0x56b968
  void Collect();       // 0x56bdfc
};
class CWeaponTaskManager {
public:
  void FindTasksInRange(int kind, const Vec2 &at, float range, std::vector<CCollectableTask *> *out);  // 0x446cb0
};
class CRoundManager {
public:
  bool AllWavesSpawned();  // 0x4312b4
  void StartNextRound();   // 0x431ef8
  void AddRoundFile(const std::string &file);  // 0x4312c8, once each
  void ResetBonuses(int round);  // 0x43144c
  void GiveRoundBonuses(int round);  // 0x431e4c
  int GetBloonCount();     // 0x43214c, not traced
  float GetLength();       // 0x432138, not traced
  inline void SetRound(int r);
  class CGameSystemPointers *systems;
  char pad8[0x28 - 0x8];
  int round;           // +0x28
  int unknown2c;       // +0x2c
  float unknown30;     // +0x30
  bool unknown34;      // +0x34
};
class CSparkEffect;
class CBloonManager {
public:
  void LoadSounds();                // 0x4046bc
  virtual ~CBloonManager();
  std::vector<CBloon *> bloons;  // +0x8
  char pad20[0x30d0 - 0x20];
  CSparkEffect *hits;            // +0x30d0
};
class CSparkEffect {
public:
  void Show(const Vec2 &at);  // 0x42c198
};
struct SLabInfo {
  std::string name;
  std::string description;                         // +0x18
  std::string levelDescription;                    // +0x30
  std::string icon;                                // +0x48
  std::vector<unsigned> levelGateway;              // +0x60, points a level needs
  struct Level {
    json_spirit::mObject factoryData;              // changes to the files that factories read
    char pad18[0x148 - 0x18];
  };
  std::vector<Level> levels;                       // +0x78
};
template <class InfoType, class ProductType> class CBaseFactory;
typedef CBaseFactory<SLabInfo, SLabInfo> CLabFactory;
class CFileSystem;
struct SCoopState {
  char pad0[0x6e4];
  bool coop;                                       // +0x6e4
};
class CTextureManager;
class CGameData;
struct PlayArea { float left, right, top, bottom; };
class CMap {
public:
  CMap(CGameSystemPointers *systems);              // 0x456194
  ~CMap();                                         // 0x4562ec
  // Reads the masks, pictures and paths of a track.
  bool Load(const std::string &track, int kind, Vec2 *at, bool unknown4, bool plain);  // 0x456be4
  std::string GetName() const { return name; }
  static float GetBorder();                        // 0x4574dc
  bool OnPlinth(CBaseTower *tower, void **which);  // 0x4569f8
  std::string name;
  std::string music;                               // +0x18
  char pad30[0x38 - 0x30];
  CPropManager *props;                             // +0x38
  char pad40[0x48 - 0x40];
  PlayArea area;                                   // +0x48
  char pad58[0xb8 - 0x58];
  int flags;                                       // +0xb8, 2 = snow
};
class CTowerFactory {
public:
  struct Info {
    char pad0[0x391];
    bool hidden;  // +0x391
  };
  Info *GetInfoByType(unsigned long type);               // 0x390d24
  CBaseTower *CreateByName(std::string name, int id);  // 0x3e2730
  void Clear();                                          // 0x3e38c0
  void ApplyProfile(class CPlayerProfile *p, int side);  // 0x3e2f24
  virtual ~CTowerFactory();
  virtual void vf2();
  virtual void vf3();
  virtual void Finish();       // slot 4
  char pad8[0x80 - 0x8];
  CFlagStringConvertor names;  // +0x80
  char padff[0x118 - 0xa0];
  bool loaded;                 // +0x118
  bool unknown119;
  bool ready;                  // +0x11a
};
class CModifierFactory {
public:
  void Clear();                                // 0x3f9a80
  void ApplyProfile(class CPlayerProfile *p);  // 0x3f9704
};
struct RoundSeed {
  void SeedAll(const unsigned &s) { random.seed(s); }
  char pad0[0xa4];
  MinStd random;        // +0xa4
  unsigned seed;        // +0xa8
};

// The game a Bloon hunt starts with.
struct SHunt {
  char pad0[0x20];
  std::string track;                 // +0x20
  char pad38[0x40 - 0x38];
  int health;                        // +0x40
};

class CGameSystemPointers {
public:
  void Clear();                       // 0x39fbe4
  void SetData(CGameData *d) { data = d; }
  void SetMap(CMap *m) { map = m; }
  void SetRules(CGameRules *r) { rules = r; }
  char pad0[8];
  CTextureManager *textures;          // +0x8
  char pad10[0x20];
  CFileSystem *files;                 // +0x30
  char pad38[0x28];
  CSocial *social;                    // +0x60
  char pad68[0x78 - 0x68];
  CConnection *connection;            // +0x78
  char pad80[0xc8 - 0x80];
  CEventManager *events;              // +0xc8
  char padd0[0xe0 - 0xd0];
  CBloonManager *bloons;              // +0xe0
  CWeaponTaskManager *tasks;          // +0xe8
  CTowerManager *towers;              // +0xf0
  CRoundManager *rounds;              // +0xf8
  char pad100[0x108 - 0x100];
  CTowerManager *aircraft;            // +0x108
  char pad110[0x118 - 0x110];
  SHunt *hunt;                        // +0x118
  char pad120[0x138 - 0x120];
  CTowerFactory *towerFactory;        // +0x138
  CModifierFactory *weaponFactory;    // +0x140
  CModifierFactory *upgradeFactory;   // +0x148
  char pad150[0x158 - 0x150];
  RoundSeed *roundFactory;            // +0x158
  char pad160[0x170 - 0x160];
  CLabFactory *labs;                  // +0x170
  char pad178[0x180 - 0x178];
  CPlayerProfile *profile;            // +0x180
  CGameData *data;                    // +0x188
  CGameRules *rules;                  // +0x190
  CMap *map;                          // +0x198
  char pad1a0[0x1b0 - 0x1a0];
  SCoopState *coop;                   // +0x1b0
  char pad1b8[0x1d0 - 0x1b8];
  CBloonAbilityList *abilities;       // +0x1d0
  char pad1d8[0x1e8 - 0x1d8];
  CTheCrucibleManager *crucible;      // +0x1e8
  CMixNMatchManager *mixNMatch;       // +0x1f0
  CPreferredMonkeyManager *preferredMonkeys;  // +0x1f8
  CMonkeyTeamManager *monkeyTeams;    // +0x200
};

inline void CRoundManager::SetRound(int r) {
  round = std::max(r, 0);
  CRoundSetEvent *event = new CRoundSetEvent(round);
  systems->events->Dispatch(event);
  unknown2c = GetBloonCount();
  unknown30 = GetLength();
}
bool HasBit(unsigned long bits, int n);  // 0x4aafa0

#include "base_factory.h"

class CGameRuleFactory : public CBaseFactory<SGameRulesInfo, CGameRules> {
public:
  CGameRuleFactory();                                                     // 0x3bbf40
  SGameRulesInfo *ApplyAdjustment(const json_spirit::mObject &object);    // 0x3bc18c
  virtual SGameRulesInfo *Create(const json_spirit::mObject &object);
  virtual CGameRules *Instantiate(SGameRulesInfo *info, int id);
  SGameRulesInfo *base;                                                   // +0x80, rules to change instead of new ones
  bool copiesBase;
  bool adjusting;
};

class CGameSetupFactory : public CBaseFactory<SGameSetup, SGameSetup> {
public:
  CGameSetupFactory();                                                    // 0x3c1b98
  SGameSetup *ApplyAdjustment(const json_spirit::mObject &object);        // 0x3c1de4
  virtual SGameSetup *Create(const json_spirit::mObject &object);
  virtual SGameSetup *Instantiate(SGameSetup *info, int id);
  SGameSetup *base;                                                       // +0x80, a setup to change instead of a new one
  bool copiesBase;
  bool adjusting;
};

// What the other player brings into a co-op game.
struct SPartnerInfo {
  std::string unknown0;
  float cash;                          // +0x18, sent to this player
  int freeplayDecision;                // +0x1c
  void *unknown20;
  std::vector<std::string> unknown28;
  std::vector<unsigned> unknown40;
  std::vector<std::string> unknown58;
  std::vector<std::string> labs;       // +0x70
  std::vector<unsigned> labValues;     // +0x88
  unsigned long unknowna0;             // +0xa0, bits
};

// What two of the seasonal events give in this game. Names from their managers, the fields' are ours.
struct SPreferredMonkeyInfo {
  bool IsActive() const {
    return !id.empty() && index >= 0 && !towers.empty() && towers.begin()->second != 0 && !track.empty() && end != 0;
  }
  std::map<std::string, int> towers;   // how many of each are needed
  std::string building;                // +0x18, not traced
  std::string track;                   // +0x30
  unsigned long end;                   // +0x48
  std::string id;                      // +0x50
  int index;                           // +0x68
  int unknown6c;
  float towerDiscount, upgradeDiscount;  // +0x70
  float unknown78;
  int unknown7c;
};
struct SMonkeyTeamInfo {
  bool IsActive() const { return !id.empty() && index >= 0 && towers.size() > 0 && !track.empty() && end != 0; }
  std::vector<std::string> towers;
  std::string track;                   // +0x18
  unsigned long end;                   // +0x30
  std::string id;                      // +0x38
  int index;                           // +0x50
  float towerDiscount, upgradeDiscount;  // +0x54
  float unknown5c;
};
// The limits of two events: five numbers and two tables, not traced.
struct SEventLimits {
  int unknown0[5];
  std::map<unsigned, unsigned> unknown18, unknown30;
};
struct SCrucibleInfo {
  bool IsActive() const { return !id.empty() && index >= 0 && !track.empty() && end != 0; }
  std::string track;
  SEventLimits limits;                 // +0x18
  unsigned long end;                   // +0x60
  std::string id;                      // +0x68
  int index;                           // +0x80
};
struct SMixNMatchInfo {
  bool IsActive() const { return !id.empty() && index >= 0 && !track.empty() && end != 0; }
  std::string track;
  bool unknown18, unknown19;
  SEventLimits limits;                 // +0x20
  unsigned long end;                   // +0x68
  std::string id;                      // +0x70
  int index;                           // +0x88
};
class CTheCrucibleManager {
public:
  void ApplyPlinthBoost(CBaseTower *tower, CBaseTower *hero);  // 0x43cf48
  SCrucibleInfo GetInfo(int index, std::string id);         // 0x43b1f0
};
class CMixNMatchManager {
public:
  SMixNMatchInfo GetInfo(int index, std::string id);        // 0x41b504
};
class CPropManager {
public:
  void SetFrameRate(float rate);                            // 0x55f4e8, not traced
  void AddProp(std::string file);                    // 0x55f484
};
class CPreferredMonkeyManager {
public:
  SPreferredMonkeyInfo GetInfo(int index, std::string id);  // 0x42e420
};
class CMonkeyTeamManager {
public:
  SMonkeyTeamInfo GetInfo(int index, std::string id);       // 0x4208c8
};

// The numbers of the running game.
class CGameData {
public:
  CGameData(CGameSystemPointers *systems, int side);  // 0x45f024
  ~CGameData();                              // 0x45f4a8
  static std::string GetFileName(int mode);  // 0x45fc50, of the saved game
  void Load(int mode, bool unknown);         // 0x45fcd8
  // What the menus handed over. Most of it isn't traced.
  void Setup(const std::string &map, const std::string &unknown28, const std::string &unknown58, int mode, int unknown8, int kind,
             SGameSetup *setup, void *specialties, bool unknowna2, bool unknowna3, bool unknowna4, int unknowna8,
             std::string unknown188, int unknown1a0, int unknown1a4, std::string unknownc8, int unknowne4, int unknowne8,
             int unknowne0, int unknownec, float unknownf0, float unknownf4, void *unknownf8, int unknown100,
             json_spirit::mObject extraRules, unsigned long allowedTowers);  // 0x470ee4
  void SetPreferredMonkey(const SPreferredMonkeyInfo &info);  // 0x471978
  const SPreferredMonkeyInfo *GetPreferredMonkey() const;     // 0x4719e8
  void SetMonkeyTeam(const SMonkeyTeamInfo &info);            // 0x4719f0
  void SetCrucible(const SCrucibleInfo &info);                // 0x471a50
  void SetMixNMatch(const SMixNMatchInfo &info);              // 0x471aec
  const SMonkeyTeamInfo *GetMonkeyTeam() const;               // 0x471a48
  void AddCash(double amount);               // 0x4713a8
  void GiveFreeTower(unsigned long type);    // 0x45faa0
  bool HasAgents();                          // 0x45f84c
  void SetLives(int n) { lives = n; }
  void SetSide(int s) { side = s; }
  void SetPartnerName(const std::string &n) { partnerName = n; }
  char pad0[0x18];
  bool Save();                               // 0x465c08
  void SetTime(double t) { time = t; }
  double time;           // +0x18
  bool unknown20;        // +0x20
  char pad21[0x78 - 0x21];
  int unknown78;         // +0x78
  char pad7c[0x90 - 0x7c];
  int lives;             // +0x90
  char pad94[0x98 - 0x94];
  double cash;           // +0x98
  int round;             // +0xa0
  char pada4[0xf0 - 0xa4];
  bool unknownf0;        // +0xf0
  char padf1[0x178 - 0xf1];
  bool unknown178;       // +0x178
  char pad179[0x1a8 - 0x179];
  int side;              // +0x1a8, this player's number
  std::string partnerName;  // +0x1b0
  SPartnerInfo partner;  // +0x1c8
  int nextTowerId;       // +0x270
  char pad274[0x280 - 0x274];
};

class CPlayerProfile {
public:
  void GiveFreeTower(unsigned long type);        // 0x4778ac
  void *GetSpecialtyList();                      // 0x4a7864
  ~CPlayerProfile();                             // 0x39c1a4
  void Update(CFileSystem *files);               // 0x48ab20
  bool HasAchievement(const std::string &id);    // 0x475a38
  void GiveAchievement(const std::string &id, bool save);  // 0x47696c
  struct Medals {
    char pad0[0x19];
    bool unknown19, unknown1a, unknown1b;
  };
  Medals *GetTrack(std::string track);           // 0x4a6598
  bool HasBadge(const std::string &name);        // 0x4a6ef0
  char pad0[0x28];
  size_t rank;                                   // +0x28
  char pad30[0x298 - 0x30];
  unsigned long unknown298;                      // +0x298, bits
  char pad2a0[0x300 - 0x2a0];
  std::vector<std::string> labs;                 // +0x300, what was bought in the lab
  char pad318[0x348 - 0x318];
  long popped;                                   // +0x348
  void GiveMonkeyMoney(int amount, bool save);   // 0x4a5898
  const float &GetLabValue(const std::string &name);  // 0x4756a4
  bool HasPremium(const std::string &name);      // 0x476008
  bool HasSeen(const std::string &popup);        // 0x475d20
  bool HasAgents();                              // 0x4a5c78
};

struct CMusic {
  static CMusic *Get();                          // 0x415970
  void Play(std::string file);                   // 0x415f10
  char pad0[0x54];
  float speed;                                   // +0x54
};

class CSound {
public:
  static CSound *Get();                          // 0x433664
  void SetGroup(int group, bool unknown);        // 0x4339fc
};
class CConnection {
public:
  bool IsAlive();                                // 0x7cb290
  void Close(bool unknown);                      // 0x7cb2ac
};
class CTextureManager {
public:
  void *GetGroup(const std::string &name);       // 0x84d848
  SSpriteInfo *GetSpriteInfoPtr(const std::string &texture, const std::string &sprite);  // 0x84f148
  SCompoundSpriteDef *GetCompoundSprite(const std::string &folder, const std::string &file, bool keep);  // 0x84ffd4
};
class CTransitions {
public:
  struct Step {
    char pad0[0x1c];
    int state;                                   // +0x1c, 1 = running, 2 = done
  };
  struct Sequence {
    char pad0[0x28];
    std::vector<Step *> steps;                   // +0x28
    int current;                                 // +0x40
  };
  bool Resolve(int *id, bool create);            // 0x862238
  float Value(int id);                           // 0x8622d8
  void Set(int id, int curve, int unknown3, int unknown4, float from, float to, float seconds, bool unknown5);  // 0x862a00
  void Restart(int id);                          // 0x86239c
  void Start(int id);                            // 0x862300
  int State(int id) {
    if (!Resolve(&id, false)) return 0;
    Sequence *s = sequences[id];
    if (s->current < 0 || s->current >= (int)s->steps.size()) return 0;
    return s->steps[s->current]->state;
  }
  char pad0[0x10];
  Sequence **sequences;                          // +0x10
};
class CFriend {
public:
  virtual ~CFriend();
  virtual void vf2();
  virtual void vf3();
  virtual bool IsConnected();                    // slot 4
  virtual void Left();                           // slot 5
  virtual void vf6();
  virtual void vf7();
  virtual void vf8();
  virtual void vf9();
  virtual void vf10();
  virtual std::string GetName();                 // slot 11
};
struct SLanguage;
class CLoc {
public:
  std::string GetText(unsigned id, const SLanguage *language);  // 0x7d5b10
};
Vec2 Lerp(const Vec2 &a, const Vec2 &b, float t);  // 0x879b80

// What a leaderboard or an achievement is sent as.
struct SScore {
  SScore() : score(0), unknown50(0), unknown54(false) {}
  std::string board;
  long score;             // +0x18
  std::string unknown20, unknown38;
  int unknown50;          // +0x50
  bool unknown54;         // +0x54
};
struct SAchievementProgress {
  SAchievementProgress() : percent(0), unknown1c(-1) {}
  std::string id;
  float percent;          // +0x18
  int unknown1c;          // +0x1c
};
class CSocial {
public:
#define V(n) virtual void vf##n();
  virtual ~CSocial();
  V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(20) V(21)
  V(22) V(23) V(24) V(25) V(26) V(27)
#undef V
  virtual void SendScore(SScore score);          // slot 28
};

struct IScreenData {
  virtual ~IScreenData() {}
};
struct SAddFlags {  // 1 = close the others, 16 = sets +0x110 of the screen
  SAddFlags(int f) : flags(f) {}
  int flags, unused;
};
class CBaseScreen {
public:
  CBaseScreen(const std::string &name);        // 0x75d160
  virtual ~CBaseScreen();
  virtual void vf2();
  virtual void Init();              // slot 3
  virtual void Uninit();            // slot 4
  virtual void vf5();
  virtual void vf6();
  virtual void vf7();
  virtual void vf8();
  virtual void vf9();
  virtual void vf10();
  virtual void vf11();
  virtual void vf12();
  virtual void vf13();
  virtual void vf14();
  virtual void vf15();
  virtual void vf16();
  virtual void UpdateFixedStep(const float &dt);  // slot 17
  virtual void vf18();
  virtual void vf19();
  virtual void vf20();
  virtual void vf21();
  virtual void vf22();
  virtual void vf23();
  virtual void vf24();
  void Remove(CBaseScreen *screen);  // 0x75d8e8
  void Add(CBaseScreen *screen, IScreenData *data, float z, const SAddFlags &flags);  // 0x75dcf4
  class CTextureManager *textures;  // +0x8
  char pad10[0x30 - 0x10];
  CFileSystem *files;               // +0x30
  class CScreenManager *screens;    // +0x38
  char pad40[0x50 - 0x40];
  class CTransitions *sequencer;      // +0x50
  char pad58[0x78 - 0x58];
  CConnection *connection;          // +0x78
  char pad80[0xa8 - 0x80];
  std::map<int, class CFriend *> *friends;  // +0xa8
  char padb0[0xb8 - 0xb0];
  class CLoc *loc;                  // +0xb8
  char padc0[0x158 - 0xc0];
};
class CScreenManager {
public:
  CBaseScreen *Find(const std::string &name);  // 0x75d7c8
};
class CGameHudScreen_Phone : public CBaseScreen {
public:
  virtual ~CGameHudScreen_Phone();
  void ShowWaiting(bool waiting);              // 0x71bd50
  void ShowPause();                            // 0x720dd8
};
class CBloonsBaseScreen : public CBaseScreen {
public:
  CBloonsBaseScreen(const std::string &name, CGameSystemPointers *s) : CBaseScreen(name), systems(s) {}
  virtual ~CBloonsBaseScreen() {}
  virtual void vf14();
  CGameSystemPointers *systems;                // +0x158
  std::vector<void *> unknown160;              // +0x160
  boost::shared_ptr<void> unknown178;          // +0x178
};
class CBaseButton {
public:
  char pad0[0x80];
  std::string name;  // +0x80
};
class IButtonDelegate {
public:
  IButtonDelegate();                           // 0x757f10
  virtual ~IButtonDelegate();
  virtual void OnButton(CBaseButton *button) = 0;
  virtual void button3();                          // 0x758304
  virtual void button4();                          // 0x7583c0
  virtual void button5();                          // 0x758658
  virtual void button6();                          // 0x75817c
  virtual void button7();                          // 0x75828c
  char pad8[0x70 - 0x8];
};
class ITransitionLoader {
public:
  virtual ~ITransitionLoader() {}
  virtual bool IsLoaded() = 0;
  virtual bool IsReady() = 0;
  virtual void loader4() {}
  virtual void loader5() {}
  virtual void OnTransitionDone() = 0;
};

// What the menus hand to the game screen.
struct Int3 { int v[3]; };
struct SGameScreenPacket : public IScreenData {
  struct Named {
    std::string name;
    int value;  // -1 = none
  };
  SGameScreenPacket();                 // 0x41dba4
  virtual ~SGameScreenPacket();        // 0x41dec4
  int unknown8;                        // +0x8
  int kind;                            // +0xc, 3 = no real game
  int mode;                            // +0x10
  boost::optional<unsigned long> allowedTowers;  // +0x18, one bit per type
  std::string unknown28, unknown40, unknown58;
  std::vector<std::string> modes;       // +0x70, files in GameModeDefinitions
  std::string track;                    // +0x88
  bool unknowna0, unknowna1, unknowna2, unknowna3, unknowna4;
  int unknowna8, unknownac;
  std::string unknownb0, unknownc8;
  int unknowne0, unknowne4, unknowne8, unknownec;
  float unknownf0, unknownf4;
  void *unknownf8;
  int unknown100;
  Named preferredMonkey, crucible, mixNMatch, monkeyTeam;  // +0x108
  std::string unknown188;              // +0x188
  int unknown1a0, unknown1a4;          // +0x1a0
  int side;                            // +0x1a8, 0 = host
  bool coop;                           // +0x1ac
  int unknown1b0;                      // +0x1b0
  SPartnerInfo partner;                // +0x1b8
  CBaseTower *hero;                    // +0x260
  json_spirit::mObject extraRules;     // +0x268
};

#define NET(n) CObserver<CGameNetworkEvent<(eNetworkEventType)n> >
class CInGameBorders : public CBaseScreen {
public:
  CInGameBorders(CGameSystemPointers *systems);  // 0x5db2e8
  char pad158[0x1b8 - 0x158];
};
class CScreenFactory;
CBaseScreen *CreateScreen(const std::string &name, int device, CGameSystemPointers *systems);  // 0x59bfd8
class CScreen {
public:
  static CScreen *Instance();                    // 0x7a4e2c
  int GetWidth() const { return width; }
  int GetHeight() const { return height; }
  static bool HasSideBar() { return Instance()->device == 0 && (float)Instance()->width / Instance()->scale >= Instance()->minWidth; }
  int width, height;
  char pad8[0x2c - 0x8];
  float scale;                                   // +0x2c
  char pad30[0x40 - 0x30];
  int device;                                    // +0x40
  char pad44[0x4c - 0x44];
  int minWidth;                                  // +0x4c
};
struct NamePair { std::string name, value; };
int BadgeCount();                                // 0x3affb8
const NamePair *Badges();                        // 0x3affc0
int TrackCount();                                // 0x3afe8c
const NamePair *TrackNames();                    // 0x3afe94
class CGameScreen;
struct SGameHudData : public IScreenData {
  SGameHudData(CGameScreen *s, const struct SGameScreenPacket *p) : screen(s), packet(p) {}
  CGameScreen *screen;
  const SGameScreenPacket *packet;
};
struct SInGameBordersData : public IScreenData {
  SInGameBordersData(CGameScreen *s) : screen(s) {}
  CGameScreen *screen;
};

class CGameScreen : public CBloonsBaseScreen,
                    public IButtonDelegate,
                    public CObserver<CBloonPoppedEvent>,
                    public CObserver<CBloonEscapedEvent>,
                    public CObserver<CRoundStartedEvent>,
                    public CObserver<CRoundEndedEvent>,
                    public CObserver<CGiveMoneyEvent>,
                    public CObserver<CGiveLivesEvent>,
                    public CObserver<CGiveMonkeyMoneyEvent>,
                    public CObserver<CGiveAgentEvent>,
                    public CObserver<CTowerUnlockedEvent>,
                    public CObserver<CTowerLeveledUpEvent>,
                    public CObserver<CTipPopupEvent>,
                    public CObserver<CLostGameEvent>,
                    public CObserver<CWonGameEvent>,
                    public CObserver<CTowerPurchaseAgentEvent>,
                    public CObserver<CMoneyUpdatedEvent>,
                    public ITransitionLoader,
                    public CObserver<CBloonDamagedEvent>,
                    public CObserver<CBloonStunProjectileEvent>,
                    public CObserver<CTowerSpawnedEvent>,
                    public CObserver<CTowerMovedEvent>,
                    public CObserver<CDisconnectGameEvent>,
                    public NET(15), public NET(16), public NET(13), public NET(14), public NET(18),
                    public NET(35), public NET(19), public NET(28), public NET(8), public NET(31),
                    public NET(34), public NET(32), public NET(33), public NET(20), public NET(9),
                    public NET(27), public NET(30), public NET(21), public NET(29), public NET(38),
                    public NET(40), public NET(39), public NET(17), public NET(42) {
public:
  CGameScreen(CGameSystemPointers *systems);    // 0x5b9198
  virtual ~CGameScreen();
  virtual void On(CBloonPoppedEvent *event, bool *stop);
  virtual void On(CBloonEscapedEvent *event, bool *stop);
  virtual void On(CRoundStartedEvent *event, bool *stop);
  virtual void On(CRoundEndedEvent *event, bool *stop);
  virtual void On(CGiveMoneyEvent *event, bool *stop);
  virtual void On(CGiveAgentEvent *event, bool *stop);
  virtual void On(CGiveLivesEvent *event, bool *stop);
  virtual void On(CGiveMonkeyMoneyEvent *event, bool *stop);
  virtual void On(CTowerUnlockedEvent *event, bool *stop);
  virtual void On(CTowerLeveledUpEvent *event, bool *stop);
  virtual void On(CTipPopupEvent *event, bool *stop);
  virtual void On(CLostGameEvent *event, bool *stop);
  virtual void On(CWonGameEvent *event, bool *stop);
  virtual void On(CTowerPurchaseAgentEvent *event, bool *stop);
  virtual void On(CBloonDamagedEvent *event, bool *stop);
  virtual void On(CBloonStunProjectileEvent *event, bool *stop);
  virtual void On(CTowerSpawnedEvent *event, bool *stop);
  virtual void On(CTowerMovedEvent *event, bool *stop);
  virtual bool IsLoaded();
  virtual bool IsReady();
  virtual void OnTransitionDone();
  virtual void OnButton(CBaseButton *button);
  virtual void On(CDisconnectGameEvent *event, bool *stop);
  virtual void On(CMoneyUpdatedEvent *event, bool *stop);
#define ON(n) virtual void On(CGameNetworkEvent<(eNetworkEventType)n> *event, bool *stop);
  ON(13) ON(15) ON(16) ON(14) ON(18) ON(35) ON(19) ON(28) ON(8) ON(31) ON(34) ON(32) ON(33) ON(27)
  ON(21) ON(20) ON(9) ON(30) ON(29) ON(38) ON(40) ON(39) ON(17) ON(42)
#undef ON

  void Send(const SNetworkEventData &data) { SendNetworkEvent(data, systems->connection); }
  bool PartnerIsBehind() { return setup.coop && data->round > partnerRound; }
  double WhenToStart();                         // 0x5d3b88
  void AddPopup(CPopupEvent *event) { popups.push(event); }
  void Continue();                              // 0x5be81c
  virtual void vf5();                           // 0x5c3c08
  virtual void vf7();                           // 0x5c4b00
  virtual void UpdateFixedStep(const float &dt);  // 0x5ce0a8
  bool CanSave();                               // 0x5c04cc
  void StartMusic();                            // 0x5c2988
  void StartSnow();                             // 0x5c2a20
  // Loads the map and puts it in the middle, with a border at the side on wide screens.
  void SetupCoopProfile(const SGameScreenPacket &packet);  // 0x5c13d8
  void LoadMap(std::string track, int unused, bool unknown3, bool unknown4, bool unknown5);  // 0x5c0510
  void AddScreens(const SGameScreenPacket &packet);                            // 0x5c2870
  void ResetMusic();                            // 0x5c39a4
  void SendPopCount();                          // 0x5c3a2c
  void SetupGameRules(const SGameScreenPacket &packet);  // 0x5c0978
  void SetupGameSetup(const SGameScreenPacket &packet, bool resumed);  // 0x5c1a54
  void ResetRound();                            // 0x5bf6b0
  void ContinueAfterLoss();                     // 0x5c3c8c
  void Pause(bool menu);                        // 0x5c3ce4
  bool TryResume();                             // 0x5c4058
  PlayArea GetPlayArea(const int &side);        // 0x5c4968
  void Resume();                                // 0x5c499c
  void Save();                                  // 0x5c4abc
  void LostConnection();                        // 0x5c4b4c
  void ReloadProfiles();                        // 0x5c4d40
  void ProcessGame();                           // 0x5c54cc
  void SendNetTick();                           // 0x5ca7d0
  void ProcessPopUps();                         // 0x5ca8bc
  bool CanGiveAchievement(const std::string &id);  // 0x5cd25c
  float TrackProgress();                        // 0x5cd4fc
  void BadgeProgress(std::vector<SAchievementProgress> *out);  // 0x5cd5e8
  CPlayerProfile *GetSkinData(int side);        // 0x5be108
  void ContinueAlone();                         // 0x5d3d98
  void QuitBloonHunt();                         // 0x5d3f24
  void StartRound(bool wait);                   // 0x5ca25c
  void ToggleFastForward();                     // 0x5c49b8
  void SellTower(CBaseTower *tower);            // 0x5cdbc8
  void SaveResult(int round, bool won);         // 0x5ccccc
  void OnSuperMonkeyHit(float damage);          // 0x5cee20
  static void SendTowerUpgraded(CGameSystemPointers *systems, CBaseTower *tower);  // 0x5d5928
  static void Overclock(CGameSystemPointers *systems, CBaseTower *tower, CWeapon *weapon, const Vec2 &at);  // 0x5d526c

  struct LaterPopup {
    bool operator()(const CPopupEvent *a, const CPopupEvent *b) const { return a->kind > b->kind; }
  };

  bool unknown4c0;                    // +0x4c0
  bool unknown4c1[3];                 // not set by the constructor
  bool lostIsQuit;                    // +0x4c4, not known what it means
  bool unknown4c5;                    // +0x4c5
  void *unknown4c8;                   // +0x4c8
  bool unknown4d0, unknown4d1;        // +0x4d0
  float unknown4d4, unknown4d8, unknown4dc;  // +0x4d4
  CBloon *hitBloon;                   // +0x4e0
  CSprite *unknown4e8;
  class CSprite *flyingAgent;         // +0x4f0
  int flightAt, flightScale;          // +0x4f8, sequences
  Vec2 flight[4];                     // +0x500, the flying agent's curve
  unsigned long flyingAgentType;      // +0x520, not set by the constructor
  bool countHits;                     // +0x528
  bool unknown529, unknown52a;
  float unknown52c, hitDamage, hitLimit;  // +0x52c
  SGameScreenPacket setup;            // +0x538
  Vec2 mapOffset;                     // +0x7b8
  char pad7c0[0x7d0 - 0x7c0];
  float step;                         // +0x7d0, seconds in a tick
  float left;                         // +0x7d4, time not run yet
  float speed;                        // +0x7d8
  bool paused;                        // +0x7dc
  bool fast;                          // +0x7dd
  bool over;                          // +0x7de
  bool unknown7df;                    // +0x7df
  float loseLivesWait;                   // +0x7e0
  std::string unknown7e8;             // +0x7e8
  bool unknown800;                    // +0x800
  void *unknown808;
  CBasePositionableObject *border;    // +0x810, beside the map
  CMap *map;                          // +0x818
  CGameRules *rules;                          // +0x820
  SGameSetup *gameSetup;              // +0x828
  CGameData *data;                    // +0x830
  void *unknown838, *unknown840, *unknown848, *unknown850, *unknown858;
  CSprite *unknown860;
  bool unknown868, unknown869, unknown86a, unknown86b;  // +0x868
  int unknown86c;
  std::vector<IEvent *> unknown870;     // +0x870
  CBaseTower *hero;                   // +0x888, what the plinth and the hit counter work with
  CPlayerProfile *profile;            // +0x890
  CPlayerProfile *profiles[2];        // +0x898
  std::vector<IEvent *> unknown8a8;     // +0x8a8
  std::vector<CParticleEmitter *> snow;  // +0x8c0
  PARTICLES::CParticleModifier *unknown8d8, *unknown8e0, *snowFall;
  void *unknown8f0;
  bool partnerReady;                  // +0x8f8
  int partnerRound;              // +0x8fc
  float unknown900;                   // +0x900
  bool moneyChanged;                  // +0x904
  int unknown908, unknown90c, unknown910;  // +0x908
  std::priority_queue<CPopupEvent *, std::vector<CPopupEvent *>, LaterPopup> popups;  // +0x918
};
double Now();                         // 0x3a063c
static_assert(sizeof(SGameScreenPacket) == 0x280 && sizeof(CGameScreen) == 0x938, "layout");
