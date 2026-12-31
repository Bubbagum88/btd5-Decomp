// BTD5
// MATCH 0x42f9e0 _ZN5boost6random23mersenne_twister_engineIjLm32ELm351ELm175ELm19ELj3433795303ELm11ELj4294967295ELm7ELj834054912ELm15ELj4293197824ELm17ELj1812433253EE5twistEv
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
