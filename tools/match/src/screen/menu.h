// The menus: pop-ups with buttons on them. The class names are in the binary, the other names are ours.
#pragma once
#include "special_events.h"
#include "game_screen.h"
#include "logger.h"
#include "string_helper.h"
#include <boost/function.hpp>
#include <functional>

bool Problem(int level, const char *text, const char *file, const char *function, int line);  // 0x752920
std::string FormatNumber(int n, const std::string &separator);  // 0x83d148
std::string FormatNumber(const std::string &number, const std::string &separator);  // 0x83ceec
float RoundHalfUp(const float &v);                 // 0x821dec
inline Vec2 RoundHalfUp(const Vec2 &v) { return Vec2(RoundHalfUp(v.x), RoundHalfUp(v.y)); }
extern const float kRepeatMoney, kRepeatXP;        // 0x24c5d0, 0.4 and 0.2, for what was won before

class CTouchInput {
public:
  void Reset();                                    // 0x7af008, name is a guess
  bool HasMouse() const;                           // 0x7afd58
  bool IsKey(int key, int state) const;            // 0x7af32c
  bool IsTouched(int finger, int state) const;     // 0x7af2d0
  Vec2 GetPosition(int finger, int when) const;    // 0x7af2e8
  double GetTime(int finger, int when) const;       // 0x7af30c, name is a guess
  char pad0[0x54];
  int touches;                                     // +0x54, how many fingers; name is a guess
  char pad58[0xad0 - 0x58];
  float wheel;                                     // +0xad0, name is a guess
};
struct CServerClock {
  char pad0[0x28];
  unsigned long time;                              // +0x28, milliseconds
};
extern CServerClock serverClock;                   // 0xbd88a0
class CServerTime {
public:
  CServerTime();                                   // 0x7f6700
  static CServerTime *Get() {                      // 0x5e6084
    if (!instance) instance = new CServerTime;
    return instance;
  }
  class NKCrossPromo *GetCrossPromo();             // 0x7f6a10
  unsigned long Now();                             // 0x7f6cf0
  static CServerTime *instance;                    // 0xbf9e20
  char pad0[0x90];
};
void AfterTransition();                            // 0x6a5e30, empty
class CMonkeyMoneyUpdated : public IEvent {
public:
  CMonkeyMoneyUpdated(const unsigned long &m) : money(m) {}
  unsigned long money;
};
// Between the two, without the upper one.
inline unsigned RandomBelow(unsigned to, unsigned from) { return rand() % (to - from); }
unsigned GetMonkeyMoney(CGameSystemPointers *systems, SGameScreenPacket *packet);  // 0x3bf120, for winning; name is a guess
const std::string GetCoopTrackName(const std::string &track);     // 0x6d86a4, "<track>_coop"
const std::string GetMasteryTrackName(const std::string &track);  // 0x6d8778, name is a guess

// Buttons with a sprite and text.
class CMainButton : public CBaseButton, public CSprite {
public:
  struct SStyle {
    SStyle();                                      // 0x4ea7d8
    boost::shared_ptr<CFont> font;
    CColour colour;                                // +0x10
    Vec2 textAt, unknown1c;                        // +0x14
    std::string sheet, iconSheet;                  // +0x28
    void *unknown58;
    int unknown60;
  };
  CMainButton(CTouchInput *input, IButtonDelegate *delegate, const std::string &name, std::string text, SSpriteInfo *info,
              SSpriteInfo *icon, SStyle style);    // 0x4ea304
  virtual void Draw(int layer);                    // slot 20
  CSprite *AddSprite(SSpriteInfo *info, int unknown2, int unknown3, Vec2 at);  // 0x4eabe0
  CTextObject *AddText(boost::shared_ptr<CFont> font, std::string text, Vec2 at, CColour colour);  // 0x4eac78
  void SetLocked(int unknown, bool locked);        // 0x4eadb4
  void SetText(std::string text);                  // 0x4eaea8, name is a guess
  void SetLooksEnabled(bool on);                   // 0x4ead30, name is a guess
  void SetLockSprite(int kind, SSpriteInfo *info, Vec2 at);  // 0x4eaaf4, name is a guess, shown while that kind is locked
  CSprite *icon;                                   // +0x240
  char pad248[0x2e0 - 0x248];
};

class CPopupScreenBase : public CBloonsBaseScreen, public IButtonDelegate {
public:
  // How the buttons stand and look. Only what the menus set is known.
  struct SLayout {
    Vec2 at, cell;                                 // +0x364
    int columns;                                   // +0x374
  };
  struct SStyle {
    boost::shared_ptr<CFont> font;                 // +0x378
    CColour colour;                                // +0x388
    Vec2 textAt, unknown14;                        // +0x38c
    std::string sheet, iconSheet;                  // +0x3a0
    char pad58[0x88 - 0x58];
  };
  CPopupScreenBase(const std::string &name, CGameSystemPointers *s);  // 0x69f604
  virtual ~CPopupScreenBase();                     // 0x69f808
  virtual void vf2();                              // 0x69fb80, loads what it shows
  virtual void Init(IScreenData *data);            // 0x69fc44
  virtual void Uninit();                           // 0x6a4f9c
  virtual void vf5();                              // 0x6a4480
  virtual void vf11();                             // 0x6a5e50
  virtual void UpdateFixedStep(const float &dt);   // 0x6a5154
  virtual void vf18(const STimeStep &step);        // 0x6a5080
  virtual void vf19();                             // 0x6a5bf4, draws
  virtual void popup25();
  virtual void popup26();
  virtual void popup27();
  virtual CMainButton *CreateButton(std::string name, std::string sheet, std::string icon, std::string text, Vec2 at);  // 0x6a1678
  virtual void popup29();
  virtual CMainButton *CreateModeButton(std::string name, std::string icon, std::string unknown3, std::string text, Vec2 at);  // 0x6a1b3c, name is a guess
  virtual void popup31();
  virtual void popup32();
  virtual void SetState(int state);                // 0x6a5ccc

