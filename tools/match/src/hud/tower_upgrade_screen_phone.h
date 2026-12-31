// The panel of the picked tower on phones: upgrades, target mode, abilities, selling. CTowerUpgradeScreen_Phone is in the
// binary, member names are ours.
#pragma once
#include <map>
#include <string>
#include "button.h"
#include "dynamic_scroller.h"
#include "events.h"
#include "store.h"
#include "tower_upgrade_screen.h"

class CFillBar;
class CFont;
class CGameScreen;
class CSprite;
class CSpriteButton;
class CTextObject;
class CTowerUpgradeInfoBox;
struct SSpriteInfo;

// What the screen between two screens waits for.
class ITransitionLoader {
public:
  virtual ~ITransitionLoader() {}
  virtual bool HasLoaded() = 0;
  virtual bool IsReady() { return true; }
  virtual void loader4() {}
  virtual void loader5() {}
  virtual void OnTransitionDone() = 0;
};

struct STowerUpgradeData : public IScreenData {
  CBaseTower *tower;
  void *unknown10;
};

class CTowerUpgradeScreen_Phone : public CTowerUpgradeScreen,
                                  public CObserver<CTowerRemovedEvent>,
                                  public CObserver<CRoundEndedEvent>,
                                  public CObserver<CLostGameEvent>,
                                  public IButtonDelegate,
                                  public CStoreInterfaceDelegate,
                                  public ITransitionLoader,
                                  public CDynamicScrollerDelegate {
public:
  // Whether an upgrade can be bought.
  enum EUpgradeState { CAN_BUY, TOO_EXPENSIVE, PATH_CAPPED = 3, NEEDS_LEVEL, NEEDS_XP, MAXED, UNKNOWN };

  CTowerUpgradeScreen_Phone(CGameSystemPointers *s);  // 0x72bc0c
  virtual ~CTowerUpgradeScreen_Phone();            // 0x737dbc
  virtual void Init(IScreenData *data);            // 0x72be20
  virtual void Uninit();                           // 0x72ef0c
  virtual void Show();                             // 0x73031c
  virtual void OnPause();                          // 0x732fb4
  virtual void OnBack();                           // 0x737d84
  virtual void Update(const float &dt);            // 0x72f90c
  virtual void UpdateInput(const float &dt);       // 0x72f364
  virtual void Draw();                             // 0x72f308
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x730338
  virtual void On(CTowerRemovedEvent *event, bool *stop);  // 0x732f48
  virtual void On(CRoundEndedEvent *event, bool *stop);    // 0x7333e4
  virtual void On(CLostGameEvent *event, bool *stop);      // 0x7333f0
  virtual void OnTap(CDynamicScroller *list, int item);    // 0x73772c
  virtual void PurchaseStarted();                  // 0x736fd8
  virtual void PurchaseEnded();                    // 0x73710c
  virtual void PurchaseFailed(const SProductInfo &product);  // 0x737208
  virtual void PurchaseCancelled(std::string id);  // 0x737630
  virtual void RestoreEnded();                     // 0x737438
  virtual void RestoreFailed();                    // 0x737534
  virtual void ProductPurchased(std::string id);   // 0x737304
  virtual bool HasLoaded();                        // 0x736fc0
  virtual void OnTransitionDone();                 // 0x736fd0

  void ShowTower();                                // 0x72eda0, all there is to know about the picked one
  void SlideOut();                                 // 0x72f89c
  void UpdatePops();                               // 0x72fc58
  void UpdateBalance();                            // 0x72feb4, of a bank
  void UpdateUpgrades();                           // 0x730138
  void ChangeTargetMode(int by);                   // 0x730f90
  void ChangeFlightMode(int by);                   // 0x731978
  void SetManualTarget();                          // 0x732074
  void CollectBalance();                           // 0x73218c
  unsigned GetPrice(CBaseTower *t, STowerInfo *i, unsigned path);  // 0x7321e8, 0 if there is none
  void UpdateSellText();                           // 0x732230
  void UpdatePicture();                            // 0x7325f8
  void UpdateControls();                           // 0x7326fc, those for the target
  void UpdateAbilities();                          // 0x7328c4
  int GetUpgradeState(CBaseTower *t, STowerInfo *i, unsigned path);  // 0x732fec
  void UpdateUnlockButton();                       // 0x7334e0
  void ShowBank();                                 // 0x7335e4
  void ShowFlightModes();                          // 0x733af0
  void ShowPops();                                 // 0x734868
  void ShowManualTarget();                         // 0x734b7c
  void ShowTargetModes();                          // 0x734f0c
  bool ShowParts(unsigned path);                   // inline
  void ShowUpgrade(int state, STowerInfo *i, unsigned path);  // 0x735e20
  void LoadAbilityIcons(std::map<unsigned, std::string> &icons);  // 0x7377bc

private:
  enum { PATHS = 2, TIERS = 4 };

  CBasePositionableObject root;                    // +0x258, slides
  CBasePositionableObject textRoot;                // +0x320, follows it
  bool infoOpen;                                   // +0x3e8
  CSprite *background;                             // +0x3f0
  CSprite *nameBox;                                // +0x3f8
  CSprite *pictureBox;                             // +0x400
  CSprite *picture;                                // +0x408
  CSprite *unknown410;                             // never made
  CSpriteButton *targetButton;                     // +0x418
  CSpriteButton *previous, *next;                  // +0x420, target mode
  CSprite *targetIcon;                             // +0x430
  CSpriteButton *sellButton;                       // +0x438
  CSprite *hourglass;                              // +0x440
  CTowerUpgradeInfoBox *upgradeInfo[PATHS];        // +0x448
  CTowerUpgradeInfoBox *targetInfo;                // +0x458
  CSpriteButton *unlockButton;                     // +0x460
  CTextObject *unlockText;                         // +0x468
  SSpriteInfo *green, *red, *maxed;                // +0x470
  SSpriteInfo *pathIcons[3];                       // +0x488, of the Monkey Ace
  CTextObject *titles[PATHS];                      // +0x4a0
  CTextObject *prices[PATHS];                      // +0x4b0
  CSpriteButton *buttons_[PATHS];                  // +0x4c0
  CSprite *icons[PATHS];                           // +0x4d0
  CFillBar *bars[PATHS];                           // +0x4e0, of the XP
  int shownStates[PATHS];                          // +0x4f0
  CSprite *pathBackgrounds[PATHS];                 // +0x4f8
  CSprite *cells[PATHS][TIERS];                    // +0x508
  CSpriteButton *closeButton;                      // +0x548
  CSpriteButton *infoButton;                       // +0x550
  boost::shared_ptr<CFont> blackFont;              // +0x558
  CTextObject *nameText;                           // +0x568
  CTextObject *sellText;                           // +0x570
  CTextObject *balanceText;                        // +0x578
  CSprite *popsIcon;                               // +0x580
  CTextObject *popsText;                           // +0x588
  unsigned popsShown;                              // +0x590
  CGameScreen *game;                               // +0x598
  bool onRight;                                    // +0x5a0, of the screen
  bool buttonUsed;                                 // +0x5a1
  TRANS_ID slide;                                  // +0x5a4
  bool ready;                                      // +0x5a8, false while the player buys something
  CDynamicScroller *abilities;                     // +0x5b0
  SText *shownTitles[PATHS];                       // +0x5b8
  std::string separator;                           // +0x5c8, between thousands
  int states[PATHS];                               // +0x5e0
};
