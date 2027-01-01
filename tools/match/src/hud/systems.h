// The parts of a battle that the interface uses, with only the members it needs. src/tower/, src/loaders/ and src/screen/
// have the whole classes. Class names are in the binary, member names are ours.
#pragma once
#include <boost/random/linear_congruential.hpp>
#include <map>
#include <set>
#include <string>
#include <vector>
#include "../bloon/flag_string_convertor.h"
#include "colour.h"
#include "events.h"
#include "geometry.h"
#include "positionable.h"

class CTextureManager;
class CEventManager;
class CConnection;
class CPath;

struct FloatRect {
  FloatRect(float l, float r, float t, float b) : left(l), right(r), top(t), bottom(b) {}
  float left, right, top, bottom;
};

class CWeapon;
class CWeaponSlot {
public:
  CWeapon *GetWeapon() const;                      // 0x4befc4
  void *vtable;
  CWeapon *weapon;                                 // +0x8
  bool IsEnabled() const { return enabled; }
  bool enabled;                                    // +0x10
  int index;
};

class CModifierStack {
public:
#define V(n) virtual void vf##n();
  V(0) V(1) V(2) V(3) V(4) V(5) V(6)
  virtual float GetCooldown(const float &v) const;
  V(8)
  virtual float GetAbilityCooldown(const float &v) const;
  V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19)
  V(20) V(21) V(22) V(23) V(24) V(25) V(26)
#undef V
  virtual bool IsWeaponActive(const bool &v, int slot, const CWeaponSlot *weapon) const;
  char pad8[0x20];
};

class CAircraft;
class CBaseTower : public CBasePositionableObject, public CObserver<CBloonEscapedEvent>, public CObserver<CTowerRemovedEvent> {
public:
  enum { AIMS_UP = 0x40, AIMS_RIGHT = 0x80 };      // target modes: a mortar at a place, a dartling gun

  virtual ~CBaseTower();                           // 0x4b6b50
  virtual void OnRemoved();                        // 0x4b997c
  virtual int GetPops() const;                     // 0x4b99a8
  virtual void On(CBloonEscapedEvent *event, bool *stop);
  virtual void On(CTowerRemovedEvent *event, bool *stop);

  void MoveMade(Vec2 to);                          // 0x4b7894
  void TurnMade(float degrees);                    // 0x4b78ec
  int IndexOf(CWeaponSlot *slot) const;            // 0x4b7c58
  CWeaponSlot *GetSlot(CWeapon *weapon) const;     // 0x4b7c90
  void ShowRange(bool on);                         // 0x4b793c
  void SetRangeColour(CColour c);                  // 0x4b7944
  void SetAim(Vec2 at);                            // 0x4b7b64
  void DrawSprite();                               // 0x4b8f20
  void PlaceMade();                                // 0x4b93c0
  // Calls through this one go through the vtable.
  const CModifierStack &GetModifiers() const { return modifiers; }
  bool HasManualWeapon() const;                    // 0x4b7494
  void SetTargetMode(int mode, bool byPlayer);     // 0x4b72a0
  unsigned long GetType() const { return type; }
  bool CanSell() const { return sellable && !unknown136; }
  void SetSeed(unsigned s) {
    random.seed(s);
    seed = s;
  }