  void ClosePopup();                               // 0x6a4850, this and the next two are in the binary
  void ShowAllButtons();                           // 0x6a4e8c
  void HideAllButtons(boost::function1<void, int> then);  // 0x6a4ca0
  void AddCloseButton(int kind, std::string name);  // 0x6a3394
  CTextObject *SetTitle(unsigned text);            // 0x6a2768
  void SetTitle(std::string text);                 // 0x6a27d4
  void AddOnTop(CTextObject *text, CBasePositionableObject *unknown2, bool unknown3, bool unknown4);  // 0x6a2c28, name is a guess
  void AddOnTop(CBasePositionableObject *object, CBasePositionableObject *unknown2, bool unknown3, bool unknown4);  // the same
  void AddPicture(std::string sheet, std::string name, int place, bool unknown4, bool unknown5, bool mirrored);  // 0x6a3084, name is a guess
  class CSpriteButtonExtra *AddHelpButton(IButtonDelegate *delegate, std::string name);  // 0x6a37c8, name is a guess
  void AddRow(CBasePositionableObject *object, void *unknown);  // 0x6a1528, name is a guess
  void Layout();                                   // 0x6a43ac, name is a guess

  CSprite *AddIcon(CTextObject *text, Vec2 at, const std::string &sheet, const std::string &name, int h, int v) {
    CSprite *icon = new CSprite(at, textures->GetSpriteInfoPtr(sheet, name), false);
    icon->SetAnchor(h, v);
    icon->SetParent(text);
    return icon;
  }

  int unknown1f8;
  bool unknown1fc, unknown1fd, unknown1fe, unknown1ff;
  char pad200[0x210 - 0x200];
  void *unknown210, *unknown218, *unknown220;
  void *unknown228;
  char pad230[0x2a8 - 0x230];
  int popupState;                                  // +0x2a8, 2 = open
  char pad2ac[0x2bd - 0x2ac];
  bool unknown2bd;
  bool closing;                                    // +0x2be, name is a guess
  void *unknown2c0, *unknown2c8, *unknown2d0, *unknown2d8, *unknown2e0, *unknown2e8, *unknown2f0, *unknown2f8, *unknown300, *unknown308, *unknown310, *unknown318, *unknown320, *unknown328, *unknown330, *unknown338;
  CMainButton *closeButton;                        // +0x340
  char pad348[0x364 - 0x348];
  SLayout layout;                                  // +0x364
  SStyle style;                                    // +0x378
};

// What the pop-up asks before something is bought for Monkey Money.
struct SBuyPopupData : public IScreenData {
  SBuyPopupData(IButtonDelegate *delegate, bool unknown10, int unknown14, int unknown30, const std::string &price, void *unknown38,
                const std::string &text, bool unknown40);  // 0x59a76c
  virtual ~SBuyPopupData() {}
  IButtonDelegate *delegate;
  bool unknown10;
  int unknown14;
  std::string price;                               // +0x18
  int unknown30;
  void *unknown38;
  bool unknown40;
  std::string text;                                // +0x48
  void *unknown60;
  std::string unknown68;
  CColour colour;                                  // +0x80
  std::string unknown88;
};
void ShowNotEnoughMoney(CBloonsBaseScreen *screen, CBaseScreen *on, IButtonDelegate *delegate, bool unknown);  // 0x59a094, name is a guess
void ShowNotEnoughTokens(CBloonsBaseScreen *screen, CBaseScreen *on, IButtonDelegate *delegate);  // 0x59a488, name is a guess
// For the panel with the add-ons, which starts the game.
struct SGameModeAddonScreenPacket : public IScreenData {
  virtual ~SGameModeAddonScreenPacket() {}         // 0x65c7c8
  SGameScreenPacket *packet;
  bool extreme, coop, mastery;
  int masteryLevel;
};

// An event that a map belongs to, -1 = none.
struct SMapEvent {
  SMapEvent() : id(""), cycle(-1) {}
  explicit SMapEvent(int c) : cycle(c) {}
  std::string id;
  int cycle;
};
// From the track selection to the menu with the difficulties.
struct SGameModeScreenPacket : public IScreenData {
  SGameModeScreenPacket() : extreme(false), coop(false), mastery(false), masteryLevel(0), preferredMonkey(-1), monkeyTeam(-1) {}
  std::string track;                               // +0x8
  bool extreme, coop, mastery;                     // +0x20
  int masteryLevel;                                // +0x24
  SMapEvent preferredMonkey, monkeyTeam;           // +0x28
};
struct SConfirmationScreenData : public IScreenData {
  SConfirmationScreenData(IButtonDelegate *d, std::string a, std::string b)
      : delegate(d), text(b), title(a), unknown40(0), x44(0), y44(0), x4c(0), y4c(0) {}
  explicit SConfirmationScreenData(IButtonDelegate *d) : delegate(d), unknown40(0), x44(0), y44(0), x4c(0), y4c(0) {}
  virtual ~SConfirmationScreenData() {}
  IButtonDelegate *delegate;
  std::string text, title;                         // +0x10, which is which is a guess
  int unknown40;                                   // +0x40
  float x44, y44, x4c, y4c;                        // +0x44, offsets of the two buttons? a guess
};
