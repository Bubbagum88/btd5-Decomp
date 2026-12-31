// Music and sounds. CMusicManager, DroidMusicManager and its SMusicNode, MediaPlayerMethodMode, LoadFile,
// SetVolume and CallMediaPlayerMethod, CSoundManager and its s_Sound, and CLoadedSound are in the binary,
// the other names are ours.
#pragma once
#include <list>
#include <map>
#include <stdint.h>
#include <string>
#include <vector>
#include "file_io.h"

typedef uint32_t uint32;
typedef float f32;

class CMusicManager {
public:
  explicit CMusicManager(CBaseFileIO *files);  // 0x7dd494
  virtual ~CMusicManager();                    // 0x7dd4b4
  virtual void Load() = 0;
  virtual void Unload() = 0;
  virtual void Update() {}                     // 0x786cbc
  virtual void LoadFile(const std::string &name, const std::string &path) = 0;
  virtual void UnloadFile(const std::string &name) = 0;
  virtual void Play(const std::string &name, bool loop) = 0;
  virtual void Pause(const std::string &name) = 0;
  virtual void Stop(const std::string &name) = 0;
  virtual void SetVolume(f32 volume) = 0;
  virtual bool Unknown11() = 0;
  virtual void PauseAll() = 0;
  virtual void ResumeAll() = 0;

protected:
  std::list<void *> unknown8;  // what it holds isn't known, nothing is ever added
  CBaseFileIO *files;          // +0x20
  bool playing;                // +0x28
};
CMusicManager *CreateMusicManager(CBaseFileIO *files);  // 0x786020

class CAudioChannel;
class CWAVData;

// A sound that is loaded. Android only.
class CLoadedSound {
public:
  CLoadedSound();           // 0x7d1d48
  virtual ~CLoadedSound();  // 0x7d1d7c

  std::string path;        // +0x8
  std::string name;        // +0x20
  uint32 id;               // +0x38, set when the manager adds it
  CWAVData *data;          // +0x40
  float volume;            // +0x48
  CAudioChannel *channel;  // +0x50, that plays it
  bool unloaded;           // +0x58, no longer used by the audio thread
};

class CSoundManager {
public:
  struct s_Sound {
    uint32 id;
    uint32 unknown4;
    void *opaque;  // +0x8, the sound of the platform
  };

  explicit CSoundManager(CBaseFileIO *files);  // 0x832ff4
  virtual ~CSoundManager();                    // 0x833028
  virtual void Update();                       // 0x8330c0
  virtual bool Load() = 0;
  virtual void Unload() = 0;
  virtual s_Sound *LoadSound(const std::string &name, const std::string &path) = 0;
  virtual bool UnloadSound(const std::string &name) = 0;
  virtual bool UnloadSound(s_Sound *sound) = 0;
  virtual void Play(uint32 id) = 0;
  virtual void Stop(uint32 id) = 0;
  virtual void Rewind(uint32 id) = 0;
  virtual bool IsPlaying(uint32 id) = 0;
  virtual void SetVolume(uint32 id, f32 volume) = 0;
  virtual void PauseAll() = 0;
  virtual void ResumeAll() = 0;
  virtual void Wake() = 0;
  virtual void Sleep() = 0;
  virtual void ForgetPlayed() { played.clear(); }  // 0x78d8a4

protected:
  std::map<std::string, s_Sound *> sounds;  // +0x8
  std::list<void *> unknown20;
  CBaseFileIO *files;                       // +0x38
  std::vector<uint32> unknown40;
  std::vector<uint32> played;               // +0x58, sounds that were started since the last ForgetPlayed
};
