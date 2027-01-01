// What every screen is. Class names and Init are in the binary, other names are ours.
#pragma once
#include <boost/shared_ptr.hpp>
#include <string>
#include <vector>
#include "bloon.h"
#include "event_base.h"

struct IScreenData {
  virtual ~IScreenData() {}
};
// How the screens change.
struct ScreenChange {
  ScreenChange(int k) : kind(k) {}
  int kind;
  float unknown4;
};
class CAssetBag {
public:
  enum eAssetType { kSheet = 0, kFont = 1 };  // names guessed
};
class CBaseScreen {
public:
  void StartUsingAsset(const CAssetBag::eAssetType &type, const std::string &name);  // 0xb72530
  CBaseScreen(const std::string &name);            // 0xb707dc
  virtual ~CBaseScreen();                          // 0xb70978
  virtual void vf2();
  virtual void Init(IScreenData *data);      // 0xb70b64
  virtual void Uninit();                           // 0xb70dec
  virtual void OnOpened();                         // 0xb70e1c
  virtual void vf6();
  virtual void vf7();                              // 0xb70e34
  virtual void vf8();
  virtual void vf9();
  virtual void vf10();                             // 0xb70ef4
  virtual void vf11();
  virtual void vf12();
  virtual void vf13();
  virtual void vf14();
  virtual void vf15();
  virtual void vf16();
  virtual void Update(const float &dt);            // 0xb7187c
  virtual void Input(const float &dt);             // 0x669f80
  virtual void Draw();                             // 0xa4c7a0
  virtual void vf20();
  virtual void vf21();
  virtual void vf22();
  virtual void vf23();
  virtual void vf24();
  CBaseScreen *Find(const std::string &name);      // 0xb70f98
  CBaseScreen *FindBelow(const std::string &name);  // 0xb721f0, a guess: also what its screens opened
  void Close(CBaseScreen *screen);                 // 0xb710b4
  void Open(CBaseScreen *screen, IScreenData *data, const ScreenChange &change, float time);  // 0xb71388

  enum { kOpen = 2 };
  class CTextureManager *textures;                 // +0x8
  char pad10[8];
  class CTouchInput *touch;                        // +0x18
  char pad20[8];
  class CFontManager *fonts;                       // +0x28
  char pad30[8];
  class CScreenManager *screens;                   // +0x38
  char pad40[0x10];
  class CTransitions *transitions;                 // +0x50
  char pad58[8];
  class CUserService *user;                        // +0x60
  char pad68[0x50];
  class CLoc *texts;                               // +0xb8
  char padc0[8];
  CEventManager *events;                           // +0xc8
  char padd0[0x40];
  unsigned flags;                                  // +0x110
  char pad114[0x24];
  int state;                                       // +0x138
  char pad13c[0x1c];
};
class CBloonsBaseScreen : public CBaseScreen {
public:
  CBloonsBaseScreen(const std::string &name, BattleSystems *s) : CBaseScreen(name), systems(s) {}
  virtual ~CBloonsBaseScreen() {}                  // 0xa4c620
  virtual void Init(IScreenData *data);
  virtual void Uninit();
  void UpdatePing(CEventManager *m, const float &dt);  // 0xa4c45c, empty in this build; a guess
  double GetPing() const;                          // 0xa4c460, the mean of the last ones, to the other player and back
  BattleSystems *systems;                          // +0x158
  std::vector<double> pings;                       // +0x160
  boost::shared_ptr<void> font;                    // +0x178
};
class CScreenManager : public CBaseScreen {};
CBaseScreen *CreateScreen(const std::string &name, int device, BattleSystems *systems);  // 0xa4cb2c
