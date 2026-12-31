// CShopPopUp: the shop that sells Monkey Money and tokens. The class names are in the binary, the rest is ours.
#pragma once
#include <string>
#include "../coop/popup.h"
#include "../hud/events.h"
#include "../hud/store.h"
#include "../coop/transition_screen.h"
#include "../hud/currency_button.h"
#include "info_box_pop_up_screen.h"

class CShopPopUpButton : public CMainButton {
public:
  CShopPopUpButton(CInput *input, IButtonDelegate *delegate, const std::string &name, SSpriteInfo *info, SSpriteInfo *icon,
                   const CMainButton::SStyle &style, const std::string &currency, const std::string &product,
                   const std::string &text, const std::string &textKey, const std::string &s348, const std::string &item,
                   const std::string &s378, bool b3b0);  // 0x6b6334

  SSpriteInfo *icon;                               // +0x2e0
  std::string product;                             // +0x2e8, of the store
  std::string currency;                            // +0x300, "Cash" or "MonkeyMoney", a guess
  std::string textKey;                             // +0x318, of the description
  std::string text;                                // +0x330
  std::string unknown348;
  std::string item;                                // +0x360, what the store records
  std::string unknown378;
  unsigned price;                                  // +0x390, not set here
  std::string unknown398;
  bool unknown3b0;
};

// Sent when the sums of the player change.
class CMonkeyMoneyUpdated : public IEvent {
public:
  CMonkeyMoneyUpdated(const unsigned long &m) : money(m) {}
  unsigned long money;
};
class CTokensUpdated : public IEvent {             // the name is a guess
public:
  CTokensUpdated(const unsigned long &t) : tokens(t) {}
  unsigned long tokens;
};

class CShopPopUp : public CInfoBoxPopUp,
                   public ITransitionLoader,
                   public CStoreInterfaceDelegate,
                   public CObserver<CMonkeyMoneyUpdated> {
public:
  CShopPopUp(CGameSystemPointers *systems);        // 0x6b66c8
  virtual ~CShopPopUp();                           // 0x6b6734
  virtual void LoadAssets();                       // 0x6b6998
  virtual void Init(IScreenData *data);            // 0x6b6bbc
  virtual void Uninit();                           // 0x6be3e8
  virtual void OnRefresh();                        // 0x6bfc7c
  virtual void OnChildScreen(const std::string &name, bool opens);  // 0x6bfa48
  virtual void Update(const float &dt);            // 0x6be328
  virtual void UpdateInput(const float &dt);       // 0x6be324
  virtual void Draw();                             // 0x6be21c
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x6be47c
  virtual void SetState(int state);                // 0x6bf210
  virtual void PurchaseStarted();                  // 0x6bf3ac
  virtual void PurchaseEnded();                    // 0x6bf484
  virtual void PurchaseFailed(const SProductInfo &product);  // 0x6bf49c
  virtual void PurchaseCancelled(std::string id);  // 0x6bf7e0
  virtual void RestoreEnded();                     // 0x6bf7b0
  virtual void RestoreFailed();                    // 0x6bf7c8
  virtual void ProductPurchased(std::string id);   // 0x6bf4b4
  virtual void On(CMonkeyMoneyUpdated *event);     // 0x6bf7f8
  virtual bool IsReady();                          // 0x6bfa30
  virtual void vf6() {}                            // 0x6bfa40

  void CreateMonkeyMoneyDisplay();                 // 0x6b8ccc
  void CreateTokenDisplay();                       // 0x6bc02c
  void CreateCashDisplay();                        // 0x6b73b0, name is a guess, not exact
  void ShowBuyPopup(int);                          // 0x6be910, this and the next two names are guesses
  void BuyCash();                                  // 0x6beca0
  void BuyLives();                                 // 0x6bef48
  void NotEnoughMoney(int) { ShowNotEnoughMoney(this, 0, false); }  // 0x6bf39c
  boost::shared_ptr<CFont> GetFont() { return font; }

  bool isPurchaseDone;                             // +0x438
  bool closes;                                     // +0x439
  CShopPopUpButton *selected;                      // +0x440
  bool unknown448;                                 // +0x448, the game goes on when this closes, a guess
  bool unknown449;
  CSpriteButton *unknown450;                      // +0x450
  CSprite *unknown458;                            // shows as the button does
  CPlayerCurrencyButton *moneyButton;              // +0x460
  boost::shared_ptr<CFont> unknown468;
  boost::shared_ptr<CFont> unknown478;
  std::vector<std::string> unknown488;
};
