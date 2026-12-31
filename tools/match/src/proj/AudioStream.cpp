// BTD5
// MATCH 0x78ddb4 __cxx_global_array_dtor
// MATCH 0x78ded8 _GLOBAL__sub_I_AudioStream.cpp
// MATCH 0x78e014 _ZN13CAudioChannelD2Ev
// MATCH 0x78e018 _ZN13CAudioChannelD0Ev
// MATCH 0x78e01c _ZN12CAudioStreamC2Ejj
// MATCH 0x78e298 _ZN12CAudioStreamD2Ev
// MATCH 0x78e338 _ZN12CAudioStreamD0Ev
// MATCH 0x78e3d4 _ZN12CAudioStream22ProcessSoundRingBufferEv
// MATCH 0x78e6ac _ZN12CAudioStream10AddCommandEP12CLoadedSoundNS_19eAudioStreamCommandE
// MATCH 0x78e744 _ZN12CAudioStream11ReadSamplesER11CRingBufferIsLm65536EEj
//
// Mixes the sounds that play. See audio_stream.h for the names.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "audio_stream.h"
#include <algorithm>
#include <math.h>
#include <string.h>
#include "assert_reporter.h"
#include "events.h"

double GetTime();  // 0x77c5a0

CAudioChannel::~CAudioChannel() {}

inline void CAudioChannel::Play(CLoadedSound *next) {
  if (sound) sound->channel = 0;
  sound = next;
  sound->channel = this;
  position = 0;
  started = GetTime();
  state = PLAYING;
}

CAudioStream::CAudioStream(uint32 channelCount, uint32 sampleRate)
    : mix(0), sampleRate(sampleRate), timeStep(1.0 / (sampleRate / 1000) * 0.5), threshold(0.8f), ratio(0.3f), limiting(false), loudest(0.75f), gain(1), lowestGain(1),
      unknown6070(15), lastLoud(0), holdTime(0.5), gainSpeed(0.5f) {
  mix = new float[0x1000];
  channels.reserve(channelCount);
  for (uint32 i = 0; i < channelCount; ++i) channels.push_back(new CAudioChannel);
}

CAudioStream::~CAudioStream() {
  for (uint32 i = 0; i < channels.size(); ++i) {
    if (channels[i]) {
      delete channels[i];
      channels[i] = 0;
    }
  }
  if (mix) {
    delete[] mix;
    mix = 0;
  }
}

inline CAudioChannel *CAudioStream::GetAudioChannel(class CLoadedSound *sound) {
  if (sound->channel) return sound->channel;
  CAudioChannel *best = 0;
  double oldest = 0;
  for (uint32 i = 0; i < channels.size(); ++i) {
    CAudioChannel *channel = channels[i];
    if (channel->IsFree()) return channel;
    if (!best) {
      best = channel;
      oldest = channel->started;
    } else if (channel->started < oldest) {
      best = channel;
      oldest = channel->started;
    }
  }
  if (!best)
    LogProblem(0, "Could not find best (oldest) audio channel.", "Platform/Droid/Audio/AudioStream.cpp", __PRETTY_FUNCTION__, 0x1bc);
  return best;
}

