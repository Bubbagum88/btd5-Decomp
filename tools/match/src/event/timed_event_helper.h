// What the seasonal events with short cycles (a new map or prize every few hours) share. SpecialTimedEventHelper and the names of the
// methods marked so are in the binary.
#pragma once
#include "../ability/positionable.h"
#include "../boss/systems.h"

typedef float f32;
struct SpecialTimedEventHelper {
  static unsigned long GetSecondsLeft(const CSpecialEvents::SpecialEvent *event);                 // 0x7083c0
  static unsigned long GetSecondsLeftInCycle(const CSpecialEvents::SpecialEvent *event, float hours);  // 0x708470
  static int GetCycle(const CSpecialEvents::SpecialEvent *event, float hours);                    // 0x70856c
  static std::string GetTimeText(unsigned long seconds, CGameSystemPointers *systems);            // 0x708628
  static void SetupRewardsHelper(CBasePositionableObject *parent, f32 x, f32 y, CGameSystemPointers *const systems,
                                 std::vector<CGameRewardData> rewards);                           // 0x708810, in the binary
  static void AddTrackLists(std::map<std::string, std::vector<std::string>> &lists, CGameSystemPointers *systems);  // 0x70a0c4
  static void PopulateCycleRewardsHelper(const CSpecialEvents::SpecialEvent *event, std::vector<std::string> &pool, std::string none,
                                         uint32 cycles, uint32 amount, CGameSystemPointers *const systems,
                                         std::vector<std::vector<std::string>> &names, std::map<int32, CGameRewardData> &rewards,
                                         json_spirit::mObject selectors);                         // 0x70aa1c, in the binary
};

// Takes out what is in `values`: every one, or the first of each. Returns how many went.
template <class T> int Remove(std::vector<T> &from, const std::vector<T> &values, bool all) {
  int removed = 0;
  for (typename std::vector<T>::const_iterator value = values.begin(); value != values.end(); ++value) {
    for (typename std::vector<T>::iterator i = from.begin(); i != from.end();) {
      if (*value == *i) {
        i = from.erase(i);
        ++removed;
        if (!all) break;
      } else {
        ++i;
      }
    }
  }
  return removed;
}
template <class T> std::vector<T> &RemoveDuplicates(std::vector<T> &from) {
  for (typename std::vector<T>::iterator i = from.begin(); i != from.end(); ++i) {
    for (typename std::vector<T>::iterator j = i + 1; j != from.end();) {
      if (*i == *j)
        j = from.erase(j);
      else
        ++j;
    }
  }
  return from;
}
template <class T> void Append(std::vector<T> &to, const std::vector<T> &from) {
  for (size_t i = 0, n = from.size(); i < n; ++i) to.push_back(from[i]);
}

unsigned Hash(const char *text);                                                                  // 0x83d450
class CRandomNumberGenerator {                                                                    // in the binary, mt11213b
public:
  CRandomNumberGenerator(unsigned seed);                                                          // 0x8259ec
  virtual ~CRandomNumberGenerator();                                                              // 0x825b28
  unsigned Next();                                                                                // 0x825b30
  unsigned state[0x160];
  size_t index;                                                                                   // +0x588
  unsigned seed, count;
};
