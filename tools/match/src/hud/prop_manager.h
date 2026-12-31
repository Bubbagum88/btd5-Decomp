// The moving pictures of a map. CPropManager, tRoundAnimationTimeVec and the names of Load..., Extract... are in the
// binary, other names are ours.
#pragma once
#include <map>
#include <string>
#include <vector>
#include "events.h"
#include "sprite.h"
#include "systems.h"

class CPropManager : public CObserver<CRoundEndedEvent>,
                     public CObserver<CRoundSetEvent>,
                     public CObserver<CRoundStartedEvent>,
                     public CObserver<CTowerRemovedEvent> {
public:
  struct SRoundAnimationTime {
    SRoundAnimationTime(float f, float t) : from(f), to(t) {}
    float from, to;
  };
  typedef std::vector<SRoundAnimationTime> tRoundAnimationTimeVec;
  // Which part of the screen is drawn at a time.
  struct SScissorStep {
    SScissorStep(float t, const Vec2 &x) : time(t), range(x) {}
    float time;
    Vec2 range;                // left and right, from the middle of the screen
  };

  CPropManager();                                  // 0x55db44
  virtual ~CPropManager();                         // 0x55db98
  virtual void On(CRoundEndedEvent *event, bool *stop);        // 0x55e230
  virtual void On(CRoundSetEvent *event, bool *stop);          // 0x55e2ac
  virtual void On(CRoundStartedEvent *event, bool *stop);      // 0x55e32c
  virtual void On(CTowerRemovedEvent *event, bool *stop);      // 0x55f56c

  void Draw(unsigned layers);                      // 0x55dd70
  bool Load(const std::string &map, const Vec2 &offset);  // 0x55e41c
  void Update(const float &dt);                    // 0x55efe4
  void SetIcon(std::string file, unsigned long tower);  // 0x55f17c
  void Start(std::string file);             // 0x55f378
  void Restart(CCompoundSprite *part);             // 0x55f3f4
  void Hide(std::string file);              // 0x55f484
  void StopAt(float time);                         // 0x55f4e8

  CGameSystemPointers *systems;                    // +0x40

private:
  const bool LoadMap(const std::string &map, const Vec2 &offset);  // 0x55e62c
  void ExtractPropInfo();                          // 0x55ea30
  void ExtractAnimationSteps(const std::string &name, tRoundAnimationTimeVec &steps);  // 0x55ec14
  void ExtractScissorAnimation();                  // 0x55edb0
  void SetScissor();                               // 0x55dfdc
  CCompoundSprite *Find(std::string file);         // 0x55f014
  void SetTime(std::string file, float time) {
    CCompoundSprite *part = Find(file);
    if (part) part->timeline->SetTime(time, false);
  }

  CCompoundSprite *sprite;                         // +0x48
  std::map<CSprite *, unsigned> layers;            // +0x50
  tRoundAnimationTimeVec ends;                     // +0x68, by round
  tRoundAnimationTimeVec starts;                   // +0x80
  std::vector<SScissorStep> scissor;               // +0x98
  bool betweenRounds;                              // +0xb0
};
