// Screens. Class names, StartUsingAsset, Init and Lerp are in the binary, the other names are ours.
#pragma once
#include <boost/shared_ptr.hpp>
#include <list>
#include <sstream>
#include <string>
#include <vector>
#include "../ability/bloon.h"

class CScreen {
public:
  static CScreen *Instance();                      // 0x7a4e2c
  int width, height;                               // in game units, 480 x 320 at first
  char pad8[0x40 - 0x8];
  int device;                                      // +0x40
};
namespace Math {
float Lerp(const float &from, const float &to, const float &part);  // 0x821f4c
}
float GetSideMargin();                             // 0x4574dc, of the hud on a wide screen, not traced
struct IScreenData {
  virtual ~IScreenData() {}
};
class CAssetBag {
public:
  enum eAssetType { TEXTURE };                     // the values aren't traced
};
enum EScreenFlags { STOPS_UPDATE = 2, STOPS_DRAW = 4, STOPS_INPUT = 8 };  // what doesn't reach the screens below

class CBaseScreen {
public:
  enum EState { NEW, OPENING, ACTIVE, TO_CLOSE, CLOSED, CLOSING, REMOVED };

  CBaseScreen(const std::string &name);            // 0x75d160
  virtual ~CBaseScreen();                          // 0x75d254
  virtual void LoadAssets() {}
  virtual void Init(IScreenData *data);            // 0x75d404
  virtual void Uninit();                           // 0x75d628
  virtual void Show();                             // 0x75d64c
  virtual void Close();                            // 0x75d658
  virtual void OnPause();                          // 0x75d664
  virtual void OnResume();                         // 0x75d6a4
  virtual void OnResize();                         // 0x75d6e4
  virtual void OnBack();                           // 0x75d724
  virtual void OnRefresh();                        // 0x75d778
  virtual void OnCovered(CBaseScreen *other, bool hide) {}  // a guess
  virtual void screen13() {}
  virtual void screen14() {}
  virtual void UpdateOpening(const float &dt);     // 0x75e19c
  virtual void UpdateClosing(const float &dt);     // 0x75e234
  virtual void Update(const float &dt);            // 0x75e25c
  virtual void UpdateInput(const float &dt) {}
  virtual void Draw() {}
  virtual void DrawLast() {}
  virtual bool IsLoaded();                         // 0x75ecb4
  virtual void Adopt(CBaseScreen *child);          // 0x75ded4
  virtual void Remove(CBaseScreen *child);         // 0x75ea10
  virtual void Print(int depth, std::stringstream &out);  // 0x75ecc4

  void Close(CBaseScreen *screen);                 // 0x75d8e8, with the ones below it
  void StartUsingAsset(const CAssetBag::eAssetType &type, const std::string &name);  // 0x75ec48
  bool IsClosed() const { return state == CLOSED || state == REMOVED; }

  CTextureManager *textures;                       // +0x8
  void *unknown10;
  CTouchInput *touch;                              // +0x18
  void *unknown20;
  class CFontManager *fonts;                       // +0x28
  class CFileSystem *files;                        // +0x30
  void *unknown38, *unknown40, *unknown48;
  CTransitions *transitions;                       // +0x50
  char pad58[0xf0 - 0x58];
  void *unknownf0;                                 // +0xf0
  char padf8[0x110 - 0xf8];
  unsigned flags;                                  // +0x110, EScreenFlags
  std::string name;                                // +0x118
  CBaseScreen *parent;                             // +0x130
  EState state;                                    // +0x138
  char pad13c[0x1c];
};
class CBloonsBaseScreen : public CBaseScreen {
public:
  CBloonsBaseScreen(const std::string &name, CGameSystemPointers *s) : CBaseScreen(name), systems(s) {}
  virtual ~CBloonsBaseScreen() {}
  virtual void Uninit();                           // 0x598a94

  CGameSystemPointers *systems;                    // +0x158
  std::vector<void *> unknown160;
  boost::shared_ptr<void> unknown178;
};