void CAudioStream::ProcessSoundRingBuffer() {
  SCommand next;
  while (commands.Pop(next)) {
    CLoadedSound *sound = next.sound;
    switch (next.command) {
      case COMMAND_PLAY:
        if (sound) {
          CAudioChannel *channel = GetAudioChannel(sound);
          if (channel) channel->Play(sound);
        }
        break;
      case COMMAND_PAUSE:
        if (sound && sound->channel) sound->channel->state = CAudioChannel::PAUSED;
        break;
      case COMMAND_RESUME:
        if (sound && sound->channel && sound->channel->state == CAudioChannel::PAUSED) sound->channel->state = CAudioChannel::PLAYING;
        break;
      case COMMAND_REWIND:
        if (sound && sound->channel) sound->channel->position = 0;
        break;
      case COMMAND_STOP:
        if (sound && sound->channel) sound->channel->Clear();
        break;
      case COMMAND_PAUSE_ALL:
        for (std::vector<CAudioChannel *>::iterator it = channels.begin(); it != channels.end(); ++it) {
          if ((*it)->sound) (*it)->state = CAudioChannel::PAUSED;
        }
        break;
      case COMMAND_RESUME_ALL:
        for (std::vector<CAudioChannel *>::iterator it = channels.begin(); it != channels.end(); ++it) {
          if ((*it)->sound && (*it)->state == CAudioChannel::PAUSED) (*it)->state = CAudioChannel::PLAYING;
        }
        break;
      case COMMAND_UNLOAD:
        if (sound) {
          if (sound->channel) sound->channel->Clear();
          sound->unloaded = true;
        }
        break;
      default:
        NKAssertReporter::Instance().Report("Platform/Droid/Audio/AudioStream.cpp", __PRETTY_FUNCTION__, 0xec,
                                            "Unhandled command: %d for sound '%s'.", next.command, sound ? sound->name.c_str() : "N/A");
    }
  }
}

void CAudioStream::AddCommand(class CLoadedSound *sound, eAudioStreamCommand command) {
  if (!commands.Push(SCommand(sound, command)))
    NKAssertReporter::Instance().Report("Platform/Droid/Audio/AudioStream.cpp", __PRETTY_FUNCTION__, 0xfa,
                                        "Could not add command '%d' for sound '%s'.", command, sound->name.c_str());
}

void CAudioStream::ReadSamples(tAudioRingBuffer &to, uint32 count) {
  std::vector<CAudioChannel *>::iterator it = channels.begin();
  memset(mix, 0, count * sizeof(float));
  for (; it != channels.end(); ++it) {
    CAudioChannel *channel = *it;
    if (channel->state != CAudioChannel::PLAYING) continue;
    if (channel->sound) {
      uint32 at = channel->position / sizeof(float);
      const CWAVData *data = channel->sound->data;
      const float *samples = (const float *)data->data;
      const float volume = channel->sound->volume;
      uint32 left = ((size_t)data->size - channel->position) / sizeof(float);
      if (data->channels == 1) {
        uint32 most = std::min(left, count / 2);
        for (uint32 i = 0; i < most * 2; i += 2) {
          float sample = volume * samples[at++];
          mix[i] += sample;
          mix[i + 1] += sample;
        }
      } else if (data->channels == 2) {
        uint32 most = std::min(left, count);
        uint32 i = 0;
        for (; i < most; ++i) mix[i] += samples[at++] * volume;
      }
      CLoadedSound *sound = channel->sound;
      channel->position = at * sizeof(float);
      if (sound && (size_t)sound->data->size > channel->position) continue;
    }
    channel->Clear();
  }

  uint32 i = 0;
  do {
    float sample = mix[i];
    float level = fabsf(sample);
    if (level > loudest) {
      if (!limiting) limiting = true;
      lastLoud = GetTime();
    }
    if (limiting) {
      sample *= gain;
      if (level > threshold) {
        float part = threshold / level;
        sample = sample * part + sample * ((1 - part) * ratio);
        sample = std::max(-1.f, std::min(1.f, sample));
      }
      if (GetTime() - lastLoud < holdTime) {
        lowestGain = std::min(lowestGain, loudest / level);
        gain = std::max(lowestGain, gain - (float)(timeStep * gainSpeed));
      } else {
        lowestGain = 1;
        gain += gainSpeed * timeStep;
        if (gain >= 1) {
          gain = 1;
          limiting = false;
        }
      }
    }
    if (!to.Push((int16)(sample * 32768))) {
      NKAssertReporter::Instance().Report("Platform/Droid/Audio/AudioStream.cpp", __PRETTY_FUNCTION__, 0x276, "ring buffer full");
      return;
    }
  } while (++i < count);
}
