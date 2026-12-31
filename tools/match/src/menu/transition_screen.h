// The loading screen between two screens. CTransitionScreen, STransitionScreenData and ITransitionLoader are in the binary,
// member names are ours.
#pragma once
#include "../hud/bloons_screen.h"
#include "../hud/screen.h"

class CCompoundSprite;
class CSpinner;
class CSprite;

// What has to be done before the next screen shows.
class ITransitionLoader {
public:
  virtual ~ITransitionLoader() {}
  virtual bool HasLoaded() = 0;
  virtual bool IsReady() { return true; }
  virtual void Update(const float &dt) {}
  virtual void Delete() {}
  virtual void OnTransitionDone() = 0;
};
struct STransitionScreenData : public IScreenData {
  STransitionScreenData()
      : screen(0), data(0), z(6.0f), loader(0), unknown2c(false), maxTime(-1.0f), closesOthers(true), flags(0) {}
  CBaseScreen *screen;                             // +0x8, the one to show
  IScreenData *data;                               // +0x10, for it
  float z;                                         // +0x18
  ITransitionLoader *loader;                       // +0x20
  int unknown28;
  bool unknown2c;
  float maxTime;                                   // +0x30, seconds to wait for the loader, no limit if it isn't positive
  bool closesOthers;                               // +0x34
  int flags;                                       // +0x38, EScreenFlags for the new screen
};
class CTransitionScreen : public CBloonsBaseScreen {
public:
  CTransitionScreen(CGameSystemPointers *systems);  // 0x6f65bc
  virtual void Init(IScreenData *data);            // 0x6f67fc
  virtual void Uninit();                           // 0x6f6e9c
  virtual void Show();                             // 0x6f6e70
  virtual void Update(const float &dt);            // 0x6f6b28
  virtual void Draw();                             // 0x6f67e0

private:
  enum EState { COVERS, STARTS_LOOP, WAITS, LOADS, SHOWS_NEXT, UNCOVERS };
  bool AddScreen();                                // 0x6f6ddc, needs two calls

  bool IsLoading() const {
    return data.loader && !data.loader->HasLoaded() && !(data.maxTime > 0 && time > data.maxTime);
  }

  CCompoundSprite *picture;                        // +0x188
  CSpinner *spinner;                               // +0x190
  CSprite *background;                             // +0x198, part 21 of the picture
  int state;                                       // +0x1a0, EState
  float time;                                      // +0x1a4
  STransitionScreenData data;                      // +0x1a8
  bool hasClosedOthers;                            // +0x1e8
};
static_assert(sizeof(CTransitionScreen) == 0x1f0, "layout");
