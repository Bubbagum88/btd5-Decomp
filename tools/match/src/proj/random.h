// Random numbers. The class name is in the binary, the rest is ours.
#pragma once
#include <boost/random/mersenne_twister.hpp>

class CRandomNumberGenerator {
public:
  CRandomNumberGenerator(unsigned seed);   // 0x8259ec
  virtual ~CRandomNumberGenerator();       // 0x825b28
  void SetSeed(unsigned seed);
  unsigned Next();                         // 0x825b30

private:
  boost::mt11213b engine;
  unsigned seed;                           // +0x590
  unsigned calls;                          // +0x594
};
