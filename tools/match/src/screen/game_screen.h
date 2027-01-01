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
#include <ctime>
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
  void DrawBelow();  // 0x3fdd2c
  void DrawAbove();  // 0x3fdd78
};
class CMonkeyTeamManager;
class CSocial;
class CBaseScreen;
struct SPlatformInfo {
  char pad0[0x2c];
  bool HasShop() const { return hasShop; }
  bool hasShop;                       // +0x2c, false also doubles what a bloon hunt pays; name is a guess
  char pad2d[0x78 - 0x2d];
  std::vector<struct SProductDefinition> waiting;  // +0x78, bought and not shown yet; name is a guess
};
struct CFilePolicy { char pad0[8]; };  // size not known
class CFileSystem {
public:
  bool Exists(const std::string &name, const CFilePolicy &policy);  // 0x7598e8
  bool FileDelete(const std::string &name, const CFilePolicy &policy);  // 0x759ae0
  char pad0[0x20];
  CFilePolicy assets;                 // +0x20, the game's own files; name is a guess
  char pad28[0x58 - 0x28];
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
  CBaseTower *GetTower();                // 0x531380
  virtual bool Activate(CBloon *target);  // slot 14
  char pad8[0x5c - 0x8];
  int kind;  // +0x5c
};
// The hero's attack in the seasonal game with a hunted bloon.
class CHuntWeapon : public CWeapon {
public:
  char pad60[0xc0 - 0x60];
  CBloon *target;  // +0xc0
  char padc8[0x158 - 0xc8];
  void SetRange(float a, float b) {
    unknown160 = a;
    unknown164 = b;
  }
  void SetUnknown158(int n) { unknown158 = n; }
  int unknown158;  // +0x158
  int unknown15c;
  float unknown160, unknown164;  // +0x160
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
  virtual void Update(const float &dt);  // slot 3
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
  struct Vec3 GetTotalPosition();     // 0x361010, with the positions of its parents; name is a guess
  Vec2 GetScreenPosition();           // 0x4c96b0, the same without the depth; name is a guess
};

class CBloon : public CBasePositionable {
public:
  unsigned GetTypeFlag();                       // 0x448c34, 1 << type
  void AddFollower(CBasePositionable *what);    // 0x449ca8
  unsigned GetRBE();                            // 0x448c40
  char pad8[0xbc - 0x8];
  float angle;       // +0xbc
  char padc0[0x299 - 0xc0];
  bool givesCash;    // +0x299
  float health;      // +0x29c, not traced
  char pad2a0[0x2ac - 0x2a0];
  bool paysWhenHit;  // +0x2ac
  char pad2ad[0x2b4 - 0x2ad];
  float cashWithBonus;  // +0x2b4
};

class CBaseTower;
// The upgrades and boosts that count for a tower and what it throws.
class CModifierStack {
public:
  struct CTowerStatModifier {
    CTowerStatModifier(const CTowerStatModifier &o);
    ~CTowerStatModifier();
    char pad0[8];
  };
  virtual ~CModifierStack() {}                 // 0x4b6ab8
  virtual void OnAdded(CBaseTower *t);
#define V(n) virtual void vf##n();
  V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(20) V(21)
#undef V
  virtual bool CanTargetCamo(const bool &v) const;  // slot 22, 0x4bd13c
  void Changed();                              // 0x4bdd6c, empty, name is a guess
  std::vector<std::map<unsigned, CTowerStatModifier> > groups;  // +0x8
  CBaseTower *tower;                           // +0x20
};
class CBaseTower : public CBasePositionable {
public:
  static int nextId;                  // 0xb97728
  virtual ~CBaseTower();
  void SetTargetMode(int mode, bool all);  // 0x4b72a0
  void SetTargetPoint(Vec2 at);   // 0x4b7b64
  void OnBloonEscape(CBloon *bloon);  // 0x4b9634
  void SetRangeColour(CColour c);   // 0x4b7944
  void MoveMade(Vec2 to);                  // 0x4b7894
  void TurnMade(float degrees);            // 0x4b78ec
  void PlaceMade();                        // 0x4b93c0
  Vec2 GetWeaponOrigin();                  // 0x4b7cec
  void ResetWeapons();                     // 0x4b73fc
  void RefreshWeapons();                   // 0x4b7448
  void Seed(unsigned s) {
    random.seed(s);
    seed = s;
  }
  void SetId(int n) { id = n; }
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
  char pad185[0x18c - 0x185];
  unsigned age;                       // +0x18c, rounds
  int level[2];                       // +0x190
  unsigned spent;                     // +0x198
  int worth;                          // +0x19c, name is a guess
  CModifierStack modifiers;           // +0x1a0
  char pad1c8[0x1e0 - 0x1c8];
  std::vector<CWeaponSlot *> weapons;  // +0x1e0
  char pad1f8[4];
  int targetMode;                     // +0x1fc, one bit
  char pad200[0x2d8 - 0x200];
  void *unknown2d8;                   // +0x2d8
  char pad2e0[0x2e8 - 0x2e0];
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
  int CountPlaced();                // 0x441944, not those that belong to another tower
  int CountOf(const unsigned long &type);  // 0x441998
  unsigned CountHeroes();           // 0x4419f0, name is a guess
  void AddLater(CBaseTower *tower, float when);  // 0x43f7b4, name is a guess
  void AddPart(CBaseTower *tower);  // 0x43f9f8, name is a guess
  void Sort();                      // 0x440a44
  void UpgradeTower(CBaseTower *tower, int path, bool free);          // 0x441010
  virtual ~CTowerManager();
#define V(n) virtual void vf##n();
  virtual void Add(CBaseTower *tower);  // slot 2
  V(3) V(4) V(5)
  virtual void Draw();                  // slot 6
  V(7) V(8) V(9) V(10)
#undef V
  virtual void AddTargetPoints(SGameNetTick *tick);  // slot 11
  void OnRoundEnded(int round, int unknown);  // 0x441480, name is a guess
  std::vector<CBaseTower *> GetTowers() const { return towers; }
  std::vector<CBaseTower *> towers;  // +0x8
  char pad20[0x58 - 0x20];
  std::vector<NewTower> waiting;     // +0x58
};
class CCollectableTask {
public:
  bool IsClaimable();   // 0x56b948
  bool IsCollected();   // 0x56b968
  void Collect();       // 0x56bdfc
};
class CWeapon;
class CWeaponTask : public CBasePositionableObject {
public:
#define V(n) virtual void vf##n();
  V(48) V(49) V(50)
#undef V
  virtual void Fire(CBloon *bloon, Vec2 at, Vec2 direction);  // slot 51
  void SetWeapon(CWeapon *w);                  // 0x5867d0
  void SetTower(CBaseTower *t);                // 0x5867d8
  void SetModifiers(const CModifierStack &m) {
    modifiers = m;
    modifiers.Changed();
    canTargetCamo = modifiers.CanTargetCamo(canTargetCamo);
  }
  char padc8[0x118 - 0xc8];
  int kind;                                    // +0x118
  char pad11c[0x170 - 0x11c];
  CModifierStack modifiers;                    // +0x170
  bool canTargetCamo;                          // +0x198
};
class COverclockTowerTask : public CWeaponTask {
public:
  virtual ~COverclockTowerTask();
  void *screen;                                // +0x1a0
  bool picked;                                 // +0x1a8
  Vec2 at;                                     // +0x1ac, of the picked tower
};
class CWeaponTaskManager {
public:
  virtual ~CWeaponTaskManager();
  virtual void Add(CWeaponTask *task);         // slot 2
  void Draw(int layers);  // 0x446c00
  void FindTasksInRange(int kind, const Vec2 &at, float range, std::vector<CCollectableTask *> *out);  // 0x446cb0
};
class CRoundManager {
public:
  bool AllWavesSpawned();  // 0x4312b4
  void StartNextRound();   // 0x431ef8
  void AddRoundFile(const std::string &file);  // 0x4312c8, once each
  void ResetBonuses(int round);  // 0x43144c
  void GiveFreeTowers(int round);  // 0x431c64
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
  void PopAll();                    // 0x4048e4
  void Draw(int layers);            // 0x401698
  void DrawHits();                  // 0x4016ec
  void SpawnReverse(CBloon *bloon);  // 0x40154c
  virtual ~CBloonManager();
  virtual void Add(CBloon *bloon);  // slot 2
  std::vector<CBloon *> bloons;  // +0x8
  char pad20[0x30c0 - 0x20];
  class CPath *bossPath;         // +0x30c0
  char pad30c8[8];
  CSparkEffect *hits;            // +0x30d0
};
struct SBloonInfo;
class CBloonFactory {
public:
#define V(n) virtual void vf##n();
  V(0) V(1) V(2)
  virtual SBloonInfo *GetInfo(std::string file);  // slot 3
  V(4) V(5)
  virtual CBloon *Create(SBloonInfo *info, int id);  // slot 6
#undef V
  CBloon *CreateByName(std::string file, int id) {
    SBloonInfo *info = GetInfo(file);
    return info ? Create(info, id) : 0;
  }
  char pad8[0x80 - 0x8];
  CFlagStringConvertor names;       // +0x80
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
    char pad18[0x130 - 0x18];
    std::string text;                              // +0x130, a number for the description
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
  void DrawBottom();                               // 0x456b4c
  void DrawLayer2();                               // 0x456b40
  void DrawLayer4();                               // 0x456b34
  void DrawLayer8();                               // 0x456b14
  static float GetBorder();                        // 0x4574dc
  void Update(const float &dt);                    // 0x4574c4
  bool OnPlinth(CBaseTower *tower, void **which);  // 0x4569f8
  std::string name;
  std::string music;                               // +0x18
  char pad30[0x38 - 0x30];
  CPropManager *props;                             // +0x38
  char pad40[0x48 - 0x40];
  PlayArea area;                                   // +0x48
  struct Place {
    char pad0[0x18];
    std::vector<CBaseTower *> towers;              // +0x18, that stand on it
  };
  bool CanPlace(CBaseTower *tower, Place **on);    // 0x4563b4
  char pad58[0xb8 - 0x58];
  int flags;                                       // +0xb8, 2 = snow
};
class CTowerFactory {
public:
  struct Info {
    char pad0[8];
    std::string icon;  // +0x8
    std::string avatar;  // +0x20, name is a guess
    unsigned cost;     // +0x38
    unsigned rank;     // +0x3c, the player needs for it
    char pad40[0x78 - 0x40];
    std::vector<unsigned> upgradeRanks[2];  // +0x78, by path
    char pada8[0x390 - 0xa8];
    bool unknown390;
    bool hidden;  // +0x391
  };
  Info *GetInfoByType(unsigned long type);               // 0x390d24
  std::string GetName(unsigned long type);               // 0x3de6a4, in the player's language
  CBaseTower *CreateByName(std::string name, int id);  // 0x3e2730
  void Clear();                                          // 0x3e38c0
  void SetRank(size_t rank);                             // 0x3e2820, name is a guess
  void ApplySkins(struct SProjectileSkinInfo *p, int side);  // 0x3e2f24
  virtual ~CTowerFactory();
  virtual void vf2();
  virtual Info *GetInfo(std::string file);  // slot 3
  virtual void Finish();       // slot 4
  char pad8[0x80 - 0x8];
  CFlagStringConvertor names;  // +0x80
  char padff[0x118 - 0xa0];
  bool loaded;                 // +0x118
  bool unknown119;
  bool ready;                  // +0x11a, the Monkey Lab sets it after a change
};
class CModifierFactory {
public:
  void GetTasks(CWeapon *weapon, std::vector<CWeaponTask *> &out);        // 0x3ee644
  CModifierFactory *Clone(CGameSystemPointers *s, bool ownInfos) const;  // 0x3fa4d0
  virtual ~CModifierFactory();
  void Clear();                                // 0x3f9a80
  void ApplySkins(struct SProjectileSkinInfo *p);  // 0x3f9704
};
struct RoundSeed {
  void SeedAll(const unsigned &s) { random.seed(s); }
  char pad0[0xa4];
  MinStd random;        // +0xa4
  unsigned seed;        // +0xa8
};

