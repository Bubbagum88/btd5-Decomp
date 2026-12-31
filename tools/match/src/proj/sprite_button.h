// The kinds of buttons. Class names are in the binary, the rest is ours.
#pragma once
#include "button.h"
#include "coloured_object.h"
#include "sprite.h"

class CSpriteButton : public CBaseButton, public CSprite {
public:
  CSpriteButton(CInput *input, const std::string &name, Vec2 at, SSpriteInfo *info, bool scales);  // 0x8371f8
};

class CCompoundSpriteButton : public CBaseButton, public CCompoundSprite {
public:
  CCompoundSpriteButton(CInput *input, const std::string &name, Vec2 at, SCompoundSprite *def, bool scales);  // 0x764858
  virtual ~CCompoundSpriteButton();                // 0x7648f8
  virtual void UpdateTouches(const float &dt);     // 0x7649c0
  virtual void OnOver();                           // 0x764b14
  virtual void OnOut();                            // 0x764b88
  virtual void SetInvisibleAndDisabled();          // 0x764cac
  virtual void SetVisibleAndEnabled();             // 0x764cc0
  virtual void UpdateArea();                       // 0x764be0
  virtual void Update(const float &dt);            // 0x764aa8
  virtual void UpdateAll(const float &dt);         // 0x764ab4
  virtual void Draw(bool withChildren);            // 0x764ac0
};

class CColouredButton : public CBaseButton, public CColouredQuad {
public:
  CColouredButton(CInput *input, const std::string &name, Vec2 at, Vec2 size, bool scales);  // 0x76176c
  virtual ~CColouredButton();                      // 0x761860
  virtual void OnOver();                           // 0x761cd4
  virtual void OnOut();                            // 0x761d4c
  virtual void UpdateTouches(const float &dt);     // 0x761ba8
  virtual void UpdateArea();                       // 0x761c54
  virtual void Draw(bool withChildren);            // 0x761bf4
};
