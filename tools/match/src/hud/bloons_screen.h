// Base of the screens of this game. CBloonsBaseScreen is in the binary, member names are ours.
#pragma once
#include <boost/shared_ptr.hpp>
#include "base_screen.h"

class CFont;
class CGameSystemPointers;
class CBloonsBaseScreen : public CBaseScreen {
public:
  CBloonsBaseScreen(const std::string &name, CGameSystemPointers *s) : CBaseScreen(name), systems(s) {}
  virtual ~CBloonsBaseScreen() {}                  // 0x59b28c
  virtual void Init(IScreenData *data);            // 0x598900
  virtual void Uninit();                           // 0x598a94
  virtual void Draw();                             // 0x59b320

  CGameSystemPointers *systems;                    // +0x158
  std::vector<void *> unknown160;
  boost::shared_ptr<CFont> font;                   // +0x178
};

// Makes a screen by its name. The kind of device picks the one that a `$` stands for.
CBaseScreen *CreateScreen(const std::string &name, int device, CGameSystemPointers *systems);  // 0x59bfd8
