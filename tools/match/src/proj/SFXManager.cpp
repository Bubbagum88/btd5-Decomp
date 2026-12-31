// C_GameSFXManager: the game's sound effects, loaded in three lists (global, menu and battle) from Assets/JSON/Audio and
// played by their place in the list. The class and the file name (SFXManager.cpp) are in the binary, the other names are ours.
// MATCH 0x432adc _GLOBAL__sub_I_SFXManager.cpp
// MATCH 0x433664 _ZN16C_GameSFXManager8InstanceEv
// MATCH 0x4336a0 _ZN16C_GameSFXManager5SetupEP19CGameSystemPointers
// MATCH 0x4336c4 _ZN16C_GameSFXManager5SetOnEb
// MATCH 0x433794 _ZN16C_GameSFXManager10PlayEffectEi
// MATCH 0x4337fc _ZN16C_GameSFXManager4PlayEi
// MATCH 0x4339fc _ZN16C_GameSFXManager8SetGroupEib
// NEAR  0x434104 _ZN16C_GameSFXManager10MapEffectsEv
// Not exact: two registers are swapped.
// MATCH 0x4342a4 _ZN16C_GameSFXManager4FindENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x4338f8 _ZNSt6__ndk16vectorI11SSoundGroupNS_9allocatorIS1_EEE5eraseENS_11__wrap_iterIPKS1_EE
// MATCH 0x4340d0 _ZN11SSoundGroupD2Ev
// MATCH 0x4343bc _ZNSt6__ndk16vectorI11SSoundGroupNS_9allocatorIS1_EEE21__push_back_slow_pathIRKS1_EEvOT_
// MATCH 0x434694 _ZNSt6__ndk114__split_bufferI11SSoundGroupRNS_9allocatorIS1_EEED2Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../constants/sound_names.h"
#include "../screen/json_reader.h"
#include <cstdlib>
#include <stdint.h>
#include <vector>
#include "assert_reporter.h"

typedef int int32;
typedef uint32_t uint32;
typedef float f32;
class CBaseFileIO;

class CSoundManager {
public:
  struct s_Sound {
    uint32 id;
    uint32 unknown4;
  };

  virtual ~CSoundManager();
  virtual void Update();
  virtual bool Load();
  virtual void Unload();
  virtual s_Sound *LoadSound(const std::string &name, const std::string &path);
  virtual bool UnloadSound(const std::string &name);
  virtual bool UnloadSound(s_Sound *sound);
  virtual void Play(uint32 id);
  virtual void Stop(uint32 id);
};

struct SFrameTime {
  float step;
  double total;  // +0x8
};
extern SFrameTime gFrameTime;  // 0xbd88a0

class CJSONWrapper {
public:
  CJSONWrapper(CBaseFileIO *files);                              // 0x7b1bd0
  ~CJSONWrapper();                                               // 0x7b1bdc
  json_spirit::mObject ReadObject(std::string name, bool saved);  // 0x7b2bb0

  CBaseFileIO *files;
  bool unknown8;
};

struct SProfile {
  char unknown0[0x2a6];
  bool soundOn;  // +0x2a6
};

class CGameSystemPointers {
public:
  char unknown0[0x20];
  void *unknown20;
  char unknown28[8];
  CBaseFileIO *files;     // +0x30
  char unknown38[8];
  CSoundManager *sounds;  // +0x40
  char unknown48[0x138];
  SProfile *profile;      // +0x180
};

struct SSoundGroup {
  std::vector<CSoundManager::s_Sound *> sounds;
  std::string name;
  float interval;     // +0x30, the shortest time between two plays
  double lastPlayed;  // +0x38
  bool persistent;    // +0x40, kept when the lists are changed
};

class C_GameSFXManager {
public:
  C_GameSFXManager() : isOn(false), sounds(0), unknown18(0), loaded(false) {}

  static C_GameSFXManager *Instance();
  static void PlayEffect(int effect);
  void Setup(CGameSystemPointers *systems);
  void SetOn(bool on);
  void Play(int32 sound);
  void SetGroup(int group, bool unloadOthers);
  void MapEffects();
  // A sound has the name of its file.
  CSoundManager::s_Sound *Load(std::string name) { return sounds->LoadSound(name, name); }
  int Find(std::string name);