  unsigned seed;                                   // +0xe8
  void *systems;
  bool isAircraft;                                 // +0xf8
  bool noUpgrades;                                 // +0xf9
  int users;
  int towerId;                                     // +0x100
  unsigned long type;                              // +0x108
  unsigned upgradeBit;                             // +0x110
  bool active;
  std::vector<CAircraft *> made;                   // +0x118
  char pad130[5];
  bool sellable, unknown136;                       // +0x135
  bool isOwn;                                      // +0x137, this player can upgrade it, a guess
  char pad138[0x4c];
  bool removed;                                    // +0x184
  char pad185[7];
  int roundsLived;                                 // +0x18c, a guess
  int upgrades[2];                                 // +0x190, left and right path
  int unknown198;
  unsigned worth;                                  // +0x19c, what was paid
  CModifierStack modifiers;                        // +0x1a0
  bool changed;                                    // +0x1c8
  bool inWater, onLand, onTrack;                   // +0x1c9, where it can stand
  bool ignoredByOthers;                            // +0x1cc
  bool canStack;                                   // +0x1cd, CanBePlacedMultipleTimes
  bool isRound;
  float radius, width, height;                     // +0x1d0
  std::vector<CWeaponSlot *> weapons;              // +0x1e0
  bool isPreview;
  int targetMode;                                  // +0x1fc
  std::vector<int> targetModes;                    // +0x200, it can be set to, those of its kind if empty
  int unknown218;
  Vec2 aim;                                        // +0x21c, of a mortar
  char pad224[0xc4];
  boost::random::minstd_rand random;               // +0x2e8
  bool aimChanged, highlighted;
  bool onPlinth;                                   // +0x2ee, of The Crucible, guessed from its use
  int unknown2f0;
  int player;                                      // +0x2f4
};
class CMapMaskModifier;
class CAircraft : public CBaseTower {
public:
  enum { ON_PATH = 1, PATROLS = 2, STAYS = 4, FOLLOWS = 8, CARRIES = 0x10, HUNTS = 0x20 };
  void SetBase(CBaseTower *t);                     // 0x4b2d0c
  void DrawAll();                                  // 0x4b3b4c
  void SetMode(int m);                             // 0x4b3e60
  void SetPath(int kind, bool restart);            // 0x4b3d94
  // Flies to the tower, picks it up and puts it down at `to`.
  void Redeploy(CBaseTower *const &t, Vec2 to) {
    modeBefore = mode;
    carriedId = t->towerId;
    carriedTo = to;
    carrying = false;
    waiting = false;
    wait = 0;
    reserved = 0;
    carriedFlag = true;
    SetMode(CARRIES);
  }

  int mode;                                        // +0x2f8, how it flies
  int modeBefore;                                  // +0x2fc
  char pad300[0x18];
  int kind;                                        // +0x318, of its path
  char pad31c[0x24];
  int carriedId;                                   // +0x340
  Vec2 carriedTo;                                  // +0x344
  bool carrying, waiting;                          // +0x34c
  float wait;                                      // +0x350, seconds
  CMapMaskModifier *reserved;                      // +0x358, where the carried tower goes
  bool carriedFlag;                                // +0x360
  char pad364[0x6c];
  CBaseTower *base;                                // +0x3d0
  char pad3d8[0x30];
  std::vector<int> allowedModes;                   // +0x408
};

class CGameSystemPointers;
class CWeapon {
public:
  enum { COOLS_DOWN = 1, IS_READY = 2 };
  enum { BANK = 0x6b };
#define V(n) virtual void vf##n();
  V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11) V(12) V(13)
#undef V
  virtual void Fire(void *target);                 // slot 14
  CBaseTower *GetTower() const;                    // 0x531380
  unsigned GetType() const { return type; }
  bool IsActive() const {
    CBaseTower *tower = GetTower();
    CWeaponSlot *slot = tower->GetSlot(const_cast<CWeapon *>(this));
    return tower->modifiers.IsWeaponActive(slot->IsEnabled(), tower->IndexOf(slot), slot);
  }
  float GetCooldown() const {
    return manual ? tower->GetModifiers().GetAbilityCooldown(cooldown) : tower->GetModifiers().GetCooldown(cooldown);
  }
  void ResetCooldown() { cooldownLeft = GetCooldown(); }
  void BankWithdraw();                             // 0x53298c

  char pad8[0x28];
  CGameSystemPointers *systems;                    // +0x30
  char pad38[0x18];
  CBaseTower *tower;                               // +0x50
  int state;                                       // +0x58
  unsigned type;                                   // +0x5c, a number
  float cooldownLeft;                              // +0x60
  char pad64[0x8b];
  bool manual;                                     // +0xef, the player fires it
  char padf0[0x60];
  int balance;                                     // +0x150, of a bank
  char pad154[0x24];
  float cooldown;                                  // +0x178
};

