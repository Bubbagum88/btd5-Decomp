// Reads files of rounds. Names in the binary: CRoundFactory, CRound, SRoundInfo, SWaveInfo, Create and Instantiate.
#pragma once
#include <vector>
#include <boost/random/linear_congruential.hpp>
#include "base_factory.h"
#include "bloon_wave.h"
#include "flag_string_convertor.h"
#include "round.h"

struct SRoundInfo {
  SRoundInfo() : exists(false) {}
  bool exists;                 // false in the gaps between the rounds of a file
  std::string hint;            // +0x8
  std::vector<SWaveInfo> waves;  // +0x20
};

class CRoundFactory : public CBaseFactory<std::vector<SRoundInfo>, CRound>, public CFlagStringConvertor {
public:
  CRoundFactory();                                                              // 0x6daff0
  virtual std::vector<SRoundInfo> *Create(const json_spirit::mObject &object);  // 0x6db16c
  virtual CRound *Instantiate(std::vector<SRoundInfo> *info);                   // 0x6dbbbc

  unsigned round;                          // +0xc0, the one to make
  boost::random::minstd_rand0 random;      // +0xc4
  unsigned seed;                           // +0xc8
};
