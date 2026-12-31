// Sounds on Android.
#pragma once
#include "audio_stream.h"
#include "sound_context.h"

class DroidSoundManager : public CSoundManager {
public:
  explicit DroidSoundManager(CBaseFileIO *files);                                       // 0x78bce8
  virtual ~DroidSoundManager();                                                         // 0x78bd74
  virtual void Update();                                                                // 0x78c654
  virtual bool Load();                                                                  // 0x78be70
  virtual void Unload();                                                                // 0x78c46c
  virtual CSoundManager::s_Sound *LoadSound(const std::string &name, const std::string &path);  // 0x78c898
  virtual bool UnloadSound(const std::string &name);
  virtual bool UnloadSound(CSoundManager::s_Sound *sound);
  virtual void Play(uint32 id);                                                         // 0x78d514
  virtual void Stop(uint32 id);                                                         // 0x78d704
  virtual void Rewind(uint32 id);                                                       // 0x78d764
  virtual bool IsPlaying(uint32 id);                                                    // 0x78d7c4
  virtual void SetVolume(uint32 id, f32 volume);                                        // 0x78d854
  virtual void PauseAll();                                                              // 0x78d824
  virtual void ResumeAll();                                                             // 0x78d83c
  virtual void Wake();                                                             // 0x78c880
  virtual void Sleep();                                                             // 0x78c884

private:
  static const uint32 SAMPLES = 0x200;
  static const uint32 SAMPLE_RATE = SL_SAMPLINGRATE_22_05;

  bool CreateEngine();                                                                  // 0x78bf38
  CAudioPlayer *CreateBufferQueueAudioPlayer();                                         // 0x78c0dc
  void WakeMasterAudioPlayer();                                                         // 0x78c35c
  void DestroyAudioPlayer(CAudioPlayer *player);
  static void OnBufferQueue(SLAndroidSimpleBufferQueueItf queue, void *context);        // 0x78c6d0
  void BufferQueueCallback(SLAndroidSimpleBufferQueueItf queue, CCallbackContext *context);  // 0x78c6dc
  void DeleteOpaque(CSoundManager::s_Sound *sound);                                     // 0x78cf9c
  CLoadedSound *Find(uint32 id) {
    std::map<uint32, CLoadedSound *>::iterator it = byId.find(id);
    return it == byId.end() ? 0 : it->second;
  }

  uint32 lastId;                              // +0x70
  CAudioPlayer *m_pMasterBqAudioPlayer;       // +0x78
  tAudioRingBuffer samples;                   // +0x80
  int16 *buffer;                              // +0x20090
  CAudioStream *stream;                       // +0x20098
  bool stopped;                               // +0x200a0
  std::map<std::string, CLoadedSound *> byName;  // +0x200a8
  std::vector<CLoadedSound *> unloading;      // +0x200c0
  std::map<uint32, CLoadedSound *> byId;      // +0x200d8
  SLObjectItf engineObject;                   // +0x200f0
  SLEngineItf engine;                         // +0x200f8
  SLObjectItf outputMix;                      // +0x20100
};
