// The main menu (0x67a984-0x688158). CMainMenuScreen_Phone in its own file fills in what this one leaves open.
#pragma once
#include "menu.h"
#include "track_selection.h"
#include <set>

class CTokensUpdated : public IEvent {
public:
  CTokensUpdated(const unsigned long &t) : tokens(t) {}
  unsigned long tokens;
};
class CRankUpdated : public IEvent {};
class CCheckAchievementsEvent : public IEvent {};
class NKSKUSettingsAvailableEvent : public IEvent {};
class NKSKUSettingsUpdatedEvent : public IEvent {};
// Money or tokens fly to their number at the top.
class CMoveToTopBarEvent : public IEvent {
public:
  Vec2 from;                                       // +0x8
  int money, tokens;                               // +0x10
};

// Something that multiplies what the player gets, or an event, for the yellow offer button. 101 = Monkey Money.
struct SMultiplier {
  bool IsOff() const { return kind == 101 && factor < 2; }  // name is a guess
  int unknown0;
  int kind;                                        // +0x4
  float factor;                                    // +0x8
  std::string icon;                                // +0x10
  std::string text;                                // +0x28
  CColour colour;                                  // +0x40
  char pad44[0x60 - 0x44];
  bool hidden;                                     // +0x60, the button's picture isn't drawn; name is a guess
  unsigned long end;                               // +0x68, server time
  std::vector<std::string> products;               // +0x70
};
class CMultipliers {
public:
  static CMultipliers *Get();                      // 0x435530
  float Find(int kind);                            // 0x43594c
  std::vector<SMultiplier *> GetAll();             // 0x4381f4, name is a guess
  SMultiplier *FindSale(int kind);                 // 0x43809c, name is a guess
  void Refresh();                                  // 0x435a70
  char pad0[0x18];
  bool changed;                                    // +0x18, name is a guess
};
class CSkuSettings {
public:
  static CSkuSettings *Get();                      // 0x80b760
  json_spirit::mValue GetValue(const std::string &name, bool inherit);  // 0x80b774
  bool IsLoading();                                // 0x80b77c, name is a guess
  bool IsLoaded();                                 // 0x80b7a0, name is a guess
};
struct SVersion {
  char pad0[0x11c];
  int number;                                      // +0x11c, 40800 = 4.8
};
// What was bought, the same as in BloonsTD5.cpp.
struct SProductDefinition {
  std::string id, unknown18, unknown30, price, unknown60, unknown78, fullPrice;
  int kind;                                        // +0xa8
  std::string sku;                                 // +0xb0
  bool consumable, subscription, unknownca;        // +0xc8
};

