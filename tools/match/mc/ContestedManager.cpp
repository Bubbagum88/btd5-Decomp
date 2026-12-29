// The contested territory's side of a battle. Names are ours.
// NEAR  0x732bc0 _ZNK16ContestedManager15GetRoundsToBeatEv
// MATCH 0x735078 _ZN16ContestedManager9SetRoundsERKNSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS0_4lessIS7_EENS5_INS0_4pairIKS7_SC_EEEEEE
// MATCH 0x734ca8 _ZN16ContestedManager9GetRoundsEv
#include "battle_setup.h"

// The original reads the attack list again before the last test. One more than the best attack so far, and at least 8 under the rounds of the level.
int ContestedManager::GetRoundsToBeat() const {
  const CRoundGeneratorV2 *generator = systems->generator;
  int rounds = generator->RoundCount(generator->ContestedDifficulty(level)) - 8;
  if (BestAttack()) rounds = MAX(BestAttack()->rounds, rounds);
  return (BestAttack() ? 1 : 0) + rounds;
}

json_spirit::mObject ContestedManager::GetRounds() {
  if (rounds.empty()) Load();
  return rounds;
}

void ContestedManager::SetRounds(const json_spirit::mObject &r) {
  rounds = r;
  Save();
}
