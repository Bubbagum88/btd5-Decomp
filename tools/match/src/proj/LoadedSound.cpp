// BTD5
// MATCH 0x7d1d48 _ZN12CLoadedSoundC2Ev
// MATCH 0x7d1d7c _ZN12CLoadedSoundD2Ev
// MATCH 0x7d1dd4 _ZN12CLoadedSoundD0Ev
//
// The sounds that are loaded. See sound.h for the names.
#include "sound.h"
#include "wav_data.h"

CLoadedSound::CLoadedSound() : data(0), volume(1), channel(0), unloaded(false) {}

CLoadedSound::~CLoadedSound() {
  if (data) {
    delete data;
    data = 0;
  }
}