// The game a Bloon hunt starts with.
struct SHunt {
  bool HasMoved();                   // 0x42a12c, name is a guess
  std::string GetMovedText();        // 0x42a224, name is a guess
  char pad0[4];
  int index;                         // +0x4, name is a guess
  char pad8[0x20 - 0x8];
  std::string track;                 // +0x20
  char pad38[0x40 - 0x38];
  int health;                        // +0x40
  void SetHealth(int n) { health = n; }
  void OnRoundEnded();               // 0x4265ac, name is a guess
  bool IsLastMap() const;            // 0x427d74
};

// The look of towers and projectiles that a bought product gives.
struct SProjectileSkinInfo {
  ~SProjectileSkinInfo();             // 0x39c1a4
  std::string product;
  std::string layout;                 // +0x18, in Assets/JSON/UILayout; name is a guess
  char pad30[0x100 - 0x30];
};
class CPlayerProfile;
class CProjectileSkinDataList {
public:
  virtual ~CProjectileSkinDataList();
  virtual void vf2();
  virtual bool Load(std::string name);  // slot 3
  SProjectileSkinInfo *BuildCombinedSkinData(SProjectileSkinInfo *base, std::vector<std::string> products);  // 0x3c8014
  SProjectileSkinInfo *GetSkinForTower(const std::string &tower);                                              // 0x3c9a40
};
struct SProduct {
  static const SProduct *Find(const std::string &name) noexcept;  // 0x4766ec
  unsigned type;
  const char *name;
  char pad10[0x30 - 0x10];
};

class CDebugXml {
public:
  bool GetValue(const std::string &name);  // 0x778fc4
};

// Names not known.
class CSystem98 {
public:
  virtual void vf0();
  virtual void vf1();
  virtual void vf2();
  virtual void vf3();
  virtual void vf4();
  virtual void vf5();
  virtual void vf6();
  virtual void vf7();
  virtual bool IsOn();                // slot 8, name is a guess
#define V(n) virtual void vf##n();
  V(9)
  virtual void SetOn(bool on);        // slot 10, name is a guess
  V(11) V(12) V(13) V(14)
  virtual void Flush();               // slot 15
  V(16) V(17) V(18) V(19) V(20) V(21) V(22) V(23)
  virtual void SetState(int state);   // slot 24, name is a guess
  V(25) V(26) V(27) V(28) V(29) V(30) V(31) V(32)
  virtual void SetValue(std::string name, std::string value);  // slot 33, name is a guess
#undef V
};
class CEffectList {
public:
  void Load(int kind);                // 0x4100c0, fills the daily quests from the profile; name is a guess
  void SetKind(int kind);             // 0x410a44, not traced
  void Clear();                       // 0x410a9c
  bool IsAnyBought();                // 0x410eac, name is a guess
  char pad0[0x58];
  bool unknown58, unknown59;          // +0x58
};

class CSparkList {
public:
  void Start();                       // 0x52fac4, name is a guess: listens to three tower events
};
class CLateList {
public:
  void Clear();                       // 0x3aa824
  char pad0[0x20];
  bool unknown20;                     // +0x20
};
class CPath {
public:
  const Vec2 GetStartPosition() const;  // 0x557880
};

