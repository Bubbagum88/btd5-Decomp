// Reads files of rounds.
// MATCH 0x6dbbbc _ZN13CRoundFactory11InstantiateEPNSt6__ndk16vectorI10SRoundInfoNS0_9allocatorIS2_EEEE
// Two registers are swapped.
// NEAR  0x6db16c _ZN13CRoundFactory6CreateERKNSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS0_4lessIS7_EENS5_INS0_4pairIKS7_SC_EEEEEE
// MATCH 0x6daff0 _ZN13CRoundFactoryC2Ev
// MATCH 0x6dbdd0 _ZN13CRoundFactoryD2Ev
// MATCH 0x6dbe0c _ZN13CRoundFactoryD0Ev
// MATCH 0x6dc518 _ZNSt6__ndk16vectorI9SWaveInfoNS_9allocatorIS1_EEE6assignIPS1_EENS_9enable_ifIXaasr21__is_forward_iteratorIT_EE5valuesr16is_constructibleIS1_NS_15iterator_traitsIS8_E9referenceEEE5valueEvE4typeES8_S8_
// MATCH 0x6dc904 _ZNSt6__ndk16vectorI9SWaveInfoNS_9allocatorIS1_EEE21__push_back_slow_pathIRKS1_EEvOT_
// MATCH 0x6dcaa4 _ZNSt6__ndk16vectorI10SRoundInfoNS_9allocatorIS1_EEE8__appendEm
// MATCH 0x6dcd74 _ZNSt6__ndk16vectorI10SRoundInfoNS_9allocatorIS1_EEE21__push_back_slow_pathIRKS1_EEvOT_
// MATCH 0x6dd004 _ZN10SRoundInfoC2ERKS_
// MATCH 0x6dc4a0 _ZThn160_N13CRoundFactoryD1Ev
// MATCH 0x6dc4d8 _ZThn160_N13CRoundFactoryD0Ev
#include <time.h>
#include "bloon.h"
#include "json_wrapper.h"
#define FILE_NAME "Utilities/JSON/JSON_PropertyReader/JSON_Read.h"
#include "json_read.h"
#include "round_factory.h"

CRoundFactory::CRoundFactory() : round(0) {
  seed = clock();
  SetFolder("Assets/JSON/GameModeDefinitions/");
  random.seed(seed);
}

std::vector<SRoundInfo> *CRoundFactory::Create(const json_spirit::mObject &object) {
  std::vector<SRoundInfo> *info = new std::vector<SRoundInfo>;
  try {
    reader.SetObject(object);
    json_spirit::mArray rounds;
    if (reader.TryRead(rounds, "Rounds")) {
      for (size_t i = 0; i < rounds.size(); ++i) {
        reader.SetArray(rounds);
        json_spirit::mObject object;
        reader.ReadElementValue(object, i);
        reader.SetObject(object);
        SRoundInfo round;
        round.exists = true;
        int number = -1;
        reader.TryRead(number, "Round");
        reader.Read(round.hint, "Hint");
        json_spirit::mArray waves;
        reader.Read(waves, "Waves");
        for (size_t j = 0; j < waves.size(); ++j) {
          reader.SetArray(waves);
          json_spirit::mObject object;
          reader.ReadElementValue(object, j);
          reader.SetObject(object);
          SWaveInfo wave;
          std::string bloon;
          reader.Read(bloon, "Bloon");
          wave.bloon = systems->bloonTypes->Find(0, bloon);
          reader.Read(wave.camo, "IsCamo");
          // The battle's rules can make all bloons one or more kinds stronger or weaker.
          signed char shift = systems->rules->GetBloonShift(wave.bloon);
          while (shift != 0) {
            if (shift > 0) {
              wave.bloon <<= 1;
              if (wave.bloon == 0x4000) break;
              --shift;
            } else {
              wave.bloon >>= 1;
              if (wave.bloon == 2) break;
              ++shift;
            }
          }
          if (wave.bloon & systems->rules->camoBloons) wave.camo = true;
          if (systems->rules->noRegen) wave.regen = false;
          reader.Read(wave.regen, "IsRegen");
          reader.Read(wave.count, "Count");
          reader.Read(wave.start, "StartTime");
          reader.Read(wave.duration, "Duration");
          wave.duration = wave.duration > 0.1f ? wave.duration : 0.1f;
          round.waves.push_back(wave);
        }
        if (number < 0) {
          info->push_back(round);
        } else {
          if (number >= (int)info->size()) info->resize(number + 1);
          (*info)[number] = round;
        }
      }
    }
  } catch (JSON_PropertyException &e) {
    Logger::Get().Log("Game/Factories/RoundFactory.cpp", __PRETTY_FUNCTION__, 0x189, e.what());
  }
  return info;
}

CRound *CRoundFactory::Instantiate(std::vector<SRoundInfo> *info) {
  if (!info) {
    Logger::Get().Log("Game/Factories/RoundFactory.cpp", __PRETTY_FUNCTION__, 0x197, "Instantiate received NULL pointer");
    return 0;
  }
  if (round >= info->size()) return 0;
  if (!(*info)[round].exists) return 0;
  CRound *r = new CRound;
  r->hint = (*info)[round].hint;
  for (size_t i = 0; i < (*info)[round].waves.size(); ++i) {
    const SBloonInfo *bloon = systems->bloonTypes->GetByType((*info)[round].waves[i].bloon);
    int count = (*info)[round].waves[i].count;
    int bloons = bloon->prototype->GetRBE() * count;
    r->Add(new CBloonWave((*info)[round].waves[i], reinterpret_cast<CGameSystemPointers *>(systems)), bloons);
  }
  return r;
}
