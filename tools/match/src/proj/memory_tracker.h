// How much memory textures and sounds take. CMemoryTracker, CMemoryTrackerTTY and the interfaces are in the binary, member names are ours.
#pragma once
#include <vector>
#include "math_helper.h"
#include "texture_loader.h"

enum eAudioEvent { AUDIO_LOADED, AUDIO_UNLOADED };

class IAudioListener {
public:
  virtual ~IAudioListener() {}
  virtual void SoundEvent(eAudioEvent event, unsigned bytes) = 0;
  virtual void MusicEvent(eAudioEvent event, unsigned bytes) = 0;
};

// A size, and the same split up for a text.
struct SMemory {
  SMemory() : bytes(0), megabytes(0), kilobytes(0), rest(0) {}
  void Split() {
    float mb = bytes / (1024.0f * 1024.0f);
    float kb = Mod(bytes / 1024.0f, 1024.0f);
    float b = Mod(bytes, 1024.0f);
    megabytes = mb;
    kilobytes = kb;
    rest = b;
  }
  unsigned bytes, megabytes, kilobytes, rest;
};

struct SMemoryUse {
  SMemory ram, textures, sounds, music;
};

class IMemoryTrackerListener {
public:
  virtual ~IMemoryTrackerListener() {}
  virtual void Report(const SMemoryUse &use) = 0;
};

class CMemoryTracker : public ITextureLoaderListener, public IAudioListener {
public:
  CMemoryTracker();                                                        // 0x7da7c4
  virtual ~CMemoryTracker();                                               // 0x7da7f4
  virtual void TextureEvent(eTextureLoaderEvent event, CTexture *texture);  // 0x7da90c
  void AddListener(IMemoryTrackerListener *listener);                      // 0x7da9c8
  virtual void SoundEvent(eAudioEvent event, unsigned bytes);              // 0x7daad8
  virtual void MusicEvent(eAudioEvent event, unsigned bytes);              // 0x7dac40

private:
  std::vector<CTexture *> unknown10;
  std::vector<IMemoryTrackerListener *> listeners;                         // +0x28
  SMemoryUse use;                                                          // +0x40
  float unknown80;
};

// Prints it.
class CMemoryTrackerTTY : public IMemoryTrackerListener {
public:
  CMemoryTrackerTTY();                                                     // 0x7db02c
  virtual ~CMemoryTrackerTTY();                                            // 0x7db03c
  virtual void Report(const SMemoryUse &use);                              // 0x7db050
};