  static C_GameSFXManager *instance;

  bool isOn;
  CGameSystemPointers *systems;  // +0x8
  CSoundManager *sounds;         // +0x10
  void *unknown18;
  std::vector<SSoundGroup> groups;  // +0x20
  bool loaded;                      // +0x38
  int effects[31];                  // +0x3c, the place of each of the game's effects, or -1
};

C_GameSFXManager *C_GameSFXManager::instance;

C_GameSFXManager *C_GameSFXManager::Instance() {
  if (!instance) instance = new C_GameSFXManager;
  return instance;
}

void C_GameSFXManager::Setup(CGameSystemPointers *systems) {
  this->systems = systems;
  sounds = systems->sounds;
  unknown18 = systems->unknown20;
  isOn = systems->profile->soundOn;
}

void C_GameSFXManager::SetOn(bool on) {
  isOn = on;
  systems->profile->soundOn = on;
  if (!isOn) {
    for (unsigned i = 0; i < groups.size(); ++i)
      for (unsigned j = 0; j < groups[i].sounds.size(); ++j)
        if (groups[i].sounds[j]) sounds->Stop(groups[i].sounds[j]->id);
  }
}

void C_GameSFXManager::PlayEffect(int effect) {
  if (effect != -1) Instance()->Play(Instance()->effects[effect]);
}

void C_GameSFXManager::Play(int32 sound) {
  if (sound >= 0 && isOn && static_cast<unsigned>(sound) < groups.size()) {
    SSoundGroup &group = groups[sound];
    if (!(gFrameTime.total - group.lastPlayed < group.interval)) {
      CSoundManager::s_Sound *effect = group.sounds[rand() % group.sounds.size()];
      if (effect) {
        sounds->Play(effect->unknown4);
        group.lastPlayed = gFrameTime.total;
      } else {
        NKAssertReporter::Instance().Report("Game/Managers/SFXManager.cpp", __PRETTY_FUNCTION__, 0x5f,
                                            "Playing SFX that should exist");
      }
    }
  }
}

void C_GameSFXManager::SetGroup(int group, bool unloadOthers) {
  if (unloadOthers) {
    for (std::vector<SSoundGroup>::iterator it = groups.begin(); it != groups.end();) {
      if (!it->persistent) {
        for (size_t i = 0; i < it->sounds.size(); ++i) sounds->UnloadSound(it->sounds[i]);
        it->sounds.clear();
        it = groups.erase(it);
      } else {
        ++it;
      }
    }
  }

  std::string file = "Assets/JSON/Audio/";
  bool persistent = false;
  switch (group) {
    case 1:
      file += "menu_sfx.json";
      break;
    case 2:
      file += "game_sfx.json";
      break;
    case 0:
      file += "global.json";
      persistent = true;
      break;
  }

  CJSONWrapper wrapper(systems->files);
  json_spirit::mObject data = wrapper.ReadObject(file, false);
  JSON_PropertyReader reader;
  reader.SetObject(data);
  json_spirit::mArray all;
  reader.Read(all, "SFX");
  for (size_t i = 0; i < all.size(); ++i) {
    reader.SetArray(all);
    json_spirit::mArray entry;
    reader.ReadElement(entry, i);
    reader.SetArray(entry);
    SSoundGroup added;
    reader.ReadElement(added.name, 0);
    reader.ReadElement(added.interval, 1);
    added.lastPlayed = 0;
    json_spirit::mArray names;
    reader.ReadElement(names, 2);
    reader.SetArray(names);
    for (size_t j = 0; j < names.size(); ++j) {
      std::string name;
      reader.ReadElement(name, j);
      CSoundManager::s_Sound *sound = Load(name);
      added.sounds.push_back(sound);
    }
    added.persistent = persistent;
    groups.push_back(added);
  }
  loaded = true;
  MapEffects();
}

void C_GameSFXManager::MapEffects() {
  for (int i = 0; i < 31; ++i) effects[i] = Find(kSoundNames[i]);
}

int C_GameSFXManager::Find(std::string name) {
  for (size_t i = 0; i < groups.size(); ++i)
    if (groups[i].name == name) return i;
  return -1;
}