class CGameSystemPointers {
public:
  void Clear();                       // 0x39fbe4
  void Update(const float &dt);       // 0x39fc80
  void SetData(CGameData *d) { data = d; }
  void SetMap(CMap *m) { map = m; }
  void SetRules(CGameRules *r) { rules = r; }
  char pad0[8];
  CTextureManager *textures;          // +0x8
  char pad10[0x8];
  class CTouchInput *touch;           // +0x18
  struct SVersion *version;           // +0x20, name is ours
  class CFontManager *fonts;                  // +0x28
  CFileSystem *files;                 // +0x30
  CBaseScreen *screens;               // +0x38
  char pad40[0x50 - 0x40];
  class CTransitions *sequencer;      // +0x50
  struct SPlatformInfo *platform;     // +0x58, name is ours
  CSocial *social;                    // +0x60
  class CDebugXml *debug;             // +0x68
  char pad70[0x78 - 0x70];
  CConnection *connection;            // +0x78
  char pad80[0x98 - 0x80];
  class CSystem98 *unknown98;         // +0x98, name not known
  char pada0[0xb8 - 0xa0];
  class CLoc *loc;                    // +0xb8
  char padc0[0xc8 - 0xc0];
  CEventManager *events;              // +0xc8
  char padd0[0xe0 - 0xd0];
  CBloonManager *bloons;              // +0xe0
  CWeaponTaskManager *tasks;          // +0xe8
  CTowerManager *towers;              // +0xf0
  CRoundManager *rounds;              // +0xf8
  char pad100[0x108 - 0x100];
  CTowerManager *aircraft;            // +0x108
  class CSparkList *unknown110;       // +0x110, name not known
  SHunt *hunt;                        // +0x118
  class CMasteryManager *mastery;     // +0x120
  class CEffectList *unknown128;      // +0x128, name not known
  char pad130[0x138 - 0x130];
  CTowerFactory *towerFactory;        // +0x138
  CModifierFactory *weaponFactory;    // +0x140
  CModifierFactory *upgradeFactory;   // +0x148
  CBloonFactory *bloonFactory;        // +0x150
  RoundSeed *roundFactory;            // +0x158
  char pad160[0x168 - 0x160];
  class CBuildingFactory *buildings;  // +0x168, name is ours
  CLabFactory *labs;                  // +0x170
  char pad178[0x180 - 0x178];
  CPlayerProfile *profile;            // +0x180
  CGameData *data;                    // +0x188
  CGameRules *rules;                  // +0x190
  CMap *map;                          // +0x198
  char pad1a0[0x1b0 - 0x1a0];
  SCoopState *coop;                   // +0x1b0
  class CLateList *unknown1b8;        // +0x1b8, name not known
  class CNews *news;                  // +0x1c0
  char pad1c8[0x1d0 - 0x1c8];
  CBloonAbilityList *abilities;       // +0x1d0
  class CBossManager *bosses;         // +0x1d8, name not known
  class CBloonvasionManager *bloonvasion;  // +0x1e0
  CTheCrucibleManager *crucible;      // +0x1e8
  CMixNMatchManager *mixNMatch;       // +0x1f0
  CPreferredMonkeyManager *preferredMonkeys;  // +0x1f8
  CMonkeyTeamManager *monkeyTeams;    // +0x200
  class CSubscriptions *subscriptions;  // +0x208, name is ours
  char pad210[0x218 - 0x210];
  CProjectileSkinDataList *skins;     // +0x218
  class CTrackList *tracks, *coopTracks;  // +0x220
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
  std::vector<std::string> premiumUpgrades;  // +0x58
  std::vector<std::string> labs;       // +0x70
  std::vector<unsigned> labValues;     // +0x88
  unsigned long unknowna0;             // +0xa0, bits
};

// What two of the seasonal events give in this game. Names from their managers, the fields' are ours.
struct SPreferredMonkeyInfo {
  SPreferredMonkeyInfo(std::string id = "")
      : end(0), id(id), index(-1), unknown6c(false), towerDiscount(0), upgradeDiscount(0), unknown78(1), unknown7c(0) {}
  bool IsActive() const {
    return !id.empty() && index >= 0 && !towers.empty() && towers.begin()->second != 0 && !track.empty() && end != 0;
  }
  std::map<std::string, int> towers;   // how many of each are needed
  std::string building;                // +0x18, not traced
  std::string track;                   // +0x30
  unsigned long end;                   // +0x48
  std::string id;                      // +0x50
  int index;                           // +0x68
  bool unknown6c;
  float towerDiscount, upgradeDiscount;  // +0x70
  float unknown78;
  float unknown7c;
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
// GameScreen.cpp doesn't know the classes of the events, the menus do.
#ifdef KNOWS_EVENTS
typedef CBTD5SpecialEvents::TheCrucibleEvent *TheCrucibleEventPtr;
typedef CBTD5SpecialEvents::MixNMatchEvent *MixNMatchEventPtr;
typedef CBTD5SpecialEvents::BossEvent *BossEventPtr;
typedef CBTD5SpecialEvents::PreferredMonkeyEvent *PreferredMonkeyEventPtr;
typedef CBTD5SpecialEvents::MonkeyTeamEvent *MonkeyTeamEventPtr;
#else
typedef void *TheCrucibleEventPtr, *MixNMatchEventPtr, *BossEventPtr, *PreferredMonkeyEventPtr, *MonkeyTeamEventPtr;
#endif
class CPlayerProfile;
// What two events pay: Monkey Money, tokens and more, and two tables.
struct SEventRewards {
  void Give(CPlayerProfile *profile, CGameSystemPointers *systems) const;  // 0x4aca20
  int unknown0[5];
  std::map<unsigned, unsigned> unknown18, unknown30;
};
struct SCrucibleInfo {
  bool IsActive() const { return !id.empty() && index >= 0 && !track.empty() && end != 0; }
  std::string track;
  SEventRewards rewards;                 // +0x18
  unsigned long end;                   // +0x60
  std::string id;                      // +0x68
  int index;                           // +0x80
};
struct SMixNMatchInfo {
  bool IsActive() const { return !id.empty() && index >= 0 && !track.empty() && end != 0; }
  std::string track;
  bool unknown18, unknown19;
  SEventRewards rewards;                 // +0x20
  unsigned long end;                   // +0x68
  std::string id;                      // +0x70
  int index;                           // +0x88
};
class SGameScreenPacket;
class CTheCrucibleManager {
public:
  std::string GetTimeText(std::string which) const;  // 0x43b0e0, "total" or "cycle"
  void SetupRewards(float width, float height, CBasePositionableObject *on);  // 0x43c110
  void ApplyPlinthBoost(CBaseTower *tower, CBaseTower *hero);  // 0x43cf48
  SCrucibleInfo GetInfo(int index, std::string id);         // 0x43b1f0
  char pad0[0x41];
  bool isRunning;                                           // +0x41, name is a guess
  SCrucibleInfo GetRunning(uint64_t time, std::string id);  // 0x43b3a4, name is a guess
  TheCrucibleEventPtr FindRunning(std::string id);  // 0x43ae80, name is a guess
  SGameScreenPacket *BuildGamePacket(int cycle);            // 0x43cb2c
  void Update(const float &dt);                             // 0x43a744
  SEventRewards OnWon();                                     // 0x43c8a4
};
class CMixNMatchManager {
public:
  std::string GetTimeText(std::string which) const;  // 0x41b3f4, "total" or "cycle"
  void SetupRewards(float width, float height, CBasePositionableObject *on);  // 0x41d034
  int GetCycle();                                           // 0x41be14, name is a guess
  SMixNMatchInfo GetInfo(int index, std::string id);        // 0x41b504
  char pad0[0x41];
  bool isRunning;                                           // +0x41, name is a guess
  SMixNMatchInfo GetRunning(uint64_t time, std::string id);  // 0x41b6bc, name is a guess
  void Update(const float &dt);                             // 0x41a628
  MixNMatchEventPtr FindRunning(std::string id);  // 0x41b19c, name is a guess
  SGameScreenPacket *BuildGamePacket(int cycle, std::string track);  // 0x41d784
  SEventRewards OnWon();                                     // 0x41d4fc
};
class CBloonvasionManager {
public:
  void OnPlayed();                                          // 0x40971c, name is a guess
  int GetDay(int round);                                    // 0x4092c8, name is a guess
  char pad0[0x58];
  bool isRunning;                                           // +0x58, name is a guess
  char pad59[0x90 - 0x59];
  int dayIndex;                                             // +0x90, name is a guess
  boost::optional<std::vector<std::string> > GetAllowedTowersForCurrentEvent(int day);  // 0x407e14
  void Update(const float &dt);                             // 0x405f54
  std::string GetRunningId() const;                         // 0x406cd8, name is a guess
  long GetSecondsToNextTry() const;                         // 0x4088e4
  unsigned long GetSecondsLeft() const;                     // 0x408794
  long GetSecondsLeftToday() const;                         // 0x4088b4
  std::string GetTimeLeftText() const;                      // 0x408aa0
  std::string GetTimeLeftTodayText() const;                 // 0x408eb4
  std::string GetTimeToNextTryText() const;                 // 0x4090cc
  void CacheCurrentPrizes();                                // 0x4092f8
  std::vector<class CGameRewardData> GetRewardDataForCurrentEvent(int day);  // 0x407ba0
};
class CBossManager {
public:
  bool IsWaiting() const;                                   // 0x40cd9c, the next attack hasn't started
  CColour GetTextColourForBossType(int type);               // 0x40ce08
  CColour GetDefaultTextColour(int type);                   // 0x40cee8
  void Update(const float &dt);                             // 0x40b290
  BossEventPtr GetEvent() const;          // 0x40bbf4, name is a guess
  char pad0[9];
  bool hasOneBoss;                                          // +0x9, name is a guess
  char pada[0x40 - 0xa];
  std::string name;                                         // +0x40
  char pad58[8];
  int level;                                                // +0x60, name is a guess
  char pad64[0xc8 - 0x64];
  int type;                                                 // +0xc8
  char padcc[0xd8 - 0xcc];
  unsigned long length;                                     // +0xd8, of an attack, milliseconds
  std::string GetId();                                      // 0x40bb84
  void OnWon();                                             // 0x40ccbc
};
class CPropManager {
public:
  void SetFrameRate(float rate);                            // 0x55f4e8, not traced
  void AddProp(std::string file);                    // 0x55f484
};
class CPreferredMonkeyManager {
public:
  SPreferredMonkeyInfo GetInfo(int index, std::string id);  // 0x42e420
  SPreferredMonkeyInfo GetPreferredMonkeyInfo(uint64_t time, std::string id);  // 0x42e600, this name is in the binary, 0 = now
  void Update(const float &dt);                             // 0x42d138
  PreferredMonkeyEventPtr FindRunning(std::string id);  // 0x42d7f8, name is a guess
};
class CMonkeyTeamManager {
public:
  SMonkeyTeamInfo GetInfo(int index, std::string id);       // 0x4208c8
  SMonkeyTeamInfo GetMonkeyTeamInfo(uint64_t time, std::string id);  // 0x420a54, this name is in the binary
  void Update(const float &dt);                             // 0x41f68c
  MonkeyTeamEventPtr FindRunning(std::string id);  // 0x41fd4c, name is a guess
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
             SGameSetup *setup, const std::vector<std::string> &specialties, bool unknowna2, bool unknowna3, bool unknowna4, int unknowna8,
             std::string unknown188, int unknown1a0, int unknown1a4, std::string unknownc8, int unknowne4, int unknowne8,
             int unknowne0, int unknownec, float unknownf0, float unknownf4, void *unknownf8, int unknown100,
             json_spirit::mObject extraRules, unsigned long allowedTowers);  // 0x470ee4
  void SetPreferredMonkey(const SPreferredMonkeyInfo &info);  // 0x471978
  const SPreferredMonkeyInfo *GetPreferredMonkey() const;     // 0x4719e8
  void SetMonkeyTeam(const SMonkeyTeamInfo &info);            // 0x4719f0
  void SetCrucible(const SCrucibleInfo &info);                // 0x471a50
  void SetMixNMatch(const SMixNMatchInfo &info);              // 0x471aec
  const SMonkeyTeamInfo *GetMonkeyTeam() const;               // 0x471a48
  const SCrucibleInfo *GetCrucible() const;                   // 0x471ac8
  const SMixNMatchInfo *GetMixNMatch() const;                 // 0x471b6c
  void Update(const float &dt);              // 0x465be8
  void AddCash(double amount);               // 0x4713a8
  void GiveFreeTower(unsigned long type);    // 0x45faa0
  bool HasAgents();                          // 0x45f84c
  std::string GetTrackName();                // 0x47149c, name is a guess
  void SetLives(int n) { lives = n; }
  void LoseLives(int n) { lives -= n; }
  void SetSide(int s) { side = s; }
  void SetPartnerName(const std::string &n) { partnerName = n; }
  char pad0[0x18];
  bool Save();                               // 0x465c08
  void ForgetHunt();                         // 0x471378, name is a guess
  void SetTime(double t) { time = t; }
  double time;           // +0x18
  bool unknown20;        // +0x20
  char pad21[0x30 - 0x21];
  std::string special;   // +0x30, name of the special mission or odyssey, seed of a random one
  char pad48[0x60 - 0x48];
  std::string track;     // +0x60
  int GetMode() const { return unknown78; }
  int unknown78;         // +0x78, mode
  int unknown7c;         // +0x7c
  int unknown80;         // +0x80
  int difficulty;        // +0x84, in Challenge mode which challenge
  char pad88[0x90 - 0x88];
  int lives;             // +0x90
  char pad94[0x98 - 0x94];
  double cash;           // +0x98
  int round;             // +0xa0
  char pada4[0xf0 - 0xa4];
  bool unknownf0;        // +0xf0
  char padf1[0xf3 - 0xf1];
  bool unknownf3;        // +0xf3
  char padf4[0x100 - 0xf4];
  std::string collectEvent;  // +0x100, id of the event whose things are collected
  int collected;         // +0x118
  int unknown11c;        // +0x11c
  char pad120[0x178 - 0x120];
  bool unknown178;       // +0x178
  char pad179[0x188 - 0x179];
  bool preferredTowersBuilt;  // +0x188
  char pad189[0x1a8 - 0x189];
  int side;              // +0x1a8, this player's number
  std::string partnerName;  // +0x1b0
  SPartnerInfo partner;  // +0x1c8
  int nextTowerId;       // +0x270
  char pad274[0x280 - 0x274];
};

