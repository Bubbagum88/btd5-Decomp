// The pop-ups with buttons that the co-op screens are made of. The class names are in the binary, the other names are ours.
#pragma once
#include <boost/function.hpp>
#include <boost/shared_ptr.hpp>
#include <string>
#include "../hud/bloons_screen.h"
#include "../hud/button.h"
#include "../hud/input.h"
#include "../hud/math_helper.h"
#include "../hud/sprite.h"
#include "../hud/sprite_button.h"
#include "../hud/screen.h"
#include "../hud/systems.h"
#include "../hud/text_object.h"
#include "../hud/toggle_button.h"

class CDeviceInfo {
public:
#define V(n) virtual void vf##n();
  V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11) V(12) V(13) V(14) V(15)
#undef V
  virtual int GetConnection();                     // slot 16, 0 = none, names are a guess
  std::string GetVersion() const { return version; }
  char pad8[0x106 - 8];
  bool isFullScreen;                               // +0x106, name is a guess
  char pad107[0x120 - 0x107];
  std::string version;                             // +0x120, name is a guess
};
void AfterTransition();                            // 0x6a5e30, empty
inline Vec2 RoundToInteger(const Vec2 &v) { return Vec2(RoundToInteger(v.x), RoundToInteger(v.y)); }

// Hands a scale to its children instead of taking it itself.
class CTransitionGroup : public CBasePositionableObject {
public:
  CTransitionGroup();                              // 0x52a02c
  virtual ~CTransitionGroup();                     // the whole class is in src/transition/TransitionGroup.cpp
};

// Buttons with a sprite and text.
class CMainButton : public CSpriteButton {
public:
  struct SStyle {
    SStyle();                                      // 0x4ea7d8
    boost::shared_ptr<CFont> font;
    CColour colour;                                // +0x10
    Vec2 textAt, unknown14;                        // +0x14
    std::string sheet, iconSheet;                  // +0x28
    int unknown58;
    int unknown5c, unknown60;
  };
  virtual ~CMainButton();                          // 0x4ea9f0
  CMainButton(CInput *input, IButtonDelegate *delegate, const std::string &name, std::string text, SSpriteInfo *info,
              SSpriteInfo *icon, SStyle style);    // 0x4ea304
  CSprite *AddSprite(SSpriteInfo *info, int unknown2, int unknown3, Vec2 at);  // 0x4eabe0
  CTextObject *AddText(boost::shared_ptr<CFont> font, std::string text, Vec2 at, CColour colour);  // 0x4eac78
  void SetLocked(int unknown, bool locked);        // 0x4eadb4
  void SetLockSprite(int kind, SSpriteInfo *info, Vec2 at);  // 0x4eaaf4, name is a guess, shown while that kind is locked
  void SetIcon(SSpriteInfo *info);                 // 0x4eae9c, name is a guess
  void SetLooksEnabled(bool on);                   // 0x4ead30, name is a guess
  virtual void vf21() {}                           // 0x4eae94, not traced
  char pad23d[0x2d8 - 0x23d];
  bool looksEnabled;                               // +0x2d8, name is a guess
  char pad2d9[7];
};

class CPopupScreenBase : public CBloonsBaseScreen, public IButtonDelegate {
public:
  // How the buttons stand and look. Only what the menus set is known.
  struct SLayout {
    Vec2 at, cell;                                 // +0x364
    int columns;                                   // +0x374
  };
  CPopupScreenBase(const std::string &name, CGameSystemPointers *s);  // 0x69f604
  virtual ~CPopupScreenBase();                     // 0x69f808
  virtual void LoadAssets();                       // 0x69fb80, loads what it shows
  virtual void Init(IScreenData *data);            // 0x69fc44
  virtual void Uninit();                           // 0x6a4f9c
  virtual void Show();                             // 0x6a4480
  virtual void OnRefresh();                        // 0x6a5e50
  virtual void Update(const float &dt);            // 0x6a5154
  virtual void UpdateInput(const float &dt);       // 0x6a5080
  virtual void Draw();                             // 0x6a5bf4
  virtual void popup25();
  virtual void popup26();
  virtual CMainButton *CreateButtonIn(CBasePositionableObject *parent, std::string name, std::string sheet, std::string icon,
                                      std::string text, Vec2 at);  // slot 27, name is a guess
  virtual CMainButton *CreateButton(std::string name, std::string sheet, std::string icon, std::string text, Vec2 at);  // 0x6a1678
  virtual void popup29();
  virtual CMainButton *CreateModeButton(std::string name, std::string icon, std::string unknown3, std::string text, Vec2 at);  // 0x6a1b3c, name is a guess
  virtual CToggleButton *CreateToggle(CBasePositionableObject *row, std::string name, std::string sprite, std::string icon, std::string onIcon,
                                      std::string text, bool on, Vec2 at, Vec2 unknown);  // 0x6a1cdc, name is a guess
  virtual CToggleButton *CreateIconToggle(std::string name, std::string sheet, std::string icon, std::string onIcon,
                                          std::string text, bool on, Vec2 at, Vec2 offset);  // slot 32, name is a guess
  virtual void SetState(int state);                // 0x6a5ccc