class CCompoundSpriteButton : public CBaseButton, public CCompoundSprite {
public:
  CCompoundSpriteButton(CTouchInput *input, const std::string &name, SCompoundSpriteDef *def, bool unknown, float x, float y);  // 0x764858
  virtual ~CCompoundSpriteButton();
  virtual void Update(const float &dt);            // slot 20
  virtual void button21();
  virtual void Draw(int layer);                    // slot 22
};
class CColouredButton : public CBaseButton, public CColouredQuad {
public:
  virtual ~CColouredButton();
};
class CNewsBuilding : public CCompoundSpriteButton {
public:
  virtual ~CNewsBuilding();
  CNewsBuilding(CTouchInput *input, const std::string &name, bool unknown, SCompoundSpriteDef *def, CGameSystemPointers *systems);  // 0x4fb68c
  struct CMoreGamesData *CreateData();                       // 0x4fc760, for the screen it opens; the names of these are guesses
  bool HasAction();                                // 0x4fcff0
  std::string GetAction();                         // 0x4fd0b8, "btd5_boss", "btd5_news", ...
  std::string GetActionValue();                    // 0x4fd0d4
  char pad2b0[0x348 - 0x2b0];
};
class CSpecialtyBuilding : public CCompoundSpriteButton {
public:
  CSpecialtyBuilding(CTouchInput *input, const std::string &name, SCompoundSpriteDef *def, std::string specialty, void *unknown);  // 0x514ad4
  char pad2b0[0x2d0 - 0x2b0];
};
class CChest : public CCompoundSpriteButton {
public:
  CChest(SCompoundSpriteDef *def, CGameSystemPointers *systems, CTextureManager **textures, float x, float y);  // 0x4d4a24, not traced
  CGameRewardData Open();                          // 0x4d5880, name is a guess
  char pad2b0[0x308 - 0x2b0];
};
class CFrontendDebug : public CBaseScreen {
public:
  virtual ~CFrontendDebug();
  void Scroll(int by);                             // 0x64f6c0, name is a guess
  char pad158[0x281 - 0x158];
  bool isOpen;                                     // +0x281, name is a guess
};
struct SMainMenuScreenData : public IScreenData {
  bool unknown8;
};
struct SCurrencyRewardScreenData : public IScreenData {
  int amount, kind;                                // 0 = Monkey Money, 1 = tokens
  Vec2 from, to;
  CSpriteButtonExtra *bar;
};
class CCurrencyRewardScreen : public CBaseScreen {
public:
  CCurrencyRewardScreen(CGameSystemPointers *systems);  // 0x633198
  char pad158[0x290 - 0x158];
};
// For the screen that shows other games and asks for an update.
struct CMoreGamesData : public IScreenData {
  CMoreGamesData()
      : title(""), text(""), unknown38(0), url(""), unknown58(-1), at(0, 0), width(CScreen::Instance()->GetWidth() * 0.8333333f),
        unknown9c(true), unknown9d(true), unknown9e(false), unknown100(0), unknown108(0) {}
  CMoreGamesData(std::string t, std::string x, std::string u, int k)
      : title(t), text(x), unknown38(0), url(u), unknown58(k), at(0, 0), width(CScreen::Instance()->GetWidth() * 0.8333333f),
        unknown9c(true), unknown9d(true), unknown9e(false), unknown100(0), unknown108(0) {}
  // implicit destructor: 0x4fd0f0
  std::string title, text;                         // +0x8
  void *unknown38;
  std::string url;                                 // +0x40
  int unknown58;
  std::string sheet, picture;                      // +0x60
  Vec2 at;                                         // +0x90
  float width;                                     // +0x98
  bool unknown9c, unknown9d, unknown9e;
  std::string unknowna0, unknownb8, unknownd0, unknowne8;
  void *unknown100, *unknown108;
};

// The menu tells the map screen which list to open first.
struct SShopPopUpData : public SInfoBoxPopUpData {
  SShopPopUpData() : unknown110(0), unknown114(true) {}
  int unknown110;
  bool unknown114;
};
struct SUpgradeShopScreenPacket : public IScreenData {
  std::string product;                             // +0x8, name is a guess
};
struct SDailyRewardPopupData : public IScreenData {
  CGameRewardData reward;                          // +0x8
  bool opened;                                     // +0x50, name is a guess
};
class CDailyRewardPopup : public CPopupScreenBase {
public:
  CDailyRewardPopup(CGameSystemPointers *systems);  // 0x644594
  virtual ~CDailyRewardPopup();
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);
  char pad400[0x4b0 - sizeof(CPopupScreenBase)];
};
extern const char *const kNewsEvent;               // 0xb00fb8, "btd5_news"
extern const char *const kBossEvent;               // 0xb00fd0, "btd5_boss"
class CInfoBoxPopUp : public CPopupScreenBase {
public:
  virtual ~CInfoBoxPopUp();
  void Close();                                    // 0x67498c, name is a guess
};
void QuitApp(void *app);                           // 0x74efc4, name is a guess
void OpenUrl(std::string url);                     // 0x77c64c, name is a guess
std::string GetMonkeyCityUrl();                    // 0x384030
std::string GetBloonsTD6Url();                     // 0x384020
std::string ReplaceAll(const std::string &text, const std::string &from, const std::string &to);  // 0x83c254