struct SAchievementProgress {
  SAchievementProgress() : percent(0), unknown1c(-1) {}
  std::string id;
  float percent;          // +0x18
  int unknown1c;          // +0x1c, how far in numbers, -1 = none
};
// The way to the next rank.
struct Progress {
  float GetFraction() const;                     // 0x4730fc
  double value, previous, required;
};
class CPlayerProfile {
public:
  bool HasSeenTower(const unsigned long &type);  // 0x48a834, name is a guess
  int GetTowerCount(const unsigned long &type);  // 0x4757d8, name is a guess
  void SetTowerSeen(const unsigned long &type);  // 0x4a5f68, name is a guess
  void SetAchievementProgress(SAchievementProgress a);  // 0x48a3ec, name is a guess
  bool HasTower(unsigned long type);             // 0x4759b0, name is a guess
  unsigned CountQuestsSeen();                    // 0x4a6fb8, random missions played
  void ClearQuestsSeen();                        // 0x4a6fc8
  unsigned CountMedals(int medal);               // 0x4a6698
  int GetSpecialtyLevel(const std::string &file);  // 0x4a762c
  void GiveFreeTower(unsigned long type);        // 0x4778ac
  const std::vector<std::string> &GetSpecialtyList() const;  // 0x4a7864
  const std::vector<std::string> &GetPremiumUpgrades();  // 0x4a7934
  void Update(CFileSystem *files);               // 0x48ab20
  bool HasAchievement(const std::string &id);    // 0x475a38
  void GiveAchievement(const std::string &id, bool save);  // 0x47696c
  struct Medals {
    char pad0[0x18];
    bool impoppable, hard, medium, easy;         // +0x18
    bool unknown1c, unknown1d;
    unsigned round;                              // +0x20, best result
    int difficulty;                              // +0x24
  };
  void SetResult(std::string track, unsigned round, int difficulty);  // 0x489558
  void AddMedal(std::string track, int medal);   // 0x48929c, 1, 4, 8, 32 by difficulty, 16 and 64 for more
  void GiveTokens(int amount);                   // 0x4a5910
  bool AddXP(const float &amount);               // 0x477b94, true = a new rank
  void CountPop(CBloon *bloon);                  // 0x4a793c
  void AddCollectibles(int amount);              // 0x4a88e8
  void OnEventTrackWon(int unknown1, const std::string &track, int difficulty);  // 0x4a8c38
  void OnOdysseyWon(const std::string &name);    // 0x4a6dc4
  void OnSpecialWon(const std::string &name);    // 0x4a6ce8
  void OnRandomWon(int seed);                    // 0x4a6b7c
  Medals *GetTrack(std::string track);           // 0x4a6598
  bool HasBadge(const std::string &name);        // 0x4a6ef0
  bool HasQuestSeen(int quest) const;            // 0x4a6ea0
  void SetVersion(int v) {
    major = v / 10000;
    v -= 10000 * major;
    minor = v / 100;
    v -= 100 * minor;
    patch = v;
  }
  int GetVersion() const { return patch + minor * 100 + major * 10000; }  // name is a guess
  char pad0[0x18];
  int major, minor, patch;                       // +0x18, of the game that was started last
  size_t rank;                                   // +0x28
  Progress xp;                                   // +0x30
  char pad48[0x198 - 0x48];
  unsigned tips;                                 // +0x198, the kinds of CTipPopupEvent that were shown; name is a guess
  bool sandbox, fastTrack;                       // +0x19c, bought
  bool fastTrackOn, reverseOn, classicOn;        // +0x19e, as they were chosen last
  char pad1a1[0x228 - 0x1a1];
  unsigned long monkeyMoney;                     // +0x228
  unsigned long tokens;                          // +0x230
  char pad238[0x298 - 0x238];
  unsigned long unknown298;                      // +0x298, bits
  char pad2a0[0x2a4 - 0x2a0];
  bool hints;                                    // +0x2a4, name is a guess
  char pad2a5[0x2a7 - 0x2a5];
  bool unknown2a7;
  bool autoStart;                                // +0x2a8
  char pad2a9[0x300 - 0x2a9];
  std::vector<std::string> labs;                 // +0x300, what was bought in the lab
  char pad318[0x324 - 0x318];
  int unknown324;                                // +0x324, more than 0 = an achievement of the main menu
  char pad328[0x340 - 0x328];
  unsigned long savePrompted;                    // +0x340, seconds, when it last asked to save online; name is a guess
  unsigned long popped;                          // +0x348
  unsigned long unknown350, unknown358, unknown360, unknown368, unknown370, unknown378, unknown380;
  char pad388[0x400 - 0x388];
  unsigned gamesSinceAdvert;                     // +0x400, name is a guess
  bool unknown404;
  long challengeTime;                            // +0x408, when the next daily challenges come
  int challengesWon;                             // +0x410
  // By CGameData::difficulty; names are guesses. Four daily challenge slots of 0x14 bytes.
  bool wonNormal;                 // +0x414
  int challengeSeedEasy;          // +0x418
  bool challengeLockedEasy;       // +0x41c
  int wonNormalThisWeek;          // +0x420
  unsigned challengeSpinsEasy;    // +0x424
  bool wonHard;                 // +0x428
  int challengeSeedMedium;
  bool challengeLockedMedium;
  int wonHardThisWeek;          // +0x434
  unsigned challengeSpinsMedium;
  bool wonExtreme;                 // +0x43c
  int challengeSeedHard;
  bool challengeLockedHard;
  int wonExtremeThisWeek;          // +0x448
  unsigned challengeSpinsHard;
  bool wonWeekly;                 // +0x450, the fourth slot (impoppable)
  int challengeSeedImpoppable;
  bool challengeLockedImpoppable;
  int wonWeeklyThisWeek;          // +0x45c
  unsigned challengeSpinsImpoppable;
  char pad464;
  bool huntMovedShown;                           // +0x465, name is a guess
  char pad466[0x4f0 - 0x466];
  int masteryPacks;                              // +0x4f0, how many packs of maps have their mastery mode
  bool masteryOn;                                // +0x4f4, as it was chosen last
  bool HasCollected(const std::vector<int> &levels) const {
    return collectReward < levels.size() && collected >= (unsigned)levels[collectReward];
  }
  unsigned collected;                            // +0x4f8
  unsigned collectReward;                        // +0x4fc, the next one
  int collectDay;                                // +0x500, whose maps give collectibles now
  long nextCollectDay;                           // +0x508, seconds
  long collectEventEnd;                 // +0x510, seconds
  std::string collectEvent;                      // +0x518
  char pad530[0x548 - 0x530];
  std::string bossEvent;                         // +0x548, the last one that was shown, as the next ones; names are guesses
  void SetBossEvent(std::string id) { bossEvent = id; }
  unsigned long bossStart;                       // +0x560, server time of the attack that waits; name is a guess
  char pad568[0x570 - 0x568];
  int bossAttempt;                               // +0x570
  int bossIndex;                                 // +0x574
  char pad578[0x590 - 0x578];
  std::string GetBloonvasionId() const { return bloonvasionId; }
  std::string bloonvasionId;                     // +0x590
  unsigned long bloonvasionPlayed;               // +0x5a8, server time
  int bloonvasionDay;                            // +0x5b0
  char pad5b4[0x5bc - 0x5b4];
  int bloonvasionRound;                          // +0x5bc
  char pad5c0[0x5d8 - 0x5c0];
  void SetBloonvasionPlayed(unsigned long time) { bloonvasionPlayed = time; }
  void SetCrucibleDone(int index) { crucibleDoneIndex = index; }
  void SetMixNMatchDone(int index) { mixNMatchDoneIndex = index; }
  std::string crucibleDone;                      // +0x5d8
  int crucibleDoneIndex;                         // +0x5f0
  char pad5f4[0x610 - 0x5f4];
  std::string mixNMatchDone;                     // +0x610
  int mixNMatchDoneIndex;                        // +0x628
  std::string GetHuntId() const { return huntId; }
  void SetHuntId(std::string id) { huntId = id; }
  std::string huntId;                            // +0x630
  int huntCount;                                 // +0x648
  char pad64c[4];
  long nextHunt;                        // +0x650, seconds
  std::string preferredMonkeyEvent;              // +0x658
  void SetPreferredMonkeyDone(int index) { preferredMonkeyDoneIndex = index; }
  void SetMonkeyTeamDone(int index) { monkeyTeamDoneIndex = index; }
  std::string preferredMonkeyDone;               // +0x670
  int preferredMonkeyDoneIndex;                  // +0x688
  std::string monkeyTeamEvent;                   // +0x690
  std::string monkeyTeamDone;                    // +0x6a8
  int monkeyTeamDoneIndex;                       // +0x6c0
  char pad6c4[0x6f9 - 0x6c4];
  bool allUnlocked;                              // +0x6f9
  bool GetFlag(const std::string &name);         // 0x475e18, name is a guess
  void SetFlag(const std::string &name, int value);  // 0x4771ac, name is a guess
  bool SpendMonkeyMoney(int amount, const std::string &what, const std::string &where);  // 0x4a5930, name is a guess
  bool GivesCollectibles(const std::string &track);  // 0x4a8928, name is a guess
  bool HasHunt(const std::string &track);        // 0x4a9194, name is a guess
  void UpdateCollectDay();                       // 0x4a90e8, name is a guess
  void ResetCollected();                         // 0x4a9104, name is a guess
  bool HasViewedMapUnlock(const std::string &id) const;     // 0x475b30
  void SetViewedMapUnlock(const std::string &id, bool on);  // 0x476b7c
  std::string GetCollectEvent() const { return collectEvent; }
  bool IsPreferredMonkeyDone(const std::string &id, int index);  // 0x4a8598, name is a guess, and the next three
  bool IsCrucibleDone(const std::string &id, int index);         // 0x4a866c
  bool IsMixNMatchDone(const std::string &id, int index);        // 0x4a8740
  bool IsMonkeyTeamDone(const std::string &id, int index);       // 0x4a8814
  void GiveMonkeyMoney(int amount, bool save);   // 0x4a5898
  const float &GetLabValue(const std::string &name);  // 0x4756a4
  void AddLabXP(float xp, const std::string &lab);  // 0x477a4c
  bool HasLabItem(const std::string &id) const;  // 0x4775b4
  void SetLabItem(const std::string &id, bool on);  // 0x4776b0
  unsigned GetMaxLabLevel() const;               // 0x4a5ecc, by the rank; name is a guess
  bool SpendTokens(unsigned amount);             // 0x4a5bbc
  bool HasPremium(const std::string &name);      // 0x476008
  bool Reload(CFileSystem *files, bool reset);   // 0x47db6c
  void AddTokens(unsigned long n);               // 0x4a7dc0
  bool HasBuilding(const std::string &name);     // 0x4a74fc
  bool SaveTo(CFileSystem *files, bool unknown2, bool unknown3);  // 0x48ab5c
  void SetViewedScreenHelp(const std::string &id, bool on);       // 0x476f9c
  bool HasSeen(const std::string &popup);        // 0x475d20
  bool HasViewedEventInfo(const std::string &id) const;     // 0x475f10
  void SetViewedEventInfo(const std::string &id, bool on);  // 0x4773bc
  bool ShouldAskToSave(unsigned long minRank, unsigned short days, std::string help);  // 0x4a5698
  bool HasPurchase(std::string product);         // 0x4a641c, name is a guess
  void SetHuntMovedShown(bool on);               // 0x4a817c, name is a guess
  unsigned GetAdvertCount(const std::string &id);     // 0x4a7f9c, name is a guess
  void CountAdvert(const std::string &id, int n);  // 0x4a7fd0, name is a guess
  bool HasAgents();                              // 0x4a5c78
  void SetCollectEventEnd();                     // 0x4a8f20, name is a guess
  void ResetHunt();                              // 0x4a916c, name is a guess
};