struct SButtonTouch;
class CTowerManager {
public:
  virtual ~CTowerManager();
  virtual void Add(CBaseTower *t);                 // slot 2
  virtual void vf3();
  virtual void vf4();
  virtual void vf5();
  virtual void vf6();
  virtual void vf7();
  virtual void AddPassive(CBaseTower *t);          // slot 8, only drawn
  virtual void vf9();
  virtual void UpdateInput(const float &dt, class CScreenSystems *systems);  // slot 10
  virtual void vf11();
  virtual void UpdateInput(const float &dt);       // slot 12
  CBaseTower *Find(Vec2 at, bool unknown1, bool unknown2) const;  // 0x43ee94
  void GetInRange(Vec2 at, float radius, std::vector<CBaseTower *> &out) const;  // 0x440e48
  void HideRanges();                               // 0x43f558
  void Build(CBaseTower *t, float until);          // 0x43f7b4
  void ClearPassive();                             // 0x43f9ec
  void SortTowers();                               // 0x440a44
  void AddTowerXP(unsigned long type, unsigned xp);  // 0x441360
  void UpgradeTower(CBaseTower *t, int path, bool byPlayer);  // 0x441010
  void PlaySellSound();                            // 0x441914
  void PlayPlaceSound();                           // 0x44192c
  int Count() const;                               // 0x441944, that no other tower made
  unsigned Count(const unsigned long &type) const; // 0x441998
  const std::vector<CBaseTower *> &GetTowers() const { return list; }

  std::vector<CBaseTower *> list;                  // +0x8
};
class CAircraftManager : public CTowerManager {
public:
  void AddMade();                                  // 0x3fd064
};

struct UpgradeChoice {
  UpgradeChoice(unsigned p, int l) : path(p), level(l) {}
  unsigned path;                                   // 0 = left
  int level;
};
struct SUpgradeLevel {
  unsigned level;                                  // of the player
  float xp;                                        // of the tower
};
struct SUpgradeInfo {
  char pad0[0xb8];
  std::string almanacIcon;                         // +0xb8
};
struct STowerInfo {
  CBaseTower *tower;                               // towers are copies of it
  std::string icon;                                // +0x8
  char pad20[0x1c];
  unsigned unlockLevel;                            // +0x3c, of the player
  unsigned popsNeeded;                             // +0x40, pops until the tower comes in a parcel, name is a guess
  char pad44[4];
  std::vector<int> costs[2];                       // +0x48, of the upgrades
  std::vector<SUpgradeLevel> levels[2];            // +0x78, that the upgrades need
  char pada8[0x90];
  std::vector<int> targetModes;                    // +0x138, that the player can choose
  bool confirmsUpgrade;                            // +0x150, the left one to the fourth tier
  char pad151[0x1f];
  std::vector<SUpgradeInfo *> upgrades[2];         // +0x170
  char pad1a0[0x1f0];
  bool isNew;                                      // +0x390, the shop marks it below level 20
  bool needsUnlock;                                // +0x391
};
class CTowerFactoryBase {
public:
  virtual ~CTowerFactoryBase();
  virtual void vf2();
  virtual STowerInfo *Load(std::string file);      // slot 3
  virtual void LoadAll();                          // slot 4
  char pad8[0x78];
};
class CTowerFactory : public CTowerFactoryBase, public CFlagStringConvertor {
public:
  STowerInfo *GetInfoByType(unsigned long type);   // 0x390d24
  std::string GetFile(unsigned long type);         // 0x3de6a4
  std::string GetDescription(unsigned long type);  // 0x3dec08
  std::string GetName(unsigned long type) const;   // 0x3de878, the name of the type in the files, "INVALID" if there is none
  void StartCaching();                             // 0x3dd7c8, in a thread of its own
  CBaseTower *Make(std::string file, int player);  // 0x3e2730
  std::string GetUpgradeDescriptionKey(unsigned long type, const UpgradeChoice &u) const;  // 0x3dfda0, of the language file
  std::string GetUpgradeDescription(unsigned long type, const UpgradeChoice &u) const;     // 0x3df8fc, in the player's language
  std::string GetUpgradeTitle(unsigned long type, const UpgradeChoice &u) const;           // 0x3dffe4
  std::string GetUpgradeTitleKey(unsigned long type, const UpgradeChoice &u) const;        // 0x3e0480
  struct SSpriteInfo *GetUpgradeIcon(unsigned long type, const UpgradeChoice &u) const;    // 0x3e06c0
  SSpriteInfo *GetUpgradeAvatar(unsigned long type, const UpgradeChoice &u) const;         // 0x3e074c
  float GetUpgradeProgress(CBaseTower *t, STowerInfo *info, unsigned path) const;          // 0x3e07d8, of the XP
};

