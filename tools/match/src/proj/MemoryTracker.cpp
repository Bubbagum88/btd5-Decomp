// BTD5
// MATCH 0x7da2fc __cxx_global_array_dtor
// MATCH 0x7da420 __cxx_global_array_dtor.23
// MATCH 0x7dacf4 _ZThn8_N14CMemoryTracker10MusicEventE11eAudioEventj
// MATCH 0x7dab8c _ZThn8_N14CMemoryTracker10SoundEventE11eAudioEventj
// MATCH 0x7da8c0 _ZThn8_N14CMemoryTrackerD0Ev
// MATCH 0x7da838 _ZThn8_N14CMemoryTrackerD1Ev
// MATCH 0x7da87c _ZN14CMemoryTrackerD0Ev
// MATCH 0x7da544 _GLOBAL__sub_I_MemoryTracker.cpp
// MATCH 0x7da7c4 _ZN14CMemoryTrackerC2Ev
// MATCH 0x7da7f4 _ZN14CMemoryTrackerD2Ev
// MATCH 0x7da90c _ZN14CMemoryTracker12TextureEventE19eTextureLoaderEventP8CTexture
// MATCH 0x7da9c8 _ZN14CMemoryTracker11AddListenerEP22IMemoryTrackerListener
// MATCH 0x7daad8 _ZN14CMemoryTracker10SoundEventE11eAudioEventj
// MATCH 0x7dac40 _ZN14CMemoryTracker10MusicEventE11eAudioEventj
#include <boost/system/error_code.hpp>
#include "../constants/pixel_formats.h"
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "memory_tracker.h"
#include "texture.h"

CMemoryTracker::CMemoryTracker() : unknown80(1) {}
CMemoryTracker::~CMemoryTracker() {}

void CMemoryTracker::TextureEvent(eTextureLoaderEvent event, CTexture *texture) {
  switch ((int)event) {
    case 0: use.textures.bytes += texture->size; break;
    case 2: use.textures.bytes -= texture->size; break;
  }
  use.textures.Split();
}

void CMemoryTracker::AddListener(IMemoryTrackerListener *listener) { listeners.push_back(listener); }

void CMemoryTracker::SoundEvent(eAudioEvent event, unsigned bytes) {
  switch (event) {
    case AUDIO_LOADED: use.sounds.bytes += bytes; break;
    case AUDIO_UNLOADED: use.sounds.bytes -= bytes; break;
  }
  use.sounds.Split();
}

void CMemoryTracker::MusicEvent(eAudioEvent event, unsigned bytes) {
  switch (event) {
    case AUDIO_LOADED: use.music.bytes += bytes; break;
    case AUDIO_UNLOADED: use.music.bytes -= bytes; break;
  }
  use.music.Split();
}