struct CMusic {
  static CMusic *Get();                          // 0x415970
  void Pop();                                    // 0x416048
  void Play(std::string file);                   // 0x415f10
  char pad0[0x14];
  int depth;                                     // +0x14, Pop counts it down to 0
  char pad18[0x54 - 0x18];
  float speed;                                   // +0x54
};

class C_GameSFXManager {
public:
  static C_GameSFXManager *Instance();           // 0x433664
  void Play(int sound);                          // 0x4337fc
  int Find(std::string name);                    // 0x4342a4
};
class CSound {
public:
  static CSound *Get();                          // 0x433664
  static void Play(int sound);                   // 0x433794, -1 = none
  void SetGroup(int group, bool unknown);        // 0x4339fc
};
struct SAddress {  // names are guesses
  std::string host, name;
  unsigned short port;
};
bool IsIPAddress(const std::string &host);  // 0x7be1ac, name is a guess
class CConnection {
public:
  SAddress GetAddress();                         // 0x7cb2cc, name is a guess
  bool IsAlive();                                // 0x7cb290
  void Close(bool unknown);                      // 0x7cb2ac
};
enum eTextureType { kTextureTypePng = 2 };  // the name of the value is a guess
class CTextureManager {
public:
  void Begin();  // 0x85144c
  void End();    // 0x851458
  void *GetGroup(const std::string &name);       // 0x84d848
  STextureSheet *GetTexture(const std::string &name);  // the same one
  STextureSheet *AddTexture(const std::string &folder, const std::string &name, const eTextureType &type, bool unknown);  // 0x84aac8
  SSpriteInfo *GetSpriteInfoPtr(const std::string &texture, const std::string &sprite);  // 0x84f148
  bool HasSprite(const std::string &sheet, const std::string &name);  // 0x84f9f4, name is a guess
  SCompoundSpriteDef *GetCompoundSprite(const std::string &folder, const std::string &file, bool keep);  // 0x84ffd4
};
class CTransitions {
public:
  struct Step {
    char pad0[0x1c];
    int state;                                   // +0x1c, 0 = moving, 1 = paused, 2 = done
  };
  struct Sequence {
    void Update(float seconds);                  // 0x85d960
    char pad0[0x28];
    std::vector<Step *> steps;                   // +0x28
    int current;                                 // +0x40
  };
  int Create(int group, bool keep);              // 0x862444
  int Create(float from, float to, int kind, float seconds, int curve, int group, bool keep);  // 0x862748
  int Create(float from, float to, float seconds, int curve, int group, bool keep);  // 0x8625ac
  void AddStep(int id, float from, float to, int kind, float seconds, int curve);  // 0x862b14
  void AddStep(int id, float from, float to, float seconds, int curve);  // 0x862b40
  bool Resolve(int *id, bool create);            // 0x862238
  float Value(int id);                           // 0x8622d8
  void Set(int id, int curve, int unknown3, int unknown4, float from, float to, float seconds, bool unknown5);  // 0x862a00
  void Restart(int id);                          // 0x86239c
  void SetDelay(int id, float delay, int mode);  // 0x8623f0
  void Pause(int id);                            // 0x862300
  void SetRepeat(int id, bool on);               // 0x8623c8, name is a guess
  void Resume(int id);                           // 0x862348
  void DeleteTransition(int id);                 // 0x862b68
  int State(int id) {
    if (!Resolve(&id, false)) return -1;
    Sequence *s = sequences[id];
    if (s->current < 0 || s->current >= (int)s->steps.size()) return -1;
    return s->steps[s->current]->state;
  }
  bool IsMoving(int id) { return State(id) == 0; }
  bool IsPaused(int id) { return State(id) == 1; }
  bool IsDone(int id) { return State(id) == 2; }
  void Update(int id, float seconds) {
    Resolve(&id, false);
    sequences[id]->Update(seconds);
  }
  bool IsOver(int id) {
    if (!Resolve(&id, false)) return false;
    Sequence *s = sequences[id];
    if (s->current < 0 || s->current >= (int)s->steps.size()) return true;
    return s->steps[s->current]->state == 2 || s->steps[s->current]->state == 3;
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
  // What the friend sent. A deque of 56 bytes each.
  struct SMessage {
    std::string text, from;                      // names are guesses
    int unknown30;
    bool unknown34;
  };
  SMessage PopMessage() {
    SMessage m = messages.front();
    messages.pop();
    return m;
  }
  std::queue<SMessage> messages;                 // +0x8
};
struct SLanguage;
class CLoc {
public:
  std::string GetText(unsigned id, const SLanguage *language);  // 0x7d5b10
  std::string GetText(const std::string &key, const SLanguage *language);  // 0x7d56e8
  const std::string *Find(const std::string &key, const SLanguage *language) const;  // 0x7d532c, name is a guess
  std::string GetClockText(long seconds) const;  // 0x7d5ecc, its two biggest units; name is a guess
  const SLanguage *GetLanguage(std::string code, bool unknown);  // 0x7d3b1c, name is a guess
  char pad0[0x28];
  const SLanguage *current;                      // +0x28, name is a guess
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
class CSocial {
public:
#define V(n) virtual void vf##n();
  virtual ~CSocial();
  V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11)
  virtual bool IsLoggedIn();                     // slot 12, name is a guess
  V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(20) V(21)
  virtual void SendAchievement(SAchievementProgress a);  // slot 22
  V(23) V(24) V(25) V(26) V(27)
#undef V
  virtual void SendScore(SScore score);          // slot 28
#define V(n) virtual void vf##n();
  V(29) V(30) V(31) V(32) V(33) V(34) V(35) V(36) V(37) V(38) V(39) V(40) V(41) V(42) V(43) V(44) V(45) V(46) V(47) V(48) V(49) V(50)
#undef V
  virtual void SendMedals(const std::vector<int> &counts);  // slot 51, name is a guess
};

struct IScreenData {
  virtual ~IScreenData() {}
};
struct SAddFlags {  // 1 = close the others, 16 = sets +0x110 of the screen
  SAddFlags(int f) : flags(f) {}
  int flags, unused;
};
class CAssetBag {
public:
  enum eAssetType { TEXTURE, FONT };
};
class CBaseScreen {
public:
  CBaseScreen(const std::string &name);        // 0x75d160
  virtual ~CBaseScreen();
  virtual void vf2();
  virtual void Init(IScreenData *data);  // slot 3
  virtual void Uninit();            // slot 4
  virtual void vf5();
  virtual void vf6();
  virtual void vf7();
  virtual void vf8();
  virtual void vf9();
  virtual void vf10();              // 0x75d724, the back button
  virtual void vf11();
  virtual void OnChildClosed(const std::string &name, bool unknown);
  virtual void vf13();
  virtual void vf14();
  virtual void vf15();
  virtual void vf16();
  virtual void UpdateFixedStep(const float &dt);  // slot 17
  virtual void vf18(const struct STimeStep &step);
  virtual void vf19();
  virtual void vf20();
  virtual void vf21();
  virtual void vf22();
  virtual void vf23();
  virtual void vf24();
  void StartUsingAsset(const CAssetBag::eAssetType &type, const std::string &name);  // 0x75ec48
  CBaseScreen *Find(const std::string &name);  // 0x75d7c8, among its own screens
  template <class T> T *FindScreen(const std::string &name) { return dynamic_cast<T *>(Find(name)); }
  CBaseScreen *FindBelow(const std::string &name);  // 0x75e8f0
  CBaseScreen *FindWithSelf(const std::string &name);  // 0x75db58, name is a guess
  void Close(CBaseScreen *screen);  // 0x75d8e8, with the ones below it
  void Add(CBaseScreen *screen, IScreenData *data, float z, const SAddFlags &flags);  // 0x75dcf4
  class CTextureManager *textures;  // +0x8
  char pad10[0x18 - 0x10];
  class CTouchInput *touch;         // +0x18
  struct SVersion *app;                        // +0x20, name is a guess
  class CFontManager *fonts;        // +0x28
  CFileSystem *files;               // +0x30
  CBaseScreen *screens;             // +0x38, the one this is on
  char pad40[0x50 - 0x40];
  class CTransitions *sequencer;      // +0x50
  SPlatformInfo *platform;          // +0x58
  void *unknown60, *unknown68, *unknown70;  // single members on purpose: an array here changes the thunks of the classes on top
  CConnection *connection;          // +0x78
  char pad80[0xa8 - 0x80];
  std::map<int, class CFriend *> *friends;  // +0xa8
  char padb0[0xb8 - 0xb0];
  class CLoc *loc;                  // +0xb8
  char padc0[0xc8 - 0xc0];
  CEventManager *events;            // +0xc8
  char padd0[0xf0 - 0xd0];
  int GetScreenCount() const { return screenCount; }
  size_t screenCount;               // +0xf0, on this one; a pop-up doesn't close while it isn't 0
  char padf8[0x110 - 0xf8];
  unsigned flags;                   // +0x110
  char pad114[4];
  std::string name;                 // +0x118
  char pad130[0x138 - 0x130];
  int state;                        // +0x138, 2 and 3 = closing; name is a guess
  char pad13c[0x158 - 0x13c];
};
// What the picture between two screens has to know.
struct STransitionScreenData : public IScreenData {
  STransitionScreenData() : data(0), unknown18(6), unknown20(0), unknown2c(false), unknown30(-1), unknown34(true), unknown38(0) {}
  CBaseScreen *screen;
  IScreenData *data;
  float unknown18;
  void *unknown20;
  char pad28[4];
  bool unknown2c;
  float unknown30;
  bool unknown34;
  int unknown38;
};
class CTransitionScreen : public CBaseScreen {
public:
  CTransitionScreen(CGameSystemPointers *systems);  // 0x6f65bc
  char pad158[0x1f0 - 0x158];
};
enum EMedal { kNoMedal };  // only its size and that it is a type of its own are known
class CTrackSelectData : public IScreenData {
public:
  CTrackSelectData(std::string track, std::vector<int> unknown2, bool unknown3, bool unknown4, bool unknown5, bool unknown6,
                   bool unknown7, bool unknown8, bool unknown9);  // 0x5b702c
  CTrackSelectData()
      : unknown38(0), unknown3c(false), unknown3d(false), unknown3e(false), unknown3f(false), unknown40(false), unknown41(false) {}
  std::string track;                           // +0x8
  std::vector<EMedal> unlocked;                // +0x20
  int unknown38;
  bool unknown3c, unknown3d, unknown3e, unknown3f, unknown40, unknown41;
};
// The same for a co-op game.
class SCoopTrackSelectData : public IScreenData {
public:
  bool waiting;                                // +0x8, name is a guess
};
class CGameHudScreen_Phone : public CBaseScreen {
public:
  virtual ~CGameHudScreen_Phone();
  void ShowWaiting(bool waiting);              // 0x71bd50
  Vec2 GetAgentPlace();                        // 0x720fdc, name is a guess
  void ShowBoss();                             // 0x71e7d0, name is a guess
  void ShowPause();                            // 0x720dd8
};
class CBloonsBaseScreen : public CBaseScreen {
public:
  CBloonsBaseScreen(const std::string &name, CGameSystemPointers *s) : CBaseScreen(name), systems(s) {}
  virtual ~CBloonsBaseScreen() {}
  virtual void Init(IScreenData *data);        // 0x598900
  virtual void Uninit();                       // 0x598a94
  virtual void vf14();
  // Made by 0x599980. It may be a function outside the class; its name is a guess.
  class CSpriteButtonExtra *CreateMoneyBar(class IButtonDelegate *delegate, bool shop, std::string name, bool unknown);
  class CSpriteButton *AddBackButton(class IButtonDelegate *delegate, std::string name, bool back);  // 0x598b74, else a cross; by value: its own stack slot
  class CSpriteButtonExtra *CreateTokensBar(class IButtonDelegate *delegate, bool shop, bool unknown, std::string name);  // 0x598f28, the same
  boost::shared_ptr<void> GetShared178() { return unknown178; }
  CGameSystemPointers *systems;                // +0x158
  std::vector<void *> unknown160;              // +0x160
  boost::shared_ptr<void> unknown178;          // +0x178
};
class CHintsScreen : public CBloonsBaseScreen {
public:
  void SetText(const std::string &text);       // 0x5da8c0, name is a guess
  bool SetHint(int round, int difficulty);     // 0x5da844, name is a guess, false = there is none
  char pad188[0x42c - 0x188];
  float unknown42c;                            // +0x42c, seconds it stays?
};
class CBaseButton {
public:
  CBaseButton(class CTouchInput *input, const std::string &name, bool scales);  // 0x756bf4
  virtual ~CBaseButton();
#define V(n) virtual void button##n();
  V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10)
  virtual void UpdateTouches(const float &dt);  // slot 11
  virtual void AddAction(const struct SButtonAction &a);  // slot 12, name is a guess
  V(13) V(14) V(15)
  virtual void SetDisabled(bool off);  // slot 16, name is a guess
  V(17) V(18) V(19)
#undef V
  bool IsDisabled() const { return flags.disabled; }
  void *pad8[14];
  struct SFlags { unsigned disabled : 1, unknown1 : 31; } flags;  // +0x78
  std::string name;  // +0x80
  int pad98[21];
  bool unknownec, unknowned;  // +0xec
  void *padf0[3];
};
struct SButtonEvent {
  SButtonEvent();                              // 0x756be8
  int unknown0, unknown4;
  void *unknown8, *unknown10;
};
// Which touch the delegate hears of; the numbers aren't traced.
struct SButtonAction {
  SButtonAction(int event, int kind, class IButtonDelegate *delegate) : event(event), kind(kind), delegate(delegate) {}
  int event, kind;
  IButtonDelegate *delegate;
};
class IButtonDelegate {
public:
  IButtonDelegate();                           // 0x757f10
  virtual ~IButtonDelegate();
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event) = 0;
  virtual void button3();                          // 0x758304
  virtual void button4();                          // 0x7583c0
  virtual void button5();                          // 0x758658
  virtual void button6();                          // 0x75817c
  virtual void button7();                          // 0x75828c
  void *delegate8, *delegate10, *delegate18, *delegate20, *delegate28, *delegate30, *delegate38, *delegate40, *delegate48, *delegate50, *delegate58, *delegate60, *delegate68;  // the same as in CBaseScreen: no arrays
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
  bool unknowna0, fastTrack, reverse, classic, mastery;
  int masteryLevel, unknownac;
  std::string unknownb0, unknownc8;
  int unknowne0, unknowne4, unknowne8, unknownec;
  std::pair<float, float> drop;        // +0xf0, Monkey Money of the bloon hunt, least and most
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
CBloonsBaseScreen *GetScreenForParadigm(const std::string &name, int device, CGameSystemPointers *systems);  // 0x59bfd8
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
  int fullWidth;                                 // +0x44, with the parts at the sides that a narrow layout doesn't use
  char pad48[0x4c - 0x48];
  int minWidth;                                  // +0x4c
  char pad50[0x60 - 0x50];
  bool narrow;                                   // +0x60, name is a guess
};
struct NamePair { std::string name, value; };
// What the pop-ups of the game screen are given.
struct SGameScreenPacket;
struct SCoopWelcomePopup : public IScreenData {
  SCoopWelcomePopup(SGameScreenPacket *p) : packet(p) {}
  SGameScreenPacket *packet;
};
struct STowerUnlockScreenData : public IScreenData {
  unsigned long type;
  unsigned path, level;
};
struct STowerLevelUpData : public IScreenData {
  unsigned long type;
  int from, to;
};
struct STowerLevelUpBundleData : public IScreenData {
  std::vector<STowerLevelUpData> towers;
};
struct SAchievementPopupData : public IScreenData {
  SAchievementProgress progress;
};
struct SGenericConfirmationScreenData : public IScreenData {
  SGenericConfirmationScreenData(IButtonDelegate *delegate, std::string title, std::string text, std::string yes, std::string no);  // 0x5e60fc
  SGenericConfirmationScreenData() : delegate(0), noButton("GenericConfirmNo"), yesButton("GenericConfirmYes") {}
  IButtonDelegate *delegate;
  std::string text;                            // +0x10
  std::string title, yes, no;                  // +0x28, which is which is a guess
  std::string subtitle;                        // +0x70
  std::string noButton, yesButton;             // +0x88
};
struct SWinScreenData : public IScreenData {
  SWinScreenData()
      : tokens(0), xp(0), collectibles(0), medal(0), unknown2c(true), extraMedal(false), extraMedal2(false), bossType(0),
        huntWon(false), hunted(0), preferredScale(1), buildingScale(0), teamScale(1) {}
  CGameRules *rules;
  unsigned long monkeyMoney, tokens;           // +0x10
  unsigned xp;                                 // +0x20
  int collectibles, medal;                     // +0x24
  bool unknown2c, extraMedal, extraMedal2;     // +0x2c
  unsigned long bossType;                      // +0x30
  bool huntWon;                                // +0x38
  unsigned long hunted;                        // +0x40
  float preferredScale, buildingScale, teamScale;  // +0x48
};
struct SGameOverScreenPacket : public IScreenData {
  int mode, why;
  unsigned long bossType;                      // +0x10
};
struct SCoopGameOverScreenPacket : public IScreenData {
  int mode, why;
};
struct SBloonHuntInfoScreenData : public IScreenData {
  SBloonHuntInfoScreenData() : unknown8(0) {}
  void *unknown8;
};
struct STipsInfo : public IScreenData {
  int tip;
};
bool ShowsTips(CGameSystemPointers *systems, int tip);  // 0x5e9e00, name is a guess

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

