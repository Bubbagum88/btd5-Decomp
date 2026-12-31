// Base of the screens of this game. CBloonsBaseScreen is in the binary, member names are ours.
#pragma once
#include <boost/shared_ptr.hpp>
#include <exception>
#include "base_screen.h"
#include "logger.h"
#include "text_object.h"

class CFont;
class CBasePositionableObject;
class CCoopAllyInfoSlider;
class CGameSystemPointers;
class CTextObject;
class CBloonsBaseScreen : public CBaseScreen {
public:
  CBloonsBaseScreen(const std::string &name, CGameSystemPointers *s) : CBaseScreen(name), systems(s) {}
  virtual ~CBloonsBaseScreen() {}                  // 0x59b28c
  virtual void Init(IScreenData *data);            // 0x598900
  virtual void Uninit();                           // 0x598a94
  virtual void Draw();                             // 0x59b320

  void UpdateSlider(CCoopAllyInfoSlider *slider, const float &dt);  // 0x598a98
  // The signature is in the binary, except that the place is before the parent there.
  void SetupFontObject(CTextObject **text, CBasePositionableObject *parent, boost::shared_ptr<CFont> font, Vec2 at,
                       int anchorX, int anchorY, const std::string &s, CColour colour);  // 0x5a0050
  // In the binary, with the numbers as SPRITE_ALIGNMENT.
  void SetupButtonCentered(const std::string &name, class CSpriteButton **button, CBasePositionableObject *parent, Vec2 at,
                           const std::string &texture, const std::string &sprite, int alignX, int alignY, bool scales);  // 0x59b0b0
  void SetupSprite(class CSprite **sprite, CBasePositionableObject *parent, Vec2 at, const std::string &texture,
                   const std::string &name, int alignX, int alignY);
  void SetupButton(const std::string &name, CSpriteButton **button, CBasePositionableObject *parent, Vec2 at,
                   const std::string &texture, const std::string &sprite, int alignX, int alignY, bool scales);
  // The names and the text are in the binary.
  inline void UpdateTextObject(CTextObject *object, const std::string &s) {
    try {
      object->SetText(s);
    } catch (const std::exception &e) {
      Logger::Get().Log("Game/Screens/BloonsBaseScreen.h",
                        "void CBloonsBaseScreen::UpdateTextObject(CTextObject *, const std::string &)", 107,
                        "ERROR in UpdateTextObject : %s", e.what());
    }
  }

  CGameSystemPointers *systems;                    // +0x158
  std::vector<void *> unknown160;
  boost::shared_ptr<CFont> font;                   // +0x178
};

// Makes a screen by its name. The kind of device picks the one that a `$` stands for.
CBloonsBaseScreen *CreateScreen(const std::string &name, int device, CGameSystemPointers *systems);  // 0x59bfd8
