// MATCH 0x418c30 _ZN15CMasteryManager15IsLevelCompleteEi
// MATCH 0x418e00 _ZN15CMasteryManager6UpdateEv
// MATCH 0x41930c _ZN15CMasteryManager8GetMedalEib
// Mastery mode's levels. CMasteryManager is in the binary; the names of the members are ours.
#include <string>
#include <vector>
#include "track_list.h"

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
class CPlayerProfileV1 {
public:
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

SSpriteInfo *CMasteryManager::GetMedal(int level, bool small) {
  if ((unsigned)level > 5 || (level == 0 && small)) return 0;
  std::string name = kMasteryMedals[level];
  return systems->textures->GetSpriteInfoPtr("shared_sheet", name.c_str());
}