class CGameRewardData {
public:
  typedef std::map<unsigned long, unsigned> Counts;  // how many of each type
  CGameRewardData();                   // 0x4ac070
  static CGameRewardData ReadFromJSON(const json_spirit::mObject &object, CGameSystemPointers &systems, bool doubled);  // 0x4ac09c
  static const unsigned long GetProAgentIfUnlocked(unsigned long agent, CGameSystemPointers &systems);  // 0x4acc40, in the binary
  int GetAgentCount() const;           // 0x4ae3e8, name is a guess
  int GetTowerCount() const;           // 0x4ae464, name is a guess
  void Add(CGameRewardData o);         // 0x4ae4e0, name is a guess
  unsigned monkeyMoney, tokens, multiplier, multiplierHours;
  int specialItem;                     // +0x10
  Counts agents, towers;               // +0x18
};
class CTimedEffect {
public:
  virtual ~CTimedEffect();
  virtual void Draw(int layer);
  virtual void Update(const float &dt);
  bool IsOver();  // 0x45bc50
};
// What a boss throws at towers.
class CBossStunProjectile : public CTimedEffect {
public:
  CBossStunProjectile(CGameSystemPointers *systems, Vec2 from, Vec2 to);  // 0x45b13c
  char pad8[0x148 - 8];
};
// What every Update gets. The others only see the first member, so they take a float here.
struct STimeStep {
  STimeStep() : seconds(0), unknown8(0), unknown10(false), now(time(0)), unknown20(0), unknown28(0) {}
  float seconds;
  double unknown8;
  bool unknown10;
  time_t now;
  long unknown20, unknown28;
};
class CTowerSelectionScreen_Base : public CBaseScreen {
public:
  virtual ~CTowerSelectionScreen_Base();
  void Refresh();  // 0x5f25a0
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
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);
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
  virtual void Init(IScreenData *packet);       // 0x5b9848
  void Continue();                              // 0x5be81c
  virtual void Uninit();                        // 0x5c2e44
  virtual void vf5();                           // 0x5c3c08
  virtual void vf7();                           // 0x5c4b00
  virtual void vf10();                          // 0x5c3dd0, the back button
  virtual void UpdateFixedStep(const float &dt);  // 0x5ce0a8
  virtual void vf18(const struct STimeStep &step);
  virtual void vf19();                          // 0x5c516c, draws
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
  bool IsPopupOpen();                           // 0x5c4058
  PlayArea GetPlayArea(const int &side);        // 0x5c4968
  void Resume();                                // 0x5c499c
  void Save();                                  // 0x5c4abc
  void LostConnection();                        // 0x5c4b4c
  void ReloadProfiles();                        // 0x5c4d40
  void ProcessGame();                           // 0x5c54cc
  void SendNetTick();                           // 0x5ca7d0
  void ProcessPopUps();                         // 0x5ca8bc
  // Names of these are guesses.
  void BringBoss();                             // 0x5c6488
  void BringHuntedBloon();                      // 0x5c6a5c
  void LaunchFirework();                        // 0x5c6f38
  // What winning pays. Medals and results are written here too.
  void GiveRewards(int *medal, unsigned long *monkeyMoney, unsigned long *tokens, int *collectibles, unsigned *xp,
                   bool *extraMedal, bool extraWon, bool *extraMedal2, bool extraWon2, float scale);  // 0x5cc19c
  void WinTrack();                              // 0x5c75a4
  void ReportProgress();                        // 0x5c7e88
  void OnBossGone();                            // 0x5ca468
  bool CanGiveAchievement(SAchievementProgress a);  // 0x5cd25c
  float TrackProgress();                        // 0x5cd4fc
  void BadgeProgress(std::vector<SAchievementProgress> *out);  // 0x5cd5e8
  SProjectileSkinInfo *GetSkinData(int side);        // 0x5be108
  void ContinueAlone();                         // 0x5d3d98
  void QuitBloonHunt();                         // 0x5d3f24
  void StartRound(bool wait);                   // 0x5ca25c
  void ToggleFastForward();                     // 0x5c49b8
  void SellTower(CBaseTower *tower);            // 0x5cdbc8
  void MedalProgress(std::vector<SAchievementProgress> *out);  // 0x5cd770
  void ShowPlaced(CBaseTower *tower);           // 0x5cde28, name is a guess
  bool IsPartnerDone();                         // 0x5d38f0
  void SendScore();                             // 0x5ccf80, name is a guess
  // Names are guesses.
  bool StartsAlone() const { return !setup.coop && systems->data->unknown80 != 3 && profile->autoStart; }
  bool IsGuest() const { return setup.coop && setup.side; }
  bool IsHost() const { return setup.coop && !setup.side; }
  void SaveResult(int round, bool won);         // 0x5ccccc
  void OnBossLost();                            // 0x5d12ec, name is a guess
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
  CBloon *boss;                       // +0x4c8
  bool unknown4d0, unknown4d1;        // +0x4d0
  float unknown4d4, unknown4d8, unknown4dc;  // +0x4d4
  CBloon *hitBloon;                   // +0x4e0
  CBossTrailEmitter *huntTrail;       // +0x4e8
  CBasePositionableObject *flyingAgent;         // +0x4f0
  int flightAt, flightScale;          // +0x4f8, sequences
  Vec2 flight[4];                     // +0x500, the flying agent's curve
  unsigned long flyingAgentType;      // +0x520, not set by the constructor
  bool countHits;                     // +0x528
  bool unknown529, unknown52a;
  float unknown52c, hitDamage, hitLimit;  // +0x52c
  SGameScreenPacket setup;            // +0x538
  Vec2 mapOffset;                     // +0x7b8
  CColouredQuad *waiting;             // +0x7c0, over the half of the player who waits; names are guesses
  CTextObject *waitingText;           // +0x7c8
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
  CBasePositionableObject *unknown808;
  CBasePositionableObject *border;    // +0x810, beside the map
  CMap *map;                          // +0x818
  CGameRules *rules;                          // +0x820
  SGameSetup *gameSetup;              // +0x828
  CGameData *data;                    // +0x830
  void *unknown838;
  CCompoundSprite *unknown840, *unknown848;
  CCompoundSprite *unknown850;
  CCompoundSprite *unknown858;
  CBossEmitter *bossEffect;           // +0x860
  bool unknown868, unknown869, unknown86a, unknown86b;  // +0x868
  int bossType;                       // +0x86c
  std::vector<CTimedEffect *> unknown870;     // +0x870
  CBaseTower *hero;                   // +0x888, what the plinth and the hit counter work with
  CPlayerProfile *profile;            // +0x890
  SProjectileSkinInfo *skins[2];        // +0x898
  std::vector<CCompoundSprite *> unknown8a8;     // +0x8a8
  std::vector<CParticleEmitter *> snow;  // +0x8c0
  PARTICLES::CParticleModifier *unknown8d8, *unknown8e0, *snowFall;
  SSpriteInfo *spark;                 // +0x8f0, of the fireworks
  bool partnerReady;                  // +0x8f8
  int partnerRound;              // +0x8fc
  float unknown900;                   // +0x900
  bool moneyChanged;                  // +0x904
  int unknown908, unknown90c, unknown910;  // +0x908
  std::priority_queue<CPopupEvent *, std::vector<CPopupEvent *>, LaterPopup> popups;  // +0x918
};
double Now();                         // 0x3a063c
static_assert(sizeof(SGameScreenPacket) == 0x280 && sizeof(CGameScreen) == 0x938, "layout");