// Takes out what is `value`: every one or the first. The same as in event/timed_event_helper.h.
template <class T> int Remove(std::vector<T> &from, T value, bool all) {  // 0x421aa0
  int removed = 0;
  for (typename std::vector<T>::iterator i = from.begin(); i != from.end();) {
    if (*i == value) {
      i = from.erase(i);
      ++removed;
      if (!all) break;
    } else {
      ++i;
    }
  }
  return removed;
}

// Adverts for the other games.
struct SPromo {                                    // names are guesses
  int id;
  char pad4[0x20 - 0x4];
  std::string picture, url;                        // +0x20
};
class NKCrossPromo {
public:
  SPromo *Find(const std::string &kind);           // 0x7de04c, name is a guess
};
struct CPromoData : public IScreenData {
  CPromoData() : unknown38(0), unknown90(0), unknown100(0) {}
  std::string unknown8, unknown20;
  void *unknown38;
  std::string url;                                 // +0x40, the names are guesses
  int id;                                          // +0x58
  std::string picture;                             // +0x60
  std::string unknown78;
  void *unknown90, *unknown98;
  std::string yes, no;                             // +0xa0, texts
  std::string unknownd0, unknowne8;
  void *unknown100;
  struct SItem { std::string name; void *unknown18; };
  std::vector<SItem> items;                        // +0x108
};
struct SNewsFeed {                                 // names are guesses
  std::string title, text, picture, url;
};
class CNews {
public:
  SNewsFeed *Find(int id);                         // 0x3a6c0c, name is a guess
};
class CSubscriptions {
public:
  bool HasAward();                                 // 0x414188, name is a guess
};

class CMenuTask;
boost::shared_ptr<CMenuTask> GetMenuTask(CGameSystemPointers *systems);  // 0x3a1810, name is a guess

