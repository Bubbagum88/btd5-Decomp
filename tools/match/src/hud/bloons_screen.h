// Base of the screens of this game. CBloonsBaseScreen is in the binary, member names are ours.
#pragma once
#include <boost/shared_ptr.hpp>
#include <exception>
#include "base_screen.h"
#include "logger.h"
#include "text_object.h"

class CFont;
class CBasePositionableObject;
class IButtonDelegate;
class CGameSystemPointers;
class CTextObject;
// The enum's name is in the binary.
enum SPRITE_ALIGNMENT { CENTRED, LEFT_EDGE, RIGHT_EDGE, TOP_EDGE, BOTTOM_EDGE };
class CBloonsBaseScreen : public CBaseScreen {
public:
  CBloonsBaseScreen(const std::string &name, CGameSystemPointers *s) : CBaseScreen(name), systems(s) {}
  virtual ~CBloonsBaseScreen() {}                  // 0x59b28c
  virtual void Init(IScreenData *data);            // 0x598900
  virtual void Uninit();                           // 0x598a94
  virtual void Draw();                             // 0x59b320

  // Names of the ones without a signature are guesses.
  void UpdateButtonTree(CBasePositionableObject *object, const float &dt);  // 0x598a98, the buttons and decks below it too
  class CSpriteButton *AddBackButton(IButtonDelegate *delegate, const std::string &name, bool back);  // 0x598b74, else a cross
  CSpriteButton *AddHelpButton(IButtonDelegate *delegate, const std::string &name);  // 0x598d0c
  class CPlayerCurrencyButton *AddTokensButton(IButtonDelegate *delegate, bool canBuy, int corner);  // 0x598f28
  CPlayerCurrencyButton *AddMoneyButton(IButtonDelegate *delegate, bool canBuy, const std::string &name, bool narrow);  // 0x599980
  void ShowNotEnoughMoney(CBaseScreen *on, IButtonDelegate *delegate, bool unknown);  // 0x59a094
  void ShowNotEnoughTokens(CBaseScreen *on, IButtonDelegate *delegate);  // 0x59a488
  int CountNewTracks(const std::string &file, const std::string &suffix);  // 0x59a8e8, new, open and never played
  // The signature is in the binary, except that the place is before the parent there.
  void SetupFontObject(CTextObject **text, CBasePositionableObject *parent, boost::shared_ptr<CFont> font, Vec2 at,
                       int anchorX, int anchorY, const std::string &s, CColour colour);  // 0x5a0050
  // In the binary.
  void SetupButtonCentered(const std::string &name, class CSpriteButton **button, CBasePositionableObject *parent, Vec2 at,
                           const std::string &texture, const std::string &sprite, SPRITE_ALIGNMENT alignX,
                           SPRITE_ALIGNMENT alignY, bool scales);  // 0x59b0b0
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
