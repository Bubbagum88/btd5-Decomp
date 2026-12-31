// The events of a co-op game (Game/Events/NetworkEvents.cpp). Class names are in the binary; the numbers of the events are too, their
// names here are ours, like those of the members. docs/coop-protocol.md says what each one does.
#pragma once
#include <istream>
#include <ostream>
#include <string>
#include <vector>
#include "../ability/event_base.h"
#include "../ability/json_reader.h"
#include "../ability/vec2.h"

enum eNetworkEventType {
  kPlayerInfo = 1, kNetwork2, kSelectedTower, kDeselectedTower, kNetwork5, kChangeGameMode, kChangeMap, kNetwork8, kSyncLives,
  kNetwork10, kNetwork11, kNetwork12, kRequestStartRound, kStartRound, kRequestFastForward, kFastForward, kRoundComplete,
  kBuiltTower, kConfirmBuiltTower, kSoldTower, kUpgradedTower, kSentBloonWave, kRemovedBloonWave, kNetwork24, kNetwork25,
  kNetwork26, kTargetModeChanged, kFlightPathChanged, kUsedAbility, kTargetPositionChanged, kMovementPositionChanged,
  kPatrolPositionChanged, kRedeploy, kOverclock, kCollected, kTowerBoost, kBloonBoost, kGaveMoney, kMoneyUpdate,
  kFreeplayDecision, kNetwork41, kNetTick
};

// Raw bytes, the same order as on the phone. Macros, not functions: the game has all of this in line, many times over.
#define READ(value) in.read((char *)&value, sizeof(value));
#define WRITE(value) out.write((const char *)&value, sizeof(value));
#define READ_AT(at) READ(at.x) READ(at.y)
#define WRITE_AT(at) WRITE(at.x) WRITE(at.y)
#define READ_TEXT(text)                       \
  {                                           \
    unsigned length = 0;                      \
    READ(length)                              \
    text.resize(length);                      \
    for (unsigned at = 0; at < length; ++at) {  \
      char c = 0;                             \
      READ(c)                                 \
      text[at] = c;                           \
    }                                         \
  }
#define WRITE_TEXT(text)                      \
  {                                           \
    unsigned length = text.length();          \
    WRITE(length)                             \
    out.write(text.c_str(), length);          \
  }
#define READ_NUMBERS(list)                    \
  READ(count)                                 \
  for (unsigned i = 0; i < count; ++i) {      \
    int number = 0;                           \
    READ(number)                              \
    list.push_back(number);                   \
  }
#define WRITE_NUMBERS(list)                   \
  count = list.size();                        \
  WRITE(count)                                \
  for (unsigned i = 0; i < list.size(); ++i) WRITE(list[i])
#define READ_TEXTS(list)                      \
  READ(count)                                 \
  for (unsigned i = 0; i < count; ++i) {      \
    std::string text;                         \
    READ_TEXT(text)                           \
    list.push_back(text);                     \
  }
#define WRITE_TEXTS(list)                     \
  count = list.size();                        \
  WRITE(count)                                \
  for (unsigned i = 0; i < list.size(); ++i) WRITE_TEXT(list[i])

struct SNetworkEventData {
  SNetworkEventData(int t = 0) : type(t) {}
  virtual ~SNetworkEventData() {}
  virtual void Read(std::istream &in) { READ(type) }
  virtual void ReadFromJSON(JSON_PropertyReader &reader) {
    unsigned long number = 0;
    reader.Read(number, "Type");
    type = number;
  }
  virtual void Write(std::ostream &out) const { WRITE(type) }
  int type;                                         // +0x8
};

// How an event is read and written.
#define STREAM(reads, writes)                                                      \
  virtual void Read(std::istream &in) { SNetworkEventData::Read(in); reads }       \
  virtual void Write(std::ostream &out) const { SNetworkEventData::Write(out); writes }
#define STREAM1(a) STREAM(READ(a), WRITE(a))
#define STREAM2(a, b) STREAM(READ(a) READ(b), WRITE(a) WRITE(b))
#define STREAM3(a, b, c) STREAM(READ(a) READ(b) READ(c), WRITE(a) WRITE(b) WRITE(c))
#define STREAM4(a, b, c, d) STREAM(READ(a) READ(b) READ(c) READ(d), WRITE(a) WRITE(b) WRITE(c) WRITE(d))

