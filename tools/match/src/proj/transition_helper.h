// Values that change over time in groups, by number. CTransitionHelper, Start and Process are in the binary, the other names are ours.
#pragma once
#include <string>
#include <vector>

class CTransitions {                               // the bloon thread's class, ../transition/transitions.h
public:
  CTransitions();                                  // 0x861f54
  ~CTransitions();                                 // 0x862140
  void Update(float seconds);                      // 0x862158
private:
  char pad[0x30];
};
class CEventManager;
struct GameTime;

class CTransitionHelper {
public:
  CTransitionHelper(CTransitions *transitions, const std::string &name, CEventManager *events);  // 0x85e308
  ~CTransitionHelper();                            // 0x85e3d0
  void Process(const GameTime &time);              // 0x85f128
private:
  char pad[0x60];
};
