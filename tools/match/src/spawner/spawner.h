// The game's own bloon spawner ("sandbox"): a screen with a button for every bloon. Class names are in the binary, member names
// are ours.
#pragma once
#include "../ability/button.h"
#include "../ability/bloon_manager.h"
#include "../ability/touch_input.h"
#include "../transition/transitions.h"
#include "base_screen.h"

struct IKeyboardInput {
  IKeyboardInput() : unknown0(false), unknown1(false) {}
  bool unknown0, unknown1;
};
// Shows a real bloon, no smaller than `least` and no larger than `most`.
class CBloonSelectionButton : public CSpriteButton, public IKeyboardInput {
public:
  CBloonSelectionButton(CTouchInput *input, SSpriteInfo *box, const std::string &name, CBloon *b, float x, float y, float least,
                        float most);
  virtual ~CBloonSelectionButton();
  virtual void Draw(bool pass);
  virtual void Update(const float &dt);            // slot 21

  CBloon *bloon;                                   // +0x240
  std::string type;                                // +0x248
};

class CBloonSpawningScreen : public CBloonsBaseScreen, public IButtonDelegate {
public:
  CBloonSpawningScreen(CGameSystemPointers *s);    // 0x5a2824
  virtual ~CBloonSpawningScreen();
  virtual void Init(IScreenData *data);
  virtual void Uninit();
  virtual void Draw();
  virtual void UpdateInput(const float &dt);
  virtual void Update(const float &dt);
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // slot 25
  virtual void Leave();
  virtual void CreateButtons();
  void SetCamo(bool on);                           // 0x5a3364, of new bloons
  void SetRegrow(bool on);                         // 0x5a3434
  bool IsShown(std::string type);                  // 0x5a4260

  static bool camo, regrow;                        // 0xbb9a34, 0xbb9a30

  CBasePositionableObject *background;             // +0x1f8
  CSpriteButton *closeButton;                      // +0x200
  CSpriteButton *regrowButton, *camoButton;        // +0x208
  CSprite *regrowTick, *camoTick;                  // +0x218
  CSprite *camoIcon, *regrowIcon;                  // +0x228
  std::vector<CBloonSelectionButton *> buttons;    // +0x238
};
class CBloonSpawningScreen_Phone : public CBloonSpawningScreen {
public:
  CBloonSpawningScreen_Phone(CGameSystemPointers *s);
  virtual ~CBloonSpawningScreen_Phone();
  virtual void Init(IScreenData *data);
  virtual void Uninit();
  virtual void Show();
  virtual void UpdateInput(const float &dt);
  virtual void Update(const float &dt);
  virtual void Leave();

  TRANS_ID slide;                                  // +0x250, from 0 above the screen to 1
  CBasePositionableObject *root;                   // +0x258
};
class CBloonSpawningScreen_Phone5 : public CBloonSpawningScreen {
public:
  CBloonSpawningScreen_Phone5(CGameSystemPointers *s);
  virtual ~CBloonSpawningScreen_Phone5();
  virtual void Init(IScreenData *data);
  virtual void UpdateInput(const float &dt);
  virtual void CreateButtons();

  float columns[2];                                // +0x250, x of the two
};