// The looks of towers that the shop sells.
struct SProjectileSkinInfo {
  std::string name;
  char pad18[0x18];
  std::string icon;                                // +0x30, a guess
  char pad48[0x18];
  std::string tower;                               // +0x60
};
class CProjectileSkinDataList {
public:
  virtual ~CProjectileSkinDataList();
  virtual SProjectileSkinInfo *Get(std::string name, bool unknown);  // slot 2
  virtual bool Has(std::string name);              // slot 3
  virtual SProjectileSkinInfo *Get(int i);         // slot 4
  int GetCount() const { return items.size(); }

  char pad8[0x50];
  std::vector<SProjectileSkinInfo *> items;        // +0x58
};

class CMapMaskModifier {
public:
  virtual ~CMapMaskModifier();
  Vec2 at;                                         // +0x8
  unsigned ground;
  std::vector<CBaseTower *> towers;                // +0x18, on it
};
class CMap {
public:
  bool Fits(CBaseTower *t, CMapMaskModifier **on) const;  // 0x4563b4
  bool IsOutside(const Vec2 &at, float radius) const;     // 0x4569b4
  const FloatRect &GetBounds() const { return bounds; }
  Vec2 KeepInside(const Vec2 &at) const;           // 0x456b70
  static float GetBorder();                        // 0x4574dc

  // An arrow that shows where bloons come in.
  struct SArrow {
    Vec2 at;
    float angle;
  };
  char pad0[0x48];
  FloatRect bounds;                                // +0x48
  std::vector<SArrow> arrows, arrowsReverse, arrowsCoop, arrowsReverseCoop;  // +0x58, which is which is a guess
  unsigned effects;                                // +0xb8, bits by kEffectNames
};
struct CPathPosition {
  CPathPosition();
  Vec2 step;
  Vec2 position;                                   // +0x8
  float unknown10[11];
};
class CPath {
public:
  CPathPosition GetPosition(const float &distance) const;  // 0x5578e0
};
class CPathManager {
public:
  bool FindClosest(const Vec2 &to, CPath *&path, float &distance, float most, bool notHidden) const;  // 0x559758
};

// The towers of today's Preferred Monkey. src/screen/ has the same struct.
struct SPreferredMonkeyInfo {
  bool IsActive() const {
    return !id.empty() && index >= 0 && !towers.empty() && towers.begin()->second != 0 && !track.empty() && end != 0;
  }
  std::map<std::string, unsigned> towers;               // how many of each have the discount
  std::string building;                            // +0x18, not traced
  std::string track;                               // +0x30
  unsigned long end;                               // +0x48
  std::string id;                                  // +0x50
  int index;                                       // +0x68
  bool unknown6c;
  float towerDiscount, upgradeDiscount;            // +0x70
  float unknown78, unknown7c;
};

// A battle: what the menus chose for it, its cash and free towers.
class CGameData {
public:
  bool TakeFreeTower(unsigned long type);          // 0x471444
  int CountFreeTowers(unsigned long type);         // 0x45f804
  void SpendCash(double cash);                     // 0x4713f0
  void AddCash(double cash);
  void SetAgentsOffset(float v) { agentsOffset = v; }
  void SetAbilitiesOffset(float v) { abilitiesOffset = v; }
  const SPreferredMonkeyInfo *GetPreferredMonkey() const;  // 0x4719e8

