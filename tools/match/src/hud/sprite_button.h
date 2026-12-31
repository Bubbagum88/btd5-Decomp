// A button that is a picture. CSpriteButton is in the binary, member names are ours.
#pragma once
#include "button.h"
#include "sprite.h"

class CSpriteButton : public CBaseButton, public CSprite {
public:
  CSpriteButton(float x, float y, CInput *input, const std::string &name, SSpriteInfo *info, bool scales);  // 0x8371f8
  virtual ~CSpriteButton();                        // 0x83726c
  virtual void UpdateTouches(const float &dt);     // 0x837334
  virtual void OnOver();                           // 0x83741c
  virtual void OnOut();                            // 0x837490
  virtual void SetInvisibleAndDisabled();          // 0x83756c
  virtual void SetVisibleAndEnabled();             // 0x837580
  virtual void UpdateArea();                       // 0x8374e8
  virtual void Draw(bool withChildren);            // 0x837598
};
