// The factory that makes the rounds of a file, and the rounds that no file has. CRoundFactory and SRoundInfo are in the binary.
#pragma once
#include "base_factory.h"
#include "bloon_wave.h"
#include "flag_string_convertor.h"
#include "round.h"

struct SRoundInfo {
  SRoundInfo() : exists(false) {}
  bool exists;                 // false for the numbers that the file leaves out
  std::string hint;            // +0x8
  std::vector<SWaveInfo> waves;  // +0x20
};

// The engine's random numbers: minstd, a state of 32 bits.
class MinStd {
public:
  MinStd(unsigned s = 1) { Seed(s); }
  void Seed(unsigned s) {
    state = s % 2147483647;
    if (state == 0) state = 1;
  }
  unsigned Next() { return state = state * 48271ul % 2147483647; }
  float Unit() { return Next() / 2147483647.f; }  // 0 to 1
  unsigned state;
};

class CRoundFactory : public CBaseFactory<std::vector<SRoundInfo>, CRound>, public CFlagStringConvertor {
public:
  CRoundFactory();                                                                // 0x3cabe0
  virtual std::vector<SRoundInfo> *Create(const json_spirit::mObject &object);    // 0x3cb704
  virtual CRound *Instantiate(std::vector<SRoundInfo> *info, int id);             // 0x3cc554
  CRound *GenerateEndless();                                                      // 0x3cae8c
  CRound *GenerateFreeplay();                                                     // 0x3cb3a8

  float Random() { return random.Unit(); }
  void ApplyRules(SWaveInfo &wave) const;

  unsigned round;              // +0xa0, the round to make
  MinStd random;               // +0xa4
  unsigned seed;               // +0xa8
};
