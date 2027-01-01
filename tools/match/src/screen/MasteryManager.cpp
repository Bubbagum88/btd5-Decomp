// MATCH 0x4195a0 __cxx_global_array_dtor
// MATCH 0x4196c4 __cxx_global_array_dtor.23
// MATCH 0x4197e8 __cxx_global_array_dtor.45
// MATCH 0x418c30 _ZN15CMasteryManager15IsLevelCompleteEi
// MATCH 0x418e00 _ZN15CMasteryManager6UpdateEv
// NEAR 0x418eac _ZN15CMasteryManager20ResetLabItemActivityEv
// MATCH 0x41930c _ZN15CMasteryManager8GetMedalEib
// Mastery mode's levels. CMasteryManager is in the binary; the names of the members are ours.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../constants/sound_names.h"
#include "../constants/link_error.h"
#include "../constants/link_names.h"
#include <string>
#include <vector>
#include "track_list.h"
#include "json_wrapper.h"
#define FILE_NAME "$BUILD/JSON_Read.h"  // see BUILD in match.py
#include "json_read.h"

struct SSpriteInfo;
class CTextureManager {
public:
  SSpriteInfo *GetSpriteInfoPtr(const std::string &texture, const std::string &sprite);  // 0x84f148
};
struct STrackProgress {
  char pad0[0x18];
  bool wonImpoppable, wonHard, wonMedium, wonEasy;  // +0x18, names are guesses
  bool wonReverse, wonClassic;                     // +0x1c
};
class CBaseFileIO;
struct NKAssertReporter {
  static NKAssertReporter *Instance();             // 0x7d90b8
  void Report(const char *file, const char *function, int line, const char *message);  // 0x7d9204
};
class CGameProfile {
public:
  const float &GetLabValue(const std::string &name);  // 0x4756a4
};
class CPlayerProfileV1 : public CGameProfile {
public:
  bool HasLabItem(const std::string &id) const;    // 0x4775b4
  void SetLabItem(const std::string &id, bool on);  // 0x4776b0
  STrackProgress *GetTrack(std::string track);     // 0x4a6598
  void SetMasteryLevel(int level);                 // 0x4a8590
  bool Save(CBaseFileIO *files, bool updateTime, bool updateQuests);  // 0x48ab5c
  char pad0[0x4f0];
  unsigned masteryLevel;                           // +0x4f0
};
class CGameSystemPointers {
public:
  void *unknown0;
  CTextureManager *textures;                       // +0x8
  char pad10[0x20];
  CBaseFileIO *files;                              // +0x30
  char pad38[0x148];
  CPlayerProfileV1 *profile;                       // +0x180
  char pad188[0x98];
  CTrackList *tracks;                              // +0x220
};

extern __attribute__((visibility("hidden"))) const std::string kMasteryMedals[6];  // 0xb8e550

class CMasteryManager {
public:
  bool IsLevelComplete(int level);                 // 0x418c30, name is a guess
  bool Update();                                   // 0x418e00, a new level was reached
  void ResetLabItemActivity();                     // 0x418eac
  SSpriteInfo *GetMedal(int level, bool small);    // 0x41930c, name is a guess

  CGameSystemPointers *systems;                    // +0x0
};

bool CMasteryManager::IsLevelComplete(int level) {
  if (level == 0 || (unsigned)level > systems->profile->masteryLevel + 1) return false;
  std::vector<STrack> tracks = systems->tracks->GetTracks();
  int done = 0, medals = 0;
  for (const STrack &track : tracks) {
    STrackProgress *progress = systems->profile->GetTrack(track.id);
    if (!progress) continue;
    if (progress->wonEasy) {
      ++done;
      if (track.difficulty == level - 1 && progress->wonMedium && progress->wonHard && progress->wonImpoppable)
        medals += progress->wonReverse;
    } else if (progress->wonMedium || progress->wonHard || progress->wonImpoppable || progress->wonReverse || progress->wonClassic) {
      ++done;
    }
  }
  static const int kGoals[5] = {17, 13, 14, 9, 3};
  if (done < 56) return false;
  return medals >= kGoals[level - 1];
}

bool CMasteryManager::Update() {
  bool reached = false;
  for (int level = systems->profile->masteryLevel + 1; level <= 5; ++level) {
    if (IsLevelComplete(level)) {
      systems->profile->SetMasteryLevel(level);
      ResetLabItemActivity();
      reached = true;
    }
  }
  if (reached) {
    systems->profile->Save(systems->files, true, true);
    return true;
  }
  return false;
}

// Switches on the lab items that have a level and haven't been switched on yet.
// NEAR: one landing pad is placed differently (1116 against 1120 bytes).
void CMasteryManager::ResetLabItemActivity() {
  try {
    CJSONWrapper json(reinterpret_cast<CFileSystem *>(systems->files));
    json_spirit::mObject shop = json.ReadObject("Assets/JSON/ScreenDefinitions/MainMenu/LabShop.json");
    JSON_PropertyReader reader;
    reader.SetObject(shop);
    json_spirit::mArray items;
    reader.Read(items, "LabItems");
    for (unsigned i = 0; i < items.size();) {
      reader.SetArray(items);
      json_spirit::mObject object;
      reader.ReadElement(object, i++);
      reader.SetObject(object);
      std::string type;
      reader.Read(type, "Type");
      if (systems->profile->GetLabValue(type) > 0 && !systems->profile->HasLabItem(type))
        systems->profile->SetLabItem(type, true);
    }
  } catch (const std::exception &e) {
    NKAssertReporter::Instance()->Report("Game/Managers/MasteryManager.cpp", "void CMasteryManager::ResetLabItemActivity()", 0xb3,
                                         e.what());
  }
}

SSpriteInfo *CMasteryManager::GetMedal(int level, bool small) {
  if ((unsigned)level > 5 || (level == 0 && small)) return 0;
  std::string name = kMasteryMedals[level];
  return systems->textures->GetSpriteInfoPtr("shared_sheet", name.c_str());
}
