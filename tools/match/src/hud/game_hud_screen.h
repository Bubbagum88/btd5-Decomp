// Cash, lives and rounds of a battle. The CGameHudScreen classes are in the binary, member names are ours.
#pragma once
#include "bloons_screen.h"
#include "button.h"
#include "positionable.h"
#include "coloured_quad.h"
#include "systems.h"
#include "vec2.h"

class CBossAbilitiesContainer;
class CBossHealthBar;
class CCompoundSprite;
class CCoopAllyInfoSlider;
class CGameScreen;
class CSideDisplay;
class CSpinner;
class CSprite;
class CSpriteButton;
struct SSpriteInfo;

class CGameHudScreen_Base : public CBloonsBaseScreen {
public:
  CGameHudScreen_Base(const std::string &name, CGameSystemPointers *s);  // 0x5b030c
  virtual ~CGameHudScreen_Base();                  // 0x5b0348
  virtual Vec2 GetCashPosition();                  // 0x5b0470
};

class CTransitions;
class CBouncyArrow : public CBasePositionableObject {
public:
  CBouncyArrow(SSpriteInfo *info, CTransitions *transitions);
  virtual ~CBouncyArrow();
  void SetTimes(float a, float b) {
    unknowne0 = a;
    unknowne4 = b;
  }
  char padc8[0x18];
  float unknowne0, unknowne4;                      // +0xe0
};

// What the menus chose for a battle. src/screen/ has the whole struct.
struct SGameScreenPacket : public IScreenData {
  enum { SANDBOX = 3 };
  enum { ALL_ROUNDS = 4, BOSS = 5 };               // modes, ALL_ROUNDS shows how many there are
  SGameScreenPacket();                             // 0x41dba4
  virtual ~SGameScreenPacket();                    // 0x41dec4
  SGameScreenPacket &operator=(const SGameScreenPacket &o);  // 0x428398

  int unknown8;
  int kind;                                        // +0xc, 3 = sandbox
  int mode;                                        // +0x10
  char pad14[0x8c];
  bool showsArrows, coopArrows, reverseArrows;     // +0xa0, the last two are guesses
  char pada3[9];
  int bossType;                                    // +0xac
  char padb0[0x1b0];
  CBaseTower *hero;                                // +0x260
  char pad268[0x18];
};

struct SGameHudData : public IScreenData {
  CGameScreen *screen;
  const SGameScreenPacket *packet;
};

// A button in one colour, 0x208 bytes.
class CColouredButton : public CBaseButton, public CColouredQuad {
public:
  CColouredButton(Vec2 at, Vec2 size, CInput *input, const std::string &name, bool scales);  // 0x76176c
  virtual ~CColouredButton();                      // 0x761860
};

class CGameHudScreen_Phone : public CGameHudScreen_Base,
                             public IButtonDelegate,
                             public CObserver<CRoundEndedEvent>,
                             public CObserver<CRoundStartedEvent>,
                             public CObserver<CFastForwardUpdated>,
                             public CObserver<CGameNetworkEvent<NETWORK_EVENT_14> >,
                             public CObserver<CDisconnectGameEvent> {
public:
  CGameHudScreen_Phone(CGameSystemPointers *s);    // 0x71b9ec
  virtual ~CGameHudScreen_Phone();                 // 0x7210d8
  virtual void Init(IScreenData *data);            // 0x71c0a0
  virtual void Uninit();                           // 0x71e80c
  virtual void Show();                             // 0x71e72c
  virtual void Update(const float &dt);            // 0x71ef6c
  virtual void UpdateInput(const float &dt);       // 0x71fc28
  virtual void Draw();                             // 0x71eae0
  virtual Vec2 GetCashPosition();                  // 0x721084, of the tower button after all
  virtual void On(CRoundEndedEvent *event, bool *stop);    // 0x71bbd8
  virtual void On(CRoundStartedEvent *event, bool *stop);  // 0x71bd94
  virtual void On(CFastForwardUpdated *event, bool *stop);  // 0x71bef0
  virtual void On(CGameNetworkEvent<NETWORK_EVENT_14> *event, bool *stop);  // 0x71bfe0
  virtual void On(CDisconnectGameEvent *event, bool *stop);  // 0x71c040
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x720350

  void SetWaiting(bool waiting);                   // 0x71bd50, for the other player
  void ShowBoss();                                 // 0x71e7d0
  void UpdateTexts();                              // 0x71f1a8
  void PlaceRight();                               // 0x720170, cash, lives and round
  bool UpdateCashButton(const float &dt);          // 0x7202e0
  void OpenPauseScreen();                          // 0x720dd8
  void PlaceLeft();                                // 0x720e78
  Vec2 GetAbilitiesPosition();                     // 0x720fdc

private:
  void DeleteArrows() {
    for (unsigned i = 0; i < arrows.size(); i++) {
      arrows[i]->DeleteChildren();
      delete arrows[i];
    }
    arrows.clear();
  }

  bool buttonUsed;                                 // +0x248, in this update
  bool canPickTowers;                              // +0x249, a touch began on the map
  int blocked;                                     // +0x24c
  SGameScreenPacket packet;                        // +0x250
  int roundShown;                                  // +0x4d0
  double cashShown;                                // +0x4d8
  float livesShown;                                // +0x4e0
  CSpriteButton *towersButton, *abilitiesButton;   // +0x4e8
  CSpriteButton *bloonsButton;                     // +0x4f8, of the sandbox
  CBasePositionableObject cashRoot, livesRoot;     // +0x500, +0x5c8
  CSprite *cashPlus, *livesPlus;                   // +0x690, both can be bought
  CColouredButton *buyButton;                      // +0x6a0
  CSprite *cashIcon, *livesIcon;                   // +0x6a8
  CTextObject *roundText, *cashText, *livesText;   // +0x6b8
  CSpriteButton *startButton, *pauseButton;        // +0x6d0
  CSpinner *spinner;                               // +0x6e0, on the start button
  CSpriteButton *recordButton;                     // +0x6e8
  CCompoundSprite *recordingSprite;                // +0x6f0
  CSprite *background;                             // +0x6f8, of the side bar
  SSpriteInfo *slowIcon, *fastIcon;                // +0x700
  void *unknown710;
  bool hidden, onRight, isRecording;               // +0x718
  void *unknown720;
  Vec2 roundLeft, livesLeft, cashLeft, buyLeft;    // +0x728
  Vec2 roundRight, livesRight, cashRight, buyRight;  // +0x748
  std::vector<CBouncyArrow *> arrows;              // +0x768
  CSideDisplay *sideDisplay;                       // +0x780
  CCoopAllyInfoSlider *slider;                     // +0x788
  CBossHealthBar *healthBar;                       // +0x790
  CBossAbilitiesContainer *bossAbilities;          // +0x798
};
