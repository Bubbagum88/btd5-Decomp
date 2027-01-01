#pragma once
// Member layout of CSpecialAgentScreen, moved out of SpecialAgentScreen.cpp. Offsets and names as before.
class CMonkeyMoneyUpdated : public IEvent {
public:
  CMonkeyMoneyUpdated(const unsigned long &m) : money(m) {}
  unsigned long money;
};
struct SSpecialAgentScreenData : public IScreenData {
  bool unknown8;
};
class CGameScreen : public CBaseScreen {
public:
  void Resume();                                   // 0x5c499c
};
std::string FormatNumber(int number, const std::string &separator);  // 0x83d148

// The card of one agent (its constructor is 0x4c248c); what is used here, names are ours.
class CAgentItem : public CCard {
public:
  void SetMark(CSprite *mark);                     // 0x4c31d0, name is a guess
  unsigned long GetAgent() const { return *reinterpret_cast<const unsigned long *>(reinterpret_cast<const char *>(this) + 0x258); }
  unsigned GetPrice() const { return *reinterpret_cast<const unsigned *>(reinterpret_cast<const char *>(this) + 0x260); }
  void SetCount(int count, bool arrived);          // 0x4c3238
  bool HasMark() const { return *reinterpret_cast<void *const *>(reinterpret_cast<const char *>(this) + 0x2d0) != 0; }
  float GetDistance() { return scroller->GetTotalPosition().x - GetTotalPosition().x; }  // from the middle, across
  bool IsNew() const { return *reinterpret_cast<const bool *>(reinterpret_cast<const char *>(this) + 0x2a4); }
};

class CSpecialAgentScreen : public CPopupScreenBase,
                            public CDynamicScrollerDelegate,
                            public CObserver<CMonkeyMoneyUpdated>,
                            public CObserver<CTowerPurchaseAgentEvent> {
public:
  CSpecialAgentScreen(CGameSystemPointers *systems);
  virtual ~CSpecialAgentScreen();                  // 0x6c1ea4
  virtual void LoadAssets();                       // 0x6c2db0
  virtual void Init(IScreenData *data);            // 0x6c3018
  virtual void Uninit();                           // 0x6c4de8
  virtual void OnBack();                           // 0x6c4ef0
  virtual void OnRefresh();                        // 0x6c540c
  virtual void OnChildScreen(const std::string &name, bool opens);  // 0x6c53cc
  virtual void Update(const float &dt);            // 0x6c4c0c
  virtual void UpdateInput(const float &dt);       // 0x6c4bb4
  virtual void Draw();                             // 0x6c2d48
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x6c2078
  virtual void OnMiddle(CDynamicScroller *scroller, int item);  // 0x6c4fac
  virtual void OnTap(CDynamicScroller *scroller, int item);     // 0x6c509c
  virtual void OnTouch(CDynamicScroller *scroller, int item);   // 0x6c5074
  virtual void On(CMonkeyMoneyUpdated *event, bool *stop);      // 0x6c5194
  virtual void On(CTowerPurchaseAgentEvent *event, bool *stop);  // 0x6c53f4

  void ShowHelp(int unused);                       // 0x6c2448, name is a guess
  void Buy();                                      // 0x6c26e0
  void RefreshMoney();                             // 0x6c2ae4
  bool CanAfford() {
    if (agents) {
      CAgentItem *item = static_cast<CAgentItem *>(agents->GetItem(agents->middle));
      if (item && systems->profile->money >= item->GetPrice()) return true;
    }
    return false;
  }
  void NotEnoughMoney(int unused) { ShowNotEnoughMoney(this, 0, true); }  // 0x6c241c
  void TurnMiddle();                               // 0x6c26c8, name is a guess
  void CreateAgents();                             // 0x6c38d4

  void *unknown428;
  bool noHelpRow;                                  // +0x430, from the data, name is a guess
  CBasePositionableObject board;                   // +0x438, name is a guess
  CBasePositionableObject *unknown500;             // +0x500
  CDeck *agents;                                   // +0x508
  boost::shared_ptr<CFont> priceFont;              // +0x510
  CBasePositionableObject *unknown520;             // +0x520
  bool noTaps;                                     // +0x528, name is a guess
  void *unknown530;
  boost::shared_ptr<CFont> textFont;               // +0x538
  CSpriteButton *helpButton;                       // +0x548
  void *unknown550;
  int pending;                                     // +0x558, 1 = nothing to do, 2 = hire
  CCompoundSprite *mark;                           // +0x560, the glow behind an agent, name is a guess
  CPlayerCurrencyButton *money;                    // +0x568
  bool ignoreTap;                                  // +0x570
  bool hired;                                      // +0x571
};
