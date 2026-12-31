// BTD5
// MATCH 0x8259ec _ZN22CRandomNumberGeneratorC2Ej
// MATCH 0x825b28 _ZN22CRandomNumberGeneratorD2Ev
// MATCH 0x825b2c _ZN22CRandomNumberGeneratorD0Ev
// MATCH 0x825b30 _ZN22CRandomNumberGenerator4NextEv
#include "../constants/log_channels.h"
#include "random.h"

inline void CRandomNumberGenerator::SetSeed(unsigned s) {
  engine.seed(s);
  seed = s;
}

CRandomNumberGenerator::CRandomNumberGenerator(unsigned seed_) : seed(seed_), calls(0) {
  SetSeed(seed_);
}

CRandomNumberGenerator::~CRandomNumberGenerator() {}

unsigned CRandomNumberGenerator::Next() {
  ++calls;
  return engine();
}