struct SSendingPlayerInfo : SNetworkEventData {
  SSendingPlayerInfo()
      : SNetworkEventData(kPlayerInfo) {}
  virtual void Read(std::istream &in) {
    SNetworkEventData::Read(in);
    READ_TEXT(text10)
    READ_TEXT(text28)
    READ(number40)
    READ(flag44)
    READ(flag45)
    READ(long48)
    READ(number50)
    READ(number54)
    READ(long58)
    READ(flag60)
    unsigned count = 0;
    READ_TEXTS(texts68)
    READ_NUMBERS(numbers80)
    READ_TEXTS(texts98)
    READ_TEXTS(textsb0)
    READ_NUMBERS(numbersc8)
    READ(longe0)
    READ_TEXT(texte8)
    READ(number100)
    READ_TEXT(text108)
    READ(number120)
  }
  virtual void Write(std::ostream &out) const {
    SNetworkEventData::Write(out);
    WRITE_TEXT(text10)
    WRITE_TEXT(text28)
    WRITE(number40)
    WRITE(flag44)
    WRITE(flag45)
    WRITE(long48)
    WRITE(number50)
    WRITE(number54)
    WRITE(long58)
    WRITE(flag60)
    unsigned count;
    WRITE_TEXTS(texts68)
    WRITE_NUMBERS(numbers80)
    WRITE_TEXTS(texts98)
    WRITE_TEXTS(textsb0)
    WRITE_NUMBERS(numbersc8)
    WRITE(longe0)
    WRITE_TEXT(texte8)
    WRITE(number100)
    WRITE_TEXT(text108)
    WRITE(number120)
  }
  std::string text10, text28;
  int number40;
  bool flag44, flag45;
  unsigned long long48;
  int number50, number54;
  unsigned long long58;
  bool flag60;
  std::vector<std::string> texts68;
  std::vector<int> numbers80;
  std::vector<std::string> texts98, textsb0;
  std::vector<int> numbersc8;
  unsigned long longe0;
  std::string texte8;
  int number100;
  std::string text108;
  int number120;
};
struct SOpponentSelectedTower : SNetworkEventData {
  SOpponentSelectedTower() : SNetworkEventData(kSelectedTower) {}
  STREAM2(tower, towerType)
  int tower;                                        // +0xc
  unsigned long towerType;
};
struct SOpponentDeselectedTower : SNetworkEventData {
  SOpponentDeselectedTower() : SNetworkEventData(kDeselectedTower) {}
  STREAM1(tower)
  int tower;
};
struct SChangeGameMode : SNetworkEventData {
  SChangeGameMode() : SNetworkEventData(kChangeGameMode) {}
  STREAM1(mode)
  int mode;
};
struct SChangeMap : SNetworkEventData {
  SChangeMap() : SNetworkEventData(kChangeMap) {}
  STREAM(READ_TEXT(map), WRITE_TEXT(map))
  std::string map;                                  // +0x10
};
struct SOpponentSyncRetrieved : SNetworkEventData {
  SOpponentSyncRetrieved() : SNetworkEventData(kSyncLives) {}
  STREAM1(lives)
  int lives;
};
struct SRequestStartRound : SNetworkEventData {
  SRequestStartRound() : SNetworkEventData(kRequestStartRound) {}
  STREAM1(round)
  int round;
};
struct SHostStartingARound : SNetworkEventData {
  SHostStartingARound() : SNetworkEventData(kStartRound) {}
  STREAM3(roundSeed, towerSeed, time)
  int roundSeed, towerSeed;                         // +0xc
  double time;                                      // +0x18
};
struct SRequestFastForward : SNetworkEventData {
  SRequestFastForward() : SNetworkEventData(kRequestFastForward) {}
  STREAM1(fast)
  bool fast;
};
struct SFastForward : SNetworkEventData {
  SFastForward() : SNetworkEventData(kFastForward) {}
  STREAM2(fast, unknownd)
  bool fast, unknownd;
};
struct SOpponentRoundComplete : SNetworkEventData {
  SOpponentRoundComplete() : SNetworkEventData(kRoundComplete) {}
  STREAM1(round)
  int round;
};
struct SOpponentBuiltATower : SNetworkEventData {
  SOpponentBuiltATower() : SNetworkEventData(kBuiltTower) {}
  virtual void Read(std::istream &in) {
    SNetworkEventData::Read(in);
    READ(tower)
    READ(towerType)
    READ_AT(at)
    READ(seed)
    READ(time)
    unsigned count = 0;
    READ(count)
    for (unsigned i = 0; i < count; ++i) {
      int number;
      READ(number)
      list.push_back(number);
    }
  }
  virtual void ReadFromJSON(JSON_PropertyReader &reader) {
    SNetworkEventData::ReadFromJSON(reader);
    reader.Read(tower, "TowerID");
    reader.Read(towerType, "TowerType");
    reader.Read(at.x, "Position.x");
    reader.Read(at.y, "Position.y");
    reader.Read(seed, "RandSeed");
    reader.Read(time, "BuildTime");
  }
  virtual void Write(std::ostream &out) const {
    SNetworkEventData::Write(out);
    WRITE(tower)
    WRITE(towerType)
    WRITE_AT(at)
    WRITE(seed)
    WRITE(time)
    unsigned count;
    WRITE_NUMBERS(list)
  }
  unsigned tower;                                   // +0xc
  unsigned long towerType;                          // +0x10
  Vec2 at;                                          // +0x18
  unsigned seed;                                    // +0x20
  double time;                                      // +0x28
  std::vector<int> list;                            // +0x30
};
struct SOpponentConfirmBuiltATower : SNetworkEventData {
  SOpponentConfirmBuiltATower() : SNetworkEventData(kConfirmBuiltTower) {}
  STREAM3(tower, time, valid)
  int tower;
  double time;                                      // +0x10, when it goes live
  bool valid;                                       // +0x18
};
struct SOpponentSoldATower : SNetworkEventData {
  SOpponentSoldATower() : SNetworkEventData(kSoldTower) {}
  STREAM1(tower)
  int tower;
};
struct SOpponentUpgradedATower : SNetworkEventData {
  SOpponentUpgradedATower() : SNetworkEventData(kUpgradedTower) {}
  STREAM4(tower, levels[0], levels[1], seed)
  virtual void ReadFromJSON(JSON_PropertyReader &reader) {
    SNetworkEventData::ReadFromJSON(reader);
    reader.Read(tower, "TowerID");
    {
      int both[2] = {0, 0};
      reader.Read(both[0], "Levels[0]");
      reader.Read(both[1], "Levels[1]");
      levels[0] = both[0];
      levels[1] = both[1];
    }
    reader.Read(seed, "RandSeed");
  }
  unsigned tower;
  short levels[2];                                  // +0x10
  unsigned seed;                                    // +0x14
};
struct SOpponentSentBloonWave : SNetworkEventData {
  SOpponentSentBloonWave() : SNetworkEventData(kSentBloonWave) {}
  STREAM4(set, wave, camo, regen)
  virtual void ReadFromJSON(JSON_PropertyReader &reader) {
    SNetworkEventData::ReadFromJSON(reader);
    reader.Read(set, "BloonSetType");
    reader.Read(wave, "WaveID");
    unsigned isCamo = 0, isRegen = 0;
    reader.Read(isCamo, "IsCamo");
    reader.Read(isRegen, "IsRegen");
    camo = isCamo;
    regen = isRegen;
  }
  unsigned set, wave;                               // +0xc
  unsigned char camo, regen;                        // +0x14
};
struct SOpponentRemovedBloonWave : SNetworkEventData {
  SOpponentRemovedBloonWave() : SNetworkEventData(kRemovedBloonWave) {}
  STREAM1(wave)
  int wave;
};
struct SOpponentTowerTargetModeChanged : SNetworkEventData {
  SOpponentTowerTargetModeChanged() : SNetworkEventData(kTargetModeChanged) {}
  STREAM2(tower, mode)
  int tower, mode;
};
struct SOpponentFlightPathChanged : SNetworkEventData {
  SOpponentFlightPathChanged() : SNetworkEventData(kFlightPathChanged) {}
  STREAM2(tower, path)
  int tower, path;
};
struct SOpponentUsedAbility : SNetworkEventData {
  SOpponentUsedAbility() : SNetworkEventData(kUsedAbility) {}
  STREAM3(tower, ability, unknown14)
  int tower, ability;
  bool unknown14;
};
struct SOpponentTargetPositionChanged : SNetworkEventData {
  SOpponentTargetPositionChanged() : SNetworkEventData(kTargetPositionChanged) {}
  STREAM(READ(tower) READ_AT(at), WRITE(tower) WRITE_AT(at))
  int tower;
  Vec2 at;                                          // +0x10
};
struct SOpponentMovementPositionChanged : SNetworkEventData {
  SOpponentMovementPositionChanged() : SNetworkEventData(kMovementPositionChanged) {}
  STREAM(READ(tower) READ_AT(at), WRITE(tower) WRITE_AT(at))
  int tower;
  Vec2 at;
};
struct SOpponentPatrolPositionChanged : SNetworkEventData {
  SOpponentPatrolPositionChanged() : SNetworkEventData(kPatrolPositionChanged) {}
  STREAM(READ(tower) READ_AT(from) READ_AT(to), WRITE(tower) WRITE_AT(from) WRITE_AT(to))
  int tower;
  Vec2 from, to;                                    // +0x10
};
struct SOpponentRedeploy : SNetworkEventData {
  SOpponentRedeploy() : SNetworkEventData(kRedeploy) {}
  STREAM(READ(tower) READ(unknown10) READ_AT(at), WRITE(tower) WRITE(unknown10) WRITE_AT(at))
  int tower, unknown10;
  Vec2 at;                                          // +0x14
};
struct SOpponentOverclock : SNetworkEventData {
  SOpponentOverclock() : SNetworkEventData(kOverclock) {}
  STREAM(READ(tower) READ_AT(at), WRITE(tower) WRITE_AT(at))
  int tower;
  Vec2 at;
};
struct SOpponentCollectedCollectable : SNetworkEventData {
  SOpponentCollectedCollectable() : SNetworkEventData(kCollected) {}
  STREAM(READ(unknownc) READ_AT(at) READ(unknown18), WRITE(unknownc) WRITE_AT(at) WRITE(unknown18))
  int unknownc;
  Vec2 at;
  bool unknown18;
};
struct SOpponentActivatedTowerBoost : SNetworkEventData {
  SOpponentActivatedTowerBoost() : SNetworkEventData(kTowerBoost) {}
  virtual void Read(std::istream &in) { SNetworkEventData::Read(in); }
  virtual void Write(std::ostream &out) const { SNetworkEventData::Write(out); }
};
struct SOpponentActivatedBloonBoost : SNetworkEventData {
  SOpponentActivatedBloonBoost() : SNetworkEventData(kBloonBoost) {}
  virtual void Read(std::istream &in) { SNetworkEventData::Read(in); }
  virtual void Write(std::ostream &out) const { SNetworkEventData::Write(out); }
};
struct SAllyGaveMoney : SNetworkEventData {
  SAllyGaveMoney() : SNetworkEventData(kGaveMoney) {}
  STREAM1(amount)
  double amount;                                    // +0x10
};
struct SAllySentMoneyUpdate : SNetworkEventData {
  SAllySentMoneyUpdate() : SNetworkEventData(kMoneyUpdate) {}
  STREAM1(money)
  double money;
};
struct SAllyFreeplayDecision : SNetworkEventData {
  SAllyFreeplayDecision() : SNetworkEventData(kFreeplayDecision) {}
  STREAM1(choice)
  int choice;
};
struct SGameNetTick : SNetworkEventData {
  struct SPosition {
    SPosition(int t, const Vec2 &a) : tower(t), at(a) {}
    int tower;
    Vec2 at;
  };
  SGameNetTick() : SNetworkEventData(kNetTick) {}
#define READ_POSITIONS(list)                  \
  {                                           \
    unsigned count = 0;                       \
    READ(count)                               \
    for (unsigned i = 0; i < count; ++i) {    \
      int tower = 0;                          \
      Vec2 at;                                \
      READ(tower) READ_AT(at)                 \
      list.push_back(SPosition(tower, at));   \
    }                                         \
  }
#define WRITE_POSITIONS(list)                 \
  {                                           \
    unsigned count = list.size();             \
    WRITE(count)                              \
    for (size_t i = 0; i < count; ++i) {      \
      WRITE(list[i].tower) WRITE_AT(list[i].at) \
    }                                         \
  }
  STREAM(READ(time) READ_POSITIONS(targets) READ_POSITIONS(aircraft),
         WRITE(time) WRITE_POSITIONS(targets) WRITE_POSITIONS(aircraft))
  double time;                                      // +0x10
  std::vector<SPosition> targets, aircraft;         // +0x18
};

// What the game's event manager gets.
class CNetworkEvent : public IEvent {
public:
  CNetworkEvent(int t, SNetworkEventData *d) : type(t), data(d) { data->type = t; }
  int type;                                         // +0x8
  SNetworkEventData *data;                          // +0x10
};
template <eNetworkEventType T> class CGameNetworkEvent : public CNetworkEvent {
public:
  CGameNetworkEvent(SNetworkEventData *d) : CNetworkEvent(T, d) {}
};
