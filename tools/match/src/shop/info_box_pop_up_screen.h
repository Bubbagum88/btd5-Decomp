// CInfoBoxPopUp: the pop-up with a title, a text, icons and a button.
#pragma once
#include "../coop/popup.h"
#include "../hud/info_box_pop_up.h"
#include "../hud/sprite_button.h"

class CInfoBoxPopUp : public CPopupScreenBase {
public:
  CInfoBoxPopUp(CGameSystemPointers *systems);
  virtual ~CInfoBoxPopUp();                         // 0x67494c
  void CloseAndReset();                            // name is a guess
  virtual void Draw();
  virtual void LoadAssets();
  virtual void Init(IScreenData *data);
  virtual void UpdateInput(const float &dt);
  virtual void Update(const float &dt);
  virtual void Show();
  virtual void Uninit();
  virtual void OnBack();
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);
  virtual void OnChildScreen(const std::string &name, bool opens);

protected:
  CSpriteButton *button;                           // +0x400
  void *unknown408;
  void *unknown410;
};
