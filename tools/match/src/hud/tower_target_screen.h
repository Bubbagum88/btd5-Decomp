// The player picks the tower that an ability is for. CTowerTargetScreen and STowerTargetScreenData are in the binary, member
// names are ours.
#pragma once
#include "bloons_screen.h"
#include "events.h"
#include "systems.h"
class CTextObject;

struct STowerTargetScreenData : public IScreenData {
  CBaseTower *tower;                               // +0x8
  COverclockTowerTask *task;                       // +0x10
};

class CTowerTargetScreen : public CBloonsBaseScreen, public CObserver<CRoundEndedEvent>, public CObserver<CLostGameEvent> {
public:
  CTowerTargetScreen(CGameSystemPointers *systems);  // 0x5f36c0
  virtual ~CTowerTargetScreen() {}                 // 0x5f40e8
  virtual void Init(IScreenData *data);            // 0x5f3790
  virtual void Uninit();                           // 0x5f3b6c
  virtual void OnPause();                          // 0x5f4010
  virtual void Update(const float &dt);            // 0x5f3ff8
  virtual void UpdateInput(const float &dt);       // 0x5f3e8c
  virtual void Draw();                             // 0x5f3d2c
  virtual void On(CRoundEndedEvent *event, bool *stop);  // 0x5f4034
  virtual void On(CLostGameEvent *event, bool *stop);    // 0x5f40a8

  void GetTowers(Vec2 at, float radius, std::vector<CBaseTower *> &out);  // 0x5f3b98, without aircraft

private:
  void Cancel() {
    CBaseScreen::Close(this);
    input->Reset();
  }

  CBaseTower *tower;                               // +0x1a8, whose ability it is
  CBaseTower *target;                              // +0x1b0
  COverclockTowerTask *task;                       // +0x1b8
  float textX;                                     // +0x1c0
  CTextObject *text;                               // +0x1c8
  int done;                                        // +0x1d0
};
