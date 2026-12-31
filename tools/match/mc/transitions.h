// The sound that loops under a battle, such as rain. Names are ours, except CTransitions.
#pragma once
#include <vector>

class CTransitions {
public:
  void Start(int effect, bool loops, bool unknown3, float a, float b, bool unknown4, bool unknown5, float speed);  // 0xc9590c
  void Stop(int effect);                           // 0xc9521c
  void DeleteTransition(int effect);               // 0xc95a84
  void Pause(int effect);                          // 0xc951c8
  void Resume(int effect);                         // 0xc95120
  bool Has(const int &effect, bool unknown) const;  // 0xc94ff0

  enum State { kPaused = 0, kPlaying = 1, kStopped = 2, kFinished = 3 };
  struct Track {
    char pad0[0x1c];
    int state;                                     // +0x1c
  };
  struct Effect {
    bool HasCurrent() const { return current >= 0 && current < (int)tracks.size(); }
    char pad0[0x28];
    std::vector<Track *> tracks;                   // +0x28
    int current;                                   // +0x40
  };
  bool IsPlaying(int effect) const {
    if (!Has(effect, false)) return false;
    const Effect *e = effects[effect];
    return e->HasCurrent() && e->tracks[e->current]->state == kPlaying;
  }
  bool IsStopped(int effect) const {
    if (!Has(effect, false)) return false;
    const Effect *e = effects[effect];
    return !e->HasCurrent() || e->tracks[e->current]->state == kStopped || e->tracks[e->current]->state == kFinished;
  }
  char pad0[0x10];
  std::vector<Effect *> effects;                   // +0x10
};