  char pad0[0x60];
  std::string mapName;                             // +0x60, a guess
  std::string GetMapName() const { return mapName; }
  int map;                                         // +0x78
  int unknown7c;
  int unknown80;                                   // 3 = nothing is counted, see CTowerSelectionButtons::Update
  int difficulty;                                  // +0x84
  char pad88[8];
  int lives;                                       // +0x90
  double cash;                                     // +0x98
  int round;                                       // +0xa0
  char pada4[0x50];
  bool hidesTips;                                  // +0xf4, name is a guess
  char padf5[0x93];
  bool noPreferred;                                // +0x188, guessed from its use
  char pad189[0x1f];
  int side;                                        // +0x1a8, of a co-op game
  char pad1ac[4];
  std::string playerNames[2];                      // +0x1b0, of a co-op game, the own one first
  char pad1e0[0x94];
  float shopOffset;                                // +0x274, how far the tower shop is scrolled
  float agentsOffset, abilitiesOffset;             // +0x278, and the two lists of the ability bar
};
struct STrackProgress {
  char pad0[0x18];
  bool wonImpoppable, wonHard, wonMedium, wonEasy;  // +0x18, names are guesses
  bool wonReverse, wonClassic;                     // +0x1c, co-op only, from the medals of the track list
  char pad1e[2];
  int plays;                                       // +0x20, a guess, 0 = the map counts as new
};
class CPlayerProfile {
public:
  int GetInputMode() const;                        // 0x4a7d88, 1 = two buttons confirm, 2 = mouse
  void UnlockTower(const unsigned long &tower);    // 0x4a5f68
  unsigned long GetTowerPops(const unsigned long &tower) const;  // 0x4a6b2c
  void UnlockLevel4(const unsigned long &tower);   // 0x4a6064
  int ToggleInputMode();                           // 0x4a7d24, the new one
  bool TakeFreeTower(unsigned long type);          // 0x4a5c1c
  int CountFreeTowers(const unsigned long &type);  // 0x4757d8
  const float &GetTowerXP(const unsigned long &type) const;  // 0x475828
  bool IsTowerUnlocked(const unsigned long &type) const;     // 0x48a834
  bool IsUpgradeUnlocked(const unsigned long &type, unsigned path, unsigned tier) const;  // 0x48a8c4
  int GetLevelSeen(const unsigned long &type, unsigned path);  // 0x4a6160, how many the almanac has shown
  void SetLevelSeen(const unsigned long &type, unsigned path, int level);  // 0x489d38
  bool HasAllUpgrades(const unsigned long &type) const;      // 0x4a5ed8, bought
  void Save(class CFileSystem *files, bool unknown1, bool unknown2);  // 0x48ab5c
  bool HasSeenHelp(const std::string &screen) const;  // 0x475d20, these four are guesses
  void SetSeenHelp(const std::string &screen, bool seen);  // 0x476f9c
  float GetAchievementProgress(std::string id) const;  // 0x4a7b78, percent, name is a guess
  bool HasSeenUnlock(const std::string &tower) const;  // 0x475c28
  void SetSeenUnlock(const std::string &tower, bool seen);  // 0x476d8c
  void SetLanguage(const std::string &code);       // 0x4a7dd0
  struct STrackProgress *GetTrack(std::string track);  // 0x4a6598, or 0, name is a guess
  std::vector<std::string> &GetSpecialtyList();    // 0x4a7864
  int GetSpecialtyLevel(const std::string &name);  // 0x4a762c
  bool HasSpecialtyUpgrade(const std::string &name) const;  // 0x4a74fc
  void SetSpecialtyUpgrade(const std::string &name, bool on);  // 0x4a7660
  bool HasSpecialty(const std::string &name) const;  // 0x4a7840
  void ClearSpecialtyUpgrades();                   // 0x4a78e0
  bool SpendMonkeyMoney(unsigned amount, const std::string &what, const std::string &where);  // 0x4a5930
  bool HasUpgrade(const std::string &id) const;    // 0x476008
  void SetUpgrade(const std::string &id, bool on);  // 0x476120
  long GetFakeSubscription(int kind) const;         // 0x4a9438
  bool HasViewedScreenHelp(const std::string &id) const;  // 0x475d20
  void SetSpecialtyLevel(const std::string &name, int level);  // 0x4a75f8
  void AddSpecialty(const std::string &name);      // 0x4a786c
  void SetViewedAgent(unsigned long agent, bool on);  // 0x4767e4
  void AddAgent(unsigned long agent);              // 0x4778ac
  bool HasPremiumUpgrade(std::string sku) const;   // 0x4a641c
  long GetSubscriptionEnd(const std::string &sku) const;  // 0x4a6548, or 0, name is a guess
  bool HasSubscription(const std::string &sku) { return subscriptions.find(sku) != subscriptions.end(); }
  std::vector<std::string> &GetPremiumUpgrades();  // 0x4a7934
  const float &GetLabValue(const std::string &name);  // 0x4756a4
  void SetUnlocking(unsigned long v) { unlocking = v; }