class CMainMenuScreen : public CBloonsBaseScreen,
                        public IButtonDelegate,
                        public CObserver<CMonkeyMoneyUpdated>,
                        public CObserver<CTokensUpdated>,
                        public CObserver<CRankUpdated>,
                        public CObserver<CMoveToTopBarEvent>,
                        public CObserver<CCheckAchievementsEvent>,
                        public CObserver<NKSKUSettingsAvailableEvent>,
                        public CObserver<NKSKUSettingsUpdatedEvent> {
public:
  CMainMenuScreen(CGameSystemPointers *systems);   // 0x67a984
  virtual ~CMainMenuScreen();                      // 0x67ac18
  virtual void Init(IScreenData *data);            // 0x67afac
  virtual void Uninit();                           // 0x67e48c
  virtual void vf5();                              // 0x67dac8
  virtual void vf10();                             // 0x686bec
  virtual void OnChildClosed(const std::string &name, bool yes);  // 0x67af04
  virtual void UpdateFixedStep(const float &dt);   // 0x67b864
  virtual void vf18(const STimeStep &step);        // 0x67b7e0
  virtual void vf19();                             // 0x67afa8
  virtual void PlaceRank() = 0;                    // slot 25, names of the next ones are guesses
  virtual void menu26();                           // 0x67e484
  virtual void menu27();                           // 0x67e488
  virtual void RefreshOffer();                     // 0x67dfa4
  virtual void SendScores();                       // 0x67dfcc
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x67ea24
  virtual void OnBuilding(CCompoundSpriteButton *building);  // 0x67fd18
  virtual void menu32() = 0;
  virtual void menu33() = 0;
  virtual void On(CMonkeyMoneyUpdated *event, bool *stop);  // 0x686f10
  virtual void On(CTokensUpdated *event, bool *stop);       // 0x68705c
  virtual void On(CRankUpdated *event, bool *stop);         // 0x68720c
  virtual void On(CMoveToTopBarEvent *event, bool *stop);   // 0x6873e8
  virtual void On(CCheckAchievementsEvent *event, bool *stop);      // 0x68752c
  virtual void On(NKSKUSettingsAvailableEvent *event, bool *stop);  // 0x687680
  virtual void On(NKSKUSettingsUpdatedEvent *event, bool *stop);    // 0x68768c
  virtual bool ShowOffer(SMultiplier *offer);      // 0x6863d4

  static bool IsChristmas();                       // 0x67e938, name is a guess
  std::string GetMenuSheet();                      // 0x67b700, names are guesses from here on
  std::string GetIntroSheet();                     // 0x67b768
  std::string GetLayoutFolder();                   // 0x6807ec
  std::string GetLayoutFolder2();                  // 0x68754c, the same
  bool HasPopUp();                                 // 0x67c428
  void GiveMenuAchievement();                      // 0x67ce10
  bool IsReady() const { return menuState == 4; }
  void ShowBought();                               // 0x67d0e4
  bool CheckMinimumVersion();                      // 0x67db20, in the binary
  CCompoundSpriteButton *CreateBuilding(const std::string &file, const std::string &kind, const std::string &name);  // 0x680430
  void LoopParts(CSprite *sprite, bool loop);      // 0x680864
  void DrawBeside(CBasePositionableObject *object, float by);  // 0x6809d4
  void ShowPopUps(bool noAdverts);                 // 0x680a58
  void CreateOfferButton();                        // 0x6859a0
  bool IsBought(SMultiplier *offer);               // 0x686014
  int GetPopUpCount();                             // 0x686f08
  bool unknown687544();                            // 0x687544, always false
  void ShowReward(int amount, int kind, const Vec2 &from, CSpriteButtonExtra *&bar);  // inlined, name is a guess
  void RefreshHut();                               // 0x6875c4

  bool active;                                     // +0x268
  std::vector<CParticleEmitter *> emitters;        // +0x270
  PARTICLES::CSnowModifier *snow;                  // +0x288
  CBasePositionableObject *unknown290, *unknown298;
  int menuState;                                   // +0x2a0, 4 = it can be used
  int transition2a4, transition2a8, transition2ac, transition2b0, transition2b4, transition2b8;
  int unknown2bc;
  boost::shared_ptr<class CMenuTask> task;         // +0x2c0, name is a guess
  CBasePositionableObject *unknown2d0, *unknown2d8;
  CTextObject *rankText;                           // +0x2e0
  CSprite *rankBar, *rankFill;                     // +0x2e8
  CSpriteButtonExtra *moneyBar, *tokenBar;         // +0x2f8
  CColouredButton *debugButton, *debugDown, *debugUp;  // +0x308
  CCompoundSprite *hutOpen, *hutClosed;            // +0x320
  bool unknown330, checkAchievements, offerShown;  // +0x330
  CBasePositionableObject *offerHolder;            // +0x338
  CSpriteButton *offerButton;
  CCompoundSprite *offerClock2;
  CSprite *offerIcon;                              // +0x350
  CBasePositionableObject *offerTexts;             // +0x358
  CTextObject *offerText, *offerClock;             // +0x360
  unsigned long offerEnd;                          // +0x370, server time
  CCompoundSprite *offerGlow;                      // +0x378
  int offerTransition;                             // +0x380
  float offerScale;                                // +0x384
  int offerKind;                                   // +0x388
  char pad38c[0x398 - 0x38c];
  CBasePositionableObject *buildings;              // +0x398
  CCompoundSpriteButton *unknown3a0[7];            // +0x3a0
  int unknown3d8;
  void *unknown3e0;                                // not set by the constructor
  std::set<STextureSheet *> sheets;                // +0x3e8
  bool leaving, buying;                            // +0x400
  CCompoundSprite *pressed;                        // +0x408
  CParticleEmitter *snowEmitter;                   // +0x410
  PARTICLES::CSnowModifier *snowModifier;          // +0x418
  bool versionOk;                                  // +0x420
};
class CMenuTask {
public:
  virtual ~CMenuTask();
  virtual bool Start();                            // slot 2
  virtual void Update();                           // slot 3
};
