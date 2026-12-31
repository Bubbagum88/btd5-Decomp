// The daily quests (tower factory names, texts and events are the ones of the game). Class names, the manager's method names and
// SetTypeDataFromJSON are in the binary; other names are ours.
#pragma once
#include <string>
#include "../boss/boss_manager.h"
#include "../boss/profile.h"
#include "../ability/bloon.h"
#include "../ability/events.h"
#include "../ability/json_reader.h"
#include "../ability/string_helper.h"
#include "../ability/tower_manager.h"

std::string FormatNumber(int number, const std::string &separator);  // 0x83d148, with one between the thousands

class CDailyQuest {
public:
  CDailyQuest(std::string id, int target, bool isLong, std::string descriptionId, bool descriptionUsesValue);  // 0x44d408
  virtual void Subscribe(CEventManager *events) {}
  virtual void Unsubscribe(CEventManager *events) {}
  virtual void SubscribeToGame(CEventManager *events) {}  // only while a game runs
  virtual void UnsubscribeFromGame(CEventManager *events) {}
  virtual void SetTypeDataFromJSON(JSON_PropertyReader reader, json_spirit::mObject data, CGameSystemPointers *systems) {}
  virtual std::string GetDescription(CGameSystemPointers *systems) const = 0;
  virtual void CheckDone(CGameSystemPointers *systems) {}  // when it starts: is it done already?

  void Reset();                                     // 0x44d50c
  void SetSystems(CGameSystemPointers *s);          // 0x44d518
  void AddProgress(int amount);                     // 0x44d520
  void SetProgress(int amount);                     // 0x44d540
  bool IsComplete() const;                          // 0x44d558
  void ReadReward(JSON_PropertyReader reader, const json_spirit::mObject &data, CGameSystemPointers *systems);  // 0x44d56c
  int GetDays() const;                              // 0x44d6c0
  void SetStartDay(int day);                        // 0x44d6d4

  bool IsLong() const { return isLong; }
  std::string GetId() const { return id; }
  std::string GetDescriptionId() const { return descriptionId; }

  std::string id;                                   // +0x8
  std::string unknown20;                            // +0x20
  std::string descriptionId;                            // +0x38
  bool hasWaterTower, descriptionUsesValue;         // +0x50, tower 2^23 is part of the prize
  bool isLong;                                      // +0x52, runs for five days, not one
  CGameRewardData reward;                           // +0x58
  int target;                                       // +0xa0
  bool active, rewarded;                            // +0xa4
  int progress, startDay;                           // +0xa8
  long end;                                         // +0xb0, seconds
  CGameSystemPointers *systems;                     // +0xb8
};

// How many, as text.
#define QUEST_NUMBER(n) FormatNumber(n, systems->loc->GetText("LOC_DELIMITER"))