  char pad0[0x28];
  unsigned long level;                             // +0x28
  char pad30[0x168];
  unsigned shownTips;                              // +0x198, a bit for each tip
  char pad19c[0xc];
  unsigned long unlocking;                         // +0x1a8, the tower whose upgrades the player is buying
  char pad1b0[0x78];
  unsigned long money, tokens;                     // +0x228
  char pad238[0x48];
  std::map<std::string, long> subscriptions;       // +0x280, when each ends
  unsigned long unknown298;                        // goes to the other player of a co-op game
  char pad2a0[4];
  bool showsHints;                                 // +0x2a4, a guess
  char pad2a5[2];
  bool everyplayOn;                                // +0x2a7
  bool showsTips;                                  // +0x2a8, a guess; the pause screen calls it AutoRound
  char pad2a9[0x57];
  std::vector<std::string> labs;                   // +0x300, name is a guess
  long nextDailyReward;                            // +0x318, in seconds of the server's clock, name is a guess
  char pad320[4];
  int dailyRewardDays;                             // +0x324, days in a row, name is a guess
  char pad328[0x20];
  unsigned long bloonsPopped;                      // +0x348
  char pad350[0xb0];
  int coopGames;                                   // +0x400, won and lost, name is a guess
  char pad404[0x1b0];
  int bloonvasionPrize;                            // +0x5b4, name is a guess
  int pad5b8;
  int bloonvasionRound;                            // +0x5bc, name is a guess
  char pad5c0[0x138];
  bool usesLevels;                                 // +0x6f8, the shop and the upgrades need levels and cash, a guess
  bool freeTowers;                                 // +0x6f9, everything costs nothing
};
class CGameRules {
public:
  float rewardScale;                               // the names are from the files, src/loaders/ has the whole class
  bool canSave;
  bool canEarnMoney;                               // +0x5
  bool pauseBetweenRounds;
  int targetRound;                                 // +0x8
  char padc[0x18];
  int roundsToLive;                                // +0x24, of a tower, -1 = any number, a guess
  char pad28[0x11];
  bool freeTowersOnly;                             // +0x39, freeTowersSecondRound of the files
  char pad3a[0xa];
  bool disableHints;                               // +0x44
  bool disableEveryplay;
  char pad46[0xe];
  int maxNumberOfEachTower, maxNumberOfTotalTowers;  // +0x54, -1 = any number
  unsigned long lockedTowers;                      // +0x60, a bit per type
  char pad68[0x100];
  unsigned long discountTowers2;                   // +0x168, only these can be placed if there are any

  bool CanAddTower(int ofThatType, int all) const;  // 0x4b1b50
  int GetTowerPrice(const CBaseTower *tower, const STowerInfo *info) const;  // 0x4b1c30
  signed char GetLockedUpgradeCap(const std::string &tower, unsigned char path) const;  // 0x4b1a0c, -1 = none
  int GetUpgradePrice(const CBaseTower *tower, int cost) const;  // 0x4b1b84
  unsigned GetSellPrice(const CBaseTower *tower, const STowerInfo *info) const;  // 0x4b1cc8
};
// What fires while a tower picks another one, see src/tower/OverclockTowerTask.cpp.
class COverclockTowerTask {
public:
  void SetTarget(Vec2 at) { target = at; }

  char pad0[0x1a8];
  bool hasTarget;                                  // +0x1a8
  Vec2 target;                                     // +0x1ac
};

// Takes videos of battles. Names are ours.
class IRecorder {
public:
#define V(n) virtual void vf##n();
  V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7)
  virtual bool IsAvailable();                      // slot 8
  V(9)
  virtual void SetAvailable(bool on);
  V(11) V(12) V(13)
  virtual void Start(bool on);                     // slot 14
  virtual void Stop();
  virtual bool IsRecording();
  V(17) V(18) V(19)
  virtual void ShowLast();                         // slot 20
  virtual bool HasRecording();