  void ClosePopup();                               // 0x6a4850, this and the next three are in the binary
  void HidePopup();                                // 0x6a4a38
  void ShowAllButtons();                           // 0x6a4e8c
  void HideAllButtons(boost::function1<void, int> then);  // 0x6a4ca0
  void AddCloseButton(int kind, std::string name);  // 0x6a3394
  CTextObject *SetTitle(unsigned text);            // 0x6a2768
  CTextObject *SetTitle(std::string text);                 // 0x6a27d4
  void ChangeTitle(unsigned text);                 // 0x6a29c4, name is a guess
  CTextObject *AddText(std::string text, CColour colour);  // 0x6a2b08, name is a guess
  CBasePositionableObject *MakeSection(int kind, Vec2 at);  // 0x6a21d8, name is a guess
  void AddOnTop(CBasePositionableObject *object, void *unknown2, bool unknown3, int row);  // 0x6a2c28, name is a guess
  void AddCorner(std::string sheet, std::string sprite, unsigned corner, unsigned scaleX, unsigned scaleY,
                 unsigned flips);                  // 0x6a2d84, name is a guess
  CSprite *AddCornerBehind(std::string sheet, std::string sprite, unsigned corner, unsigned scaleX, unsigned scaleY,
                           unsigned flips);        // 0x6a3084, name is a guess, the difference to AddCorner isn't traced
  CSpriteButton *AddHelpButton(IButtonDelegate *delegate, std::string name);  // 0x6a37c8, name is a guess
  void AddRow(CBasePositionableObject *object, void *unknown);  // 0x6a1528, name is a guess
  void SetRow(int row, int unknown2, int unknown3, float unknown4);  // 0x6a3f20, name is a guess
  void Layout();                                   // 0x6a43ac, name is a guess
  void LayoutRow(SLayout layout, CBasePositionableObject *row);  // 0x6a40e8, name is a guess
  void RemoveObject(CBasePositionableObject *object);            // 0x6a3ffc, name is a guess

  int unknown1f8;
  bool unknown1fc, unknown1fd;
  bool unknown1fe;
  bool waitsForHelp;                               // +0x1ff, a guess
  char pad200[8];
  bool unknown208;                                 // +0x208, cleared before a pop-up hides another
  char pad209[0x210 - 0x209];
  CBasePositionableObject *content;                // +0x210, name is a guess
  void *unknown218;
  CBasePositionableObject *bottom;                 // +0x220, name is a guess
  CBasePositionableObject *unknown228;
  // Not char arrays: what lies here decides how the thunks of the screens find their members.
  void *unknown230[4];
  void *unknown250;                                // Update waits for it
  std::vector<int> fades;                          // +0x258, transitions, one for each object, name is a guess
  struct SRow {
    int unknown0;
    std::vector<CBasePositionableObject *> objects;
  };
  std::vector<SRow> rows;                          // +0x270, name is a guess
  std::vector<void *> unknown288;
  void *unknown2a0;
  int popupState;                                  // +0x2a8, 2 = open
  char pad2ac[0x2bd - 0x2ac];
  bool isDirty;                                    // +0x2bd, name is a guess, something was added
  bool closing;                                    // +0x2be, name is a guess
  char pad2bf[0x2c8 - 0x2bf];
  boost::shared_ptr<CFont> smallFont;              // +0x2c8, name is a guess
  boost::shared_ptr<CFont> bigFont;                // +0x2d8, name is a guess
  boost::shared_ptr<CFont> cardFont;               // +0x2e8, name is a guess
  char pad2f8[0x340 - 0x2f8];
  CMainButton *closeButton;                        // +0x340
  CColour titleColour;                             // +0x348, name is a guess
  Vec2 unknown34c;
  float textWidth, textScale;                      // +0x354, of AddText, these three are guesses
  int textAlign;                                   // +0x35c
  char pad360[4];
  SLayout layout;                                  // +0x364
  CMainButton::SStyle style;                       // +0x378
  boost::function1<void, int> onHidden;            // +0x3e0, name is a guess
};