#undef V
};
class CBloon;
class CDebugXml {
public:
  bool GetValue(const std::string &name);          // 0x778fc4
};
class CBloonManager {
public:
  virtual ~CBloonManager();
  std::vector<CBloon *> bloons;                    // +0x8
};
class CRoundManager {
public:
  bool IsOver() const;                             // 0x4312b4, all bloons of the round came
  char pad0[0x28];
  int round;                                       // +0x28
  char pad2c[8];
  bool running;                                    // +0x34
};
class CBossManager {
public:
  char pad0[0xa];
  bool showsAbilities, showsHealth;                // +0xa
};
class CWeaponTask;
class CWeaponTaskManager {
public:
  enum { COLLECTABLE = 13 };
  void GetInRange(int kind, const Vec2 &at, std::vector<CWeaponTask *> &out, float radius) const;  // 0x446cb0
};
// Bananas and the like.
class CCollectableTask {
public:
  bool CanCollect() const;                         // 0x56b948
  bool IsOwn() const;                              // 0x56b968
  void Collect();                                  // 0x56bdfc
  char pad0[0xd0];
  CBaseTower *tower;                               // +0xd0
};

// The weapons that the player fires, by their type.
class CManualWeaponManager {
public:
  const std::set<CWeapon *> GetWeapons(CBaseTower *t) const;  // 0x52fba4
  char pad0[0x38];
  std::map<unsigned, std::set<CWeapon *> > weapons;  // +0x38
};
class CWeaponFactoryBase {
public:
  virtual ~CWeaponFactoryBase();
  char pad8[0x78];
};
class CWeaponFactory : public CWeaponFactoryBase, public CFlagStringConvertor {};

// Any of the factories.
class CBaseFactory {
public:
  virtual ~CBaseFactory();
  virtual void vf2();
  virtual void vf3();
  virtual void LoadAll();                          // slot 4
};

class CGameSystemPointers {
public:
  void *unknown0;
  CTextureManager *textures;   // +0x8
  void *unknown10;
  class CInput *input;         // +0x18
  class CDeviceInfo *deviceInfo;
  class CFontManager *fonts;   // +0x28
  class CBaseFileIO *files;    // +0x30
  class CScreenManager *screens;  // +0x38
  char pad40[0x10];
  class CTransitions *transitions;  // +0x50
  class CStoreInterface *store;  // +0x58
  class CAchievementScoreInterface *social;  // +0x60
  class CDebugXml *debug;      // +0x68
  void *unknown70;
  CConnection *connection;     // +0x78
  char pad80[0x18];
  IRecorder *recorder;         // +0x98
  char pada0[0x18];
  class CLoc *loc;             // +0xb8
  void *unknownc0;
  CEventManager *events;       // +0xc8
  char padd0[0x10];
  CBloonManager *bloons;       // +0xe0
  CWeaponTaskManager *tasks;   // +0xe8
  CTowerManager *towers;       // +0xf0
  CRoundManager *rounds;       // +0xf8
  CPathManager *paths;         // +0x100
  CAircraftManager *aircraft;  // +0x108
  CManualWeaponManager *manualWeapons;  // +0x110
  class COdysseyManager *odyssey;  // +0x118
  char pad120[8];
  class CDailyQuestManager *quests;  // +0x128
  char pad130[8];
  CTowerFactory *towerFactory; // +0x138
  CWeaponFactory *weaponFactory;  // +0x140
  char pad148[8];
  CBaseFactory *bloonFactory;  // +0x150
  char pad158[0x10];
  CBaseFactory *buildings;     // +0x168, of the specialties, name is ours
  char pad170[0x10];
  CPlayerProfile *profile;     // +0x180
  CGameData *mode;             // +0x188
  CGameRules *rules;           // +0x190
  CMap *map;                   // +0x198
  class CCloudSaveSystem *cloudSave;  // +0x1a0
  class C_AdManager *ads;      // +0x1a8
  char pad1b0[0x28];
  CBossManager *bosses;        // +0x1d8
  class CBloonvasionManager *bloonvasion;  // +0x1e0
  char pad1e8[0x20];
  class CFakeSubscriptions *subscriptions;  // +0x208
  char pad210[8];
  CProjectileSkinDataList *skins;  // +0x218
};
