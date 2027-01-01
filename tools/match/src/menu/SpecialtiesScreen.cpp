// CSpecialtiesScreen: the specialty buildings, as two rows of cards that are bought with Monkey Money.
// The class name is in the binary, member names are ours. Init matches with the money button made through an inline helper that takes the name by value.
// CreateItems matches with its body in a try block.
// MATCH 0x6cbe50 _ZN18CSpecialtiesScreen11CreateItemsEv
// MATCH 0x6cb0ac _ZN18CSpecialtiesScreenD2Ev
// MATCH 0x6cb214 _ZThn392_N18CSpecialtiesScreenD1Ev
// MATCH 0x6cb21c _ZThn1032_N18CSpecialtiesScreenD1Ev
// MATCH 0x6cb224 _ZN18CSpecialtiesScreenD0Ev
// MATCH 0x6cb23c _ZThn392_N18CSpecialtiesScreenD0Ev
// MATCH 0x6cb258 _ZThn1032_N18CSpecialtiesScreenD0Ev
// MATCH 0x6cb274 _ZN18CSpecialtiesScreen6OnBackEv
// MATCH 0x6cb2d4 _ZN18CSpecialtiesScreen4DrawEv
// MATCH 0x6cb51c _ZN18CSpecialtiesScreen4InitEP11IScreenData
// MATCH 0x6cb348 _ZN18CSpecialtiesScreen10LoadAssetsEv
// MATCH 0x6ccc74 _ZN18CSpecialtiesScreen11UpdateInputERKf
// MATCH 0x6cccf8 _ZN18CSpecialtiesScreen6UpdateERKf
// MATCH 0x6cd048 _ZN18CSpecialtiesScreen4ShowEv
// MATCH 0x6cd0cc _ZN18CSpecialtiesScreen6UninitEv
// MATCH 0x6cdf2c _ZN18CSpecialtiesScreen7OnTouchEP16CDynamicScrolleri
// MATCH 0x6cdf40 _ZThn1024_N18CSpecialtiesScreen7OnTouchEP16CDynamicScrolleri
// MATCH 0x6ce308 _ZN18CSpecialtiesScreen8OnMiddleEP16CDynamicScrolleri
// MATCH 0x6ce364 _ZThn1024_N18CSpecialtiesScreen8OnMiddleEP16CDynamicScrolleri
// MATCH 0x6ce3c0 _ZN18CSpecialtiesScreen2OnEP19CMonkeyMoneyUpdatedPb
// MATCH 0x6ce3c4 _ZThn1032_N18CSpecialtiesScreen2OnEP19CMonkeyMoneyUpdatedPb
// MATCH 0x6ce3cc _ZN18CSpecialtiesScreen13OnChildScreenERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEb
// MATCH 0x6ce3f4 _ZN18CSpecialtiesScreen8SetStateEi
// MATCH 0x6ce430 _ZN18CSpecialtiesScreen9OnRefreshEv
// MATCH 0x6cdf54 _ZN18CSpecialtiesScreen5OnTapEP16CDynamicScrolleri
// MATCH 0x6ce300 _ZThn1024_N18CSpecialtiesScreen5OnTapEP16CDynamicScrolleri
// MATCH 0x6cce44 _ZN18CSpecialtiesScreen8ShowHelpEv
// MATCH 0x6cdcfc _ZN18CSpecialtiesScreen11UpdateCardsEv
// MATCH 0x6cd0f8 _ZN18CSpecialtiesScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x6cdcf4 _ZThn392_N18CSpecialtiesScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x6cda18 _ZN18CSpecialtiesScreen16UpdateCardStatesEv
// MATCH 0x6cdabc _ZN18CSpecialtiesScreen11UpdateLocksEv
// MATCH 0x6cdc48 _ZN18CSpecialtiesScreen13ToggleUpgradeEv
// MATCH 0x6cd654 _ZNK14CSpecialtyCard6IsLandEv
// MATCH 0x6cd6b0 _ZN18CSpecialtiesScreen14NotEnoughMoneyEv
// MATCH 0x6cd6c0 _ZN18CSpecialtiesScreen3BuyEv
#include <boost/system/error_code.hpp>
#include <boost/bind.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../constants/sound_names.h"
#include "../coop/popup.h"
#include "../hud/assert_reporter.h"
#include "../hud/card.h"
#include "../hud/currency_button.h"
#include "../hud/dynamic_scroller.h"
#include "../hud/events.h"
#include "../hud/info_box_pop_up.h"
#include "../bloon/json_wrapper.h"
#include "menu_systems.h"

class CMonkeyMoneyUpdated : public IEvent {
public:
  CMonkeyMoneyUpdated(const unsigned long &m) : money(m) {}
  unsigned long money;
};

// What a card says about its building.
struct SSpecialtyInfo {
  char pad0[0x18];
  std::string name;                                // +0x18, number of its text
  std::string picture;                             // +0x30, name is a guess
  char pad48[0x60 - 0x48];
  unsigned long id;                                // +0x60, the tower it unlocks; name is a guess
  char pad68[0x80 - 0x68];
  std::vector<unsigned> prices;                    // +0x80, in Monkey Money, one for each tier
  std::vector<std::string *> tiers;                  // +0x98, names are a guess
};

class SSpecialityBuildingPurchasedEvent : public IEvent {
public:
  SSpecialityBuildingPurchasedEvent(long b, int t) : building(b), tier(t) {}
  long building;                                   // +0x8, names are a guess
  int tier;                                        // +0x10
};
void PlaySound(int id);                            // 0x433794

// The card of one building. It is made in the specialty building items (0x5157bc); names are ours.
class CSpecialtyCard : public CCard, public IButtonDelegate {
public:
  virtual ~CSpecialtyCard();
  void SetTier(std::string building, SSpecialtyInfo *info, int tier);  // 0x519428
  void Built();                                    // 0x516e50, name is a guess
  void Bought();                                   // 0x5191a0, name is a guess
  bool IsLand() const { return building == "SpecialtyLand.json"; }

  CSprite *picture;                                // +0x198, name is a guess
  std::string building;                            // +0x1a0
  SSpecialtyInfo *info;                            // +0x1b8
};

// The specialty buildings' factory (CGameSystemPointers::buildings); the slot's name is ours.
class CSpecialtyInfoFactory {
public:
  virtual ~CSpecialtyInfoFactory();
  virtual void vf2();
  virtual SSpecialtyInfo *GetInfo(std::string name);
};

// The two kinds of card, as far as they are made here.
class CSpecialtyBuildingItem : public CCard, public IButtonDelegate {
public:
  CSpecialtyBuildingItem(CBasePositionableObject *art, void *unused, const std::string &name, SSpecialtyInfo *info,
                         boost::shared_ptr<CFont> font, CBasePositionableObject *background, CGameSystemPointers *systems,
                         IButtonDelegate *delegate);  // 0x5157bc
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);
  char pad[0x288 - sizeof(CCard) - sizeof(IButtonDelegate)];
};
class CSpecialtyBuildingUpgradeItem : public CCard, public IButtonDelegate {
public:
  CSpecialtyBuildingUpgradeItem(CBasePositionableObject *background, CGameSystemPointers *systems,
                                boost::shared_ptr<CFont> titleFont, boost::shared_ptr<CFont> textFont,
                                boost::shared_ptr<CFont> priceFont, IButtonDelegate *delegate);  // 0x5181f4
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);
  char pad[0x218 - sizeof(CCard) - sizeof(IButtonDelegate)];
};

std::string FormatNumber(int number, const std::string &separator);  // 0x83d148

// The main menu, as far as it is used here. Its virtuals follow CBaseScreen's 25; the names are a guess.
class CMainMenuScreen : public CBaseScreen {
public:
  virtual void Refresh();                          // slot 25
  virtual void Pause();
  virtual void Resume();
};

class CSpecialtiesScreen : public CPopupScreenBase,
                           public CDynamicScrollerDelegate,
                           public CObserver<CMonkeyMoneyUpdated> {
public:
  CSpecialtiesScreen(CGameSystemPointers *systems);
  virtual ~CSpecialtiesScreen();                   // 0x6cb0ac
  virtual void LoadAssets();                       // 0x6cb348
  virtual void Init(IScreenData *data);            // 0x6cb51c
  virtual void Uninit();                           // 0x6cd0cc
  virtual void Show();                             // 0x6cd048
  virtual void OnBack();                           // 0x6cb274
  virtual void OnRefresh();                        // 0x6ce430
  virtual void OnChildScreen(const std::string &name, bool opens);  // 0x6ce3cc
  virtual void Update(const float &dt);            // 0x6cccf8
  virtual void UpdateInput(const float &dt);       // 0x6ccc74
  virtual void Draw();                             // 0x6cb2d4
  virtual void SetState(int state);                // 0x6ce3f4
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x6cd0f8
  virtual void OnMiddle(CDynamicScroller *scroller, int item);  // 0x6ce308
  virtual void OnTap(CDynamicScroller *scroller, int item);     // 0x6cdf54
  virtual void OnTouch(CDynamicScroller *scroller, int item);   // 0x6cdf2c
  virtual void On(CMonkeyMoneyUpdated *event, bool *stop);      // 0x6ce3c0

  void CreateItems();
  void AddMoney(bool canBuy, std::string currency);  // inlined, name is ours
  void ShowHelp();                                 // 0x6cce44, name is a guess
  void NotEnoughMoney() { ShowNotEnoughMoney(this, 0, true); }  // 0x6cd6b0
  void Buy();                                      // 0x6cd6c0
  void UpdateCardStates();                         // 0x6cda18, name is a guess
  void UpdateLocks();                              // 0x6cdabc, name is a guess
  void ToggleUpgrade();                            // 0x6cdc48, name is a guess
  void UpdateCards();                              // 0x6cdcfc, name is a guess

  CBasePositionableObject *cards;                  // +0x418
  CDeck *fronts, *backs;                           // +0x420, names are a guess
  CSpriteButton *helpButton;                       // +0x430
  boost::shared_ptr<CFont> priceFont, itemFont, textFont;  // +0x438
  CTextObject *description;                        // +0x468, name is a guess
  CSprite *icon;                                   // +0x470, name is a guess
  CPlayerCurrencyButton *money;                    // +0x478
  bool wantsToClose;                               // +0x480, name is a guess
  bool unknown481;                                 // +0x481, the next tap is left out
};

CSpecialtiesScreen::~CSpecialtiesScreen() {}

void CSpecialtiesScreen::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (fronts) fronts->OnArrow(button, event);
  if (backs) backs->OnArrow(button, event);
  if (button == closeButton) {
    systems->profile->Save(reinterpret_cast<CFileSystem *>(systems->files), true, true);
    reinterpret_cast<char *>(systems->towerFactory)[0x11a] = 1;
    wantsToClose = true;
  } else if (button == helpButton) {
    HideAllButtons(boost::bind(&CSpecialtiesScreen::ShowHelp, this));
  } else if (button->name == "BuyFront" || button->name == "BuyBack") {
    if (fronts->IsBusy() || backs->IsBusy() || closing) return;
    CSpecialtyCard *card = static_cast<CSpecialtyCard *>(fronts->GetItem(fronts->middle));
    unsigned level = systems->profile->GetSpecialtyLevel(card->building);
    if (level >= card->info->prices.size()) return;
    unsigned price = card->info->prices[level];
    int tier = backs->middle;
    if (button->name == "BuyFront" && (level != 0 || !fronts->visible)) return;
    if (button->name == "BuyBack" && (tier < level || !backs->visible)) return;
    if (!card->IsLand() && !systems->profile->HasSpecialty("SpecialtyLand.json")) return;
    unknown481 = true;
    if (systems->profile->money < price) {
      HideAllButtons(boost::bind(&CSpecialtiesScreen::NotEnoughMoney, this));
    } else {
      Buy();
      fronts->UpdateCards();
      backs->UpdateCards();
      UpdateCardStates();
      UpdateLocks();
      if (button->name == "BuyFront")
        card->Built();
      else if (button->name == "BuyBack")
        static_cast<CSpecialtyCard *>(backs->GetItem(backs->middle))->Bought();
    }
    input->TouchCancel(event.touches, 0, 0);
  } else if (button->name == "State" && systems->profile->HasSpecialty("SpecialtyLand.json")) {
    if (closing || !fronts->visible) return;
    unknown481 = true;
    ToggleUpgrade();
    UpdateCardStates();
    input->TouchCancel(event.touches, 0, 0);
  } else if (button->name == "MonkeyMoney") {
    if (reinterpret_cast<const bool *>(systems->store)[0x2c])
      HideAllButtons(boost::bind(&CSpecialtiesScreen::NotEnoughMoney, this));
  }
}

void CSpecialtiesScreen::Buy() {
  CSpecialtyCard *card = static_cast<CSpecialtyCard *>(fronts->GetItem(fronts->middle));
  if (!card) return;
  unsigned level = systems->profile->GetSpecialtyLevel(card->building);
  if (level > 3) return;
  const std::string &name = systems->loc->GetText(card->info->name, loc->GetLanguage("en", true));
  unsigned price = card->info->prices[level];
  std::string item = StringHelper::Format("%s:Tier %d", name.c_str(), level + 1);
  if (!systems->profile->SpendMonkeyMoney(price, item, "in_frontend")) return;
  if (level == 0)
    systems->profile->AddSpecialty(card->building);
  else
    systems->profile->SetSpecialtyLevel(card->building, level + 1);
  if (card->building != "SpecialtyLand.json" && systems->profile->GetSpecialtyList().empty())
    systems->profile->SetSpecialtyUpgrade(card->building, true);
  systems->profile->Save(reinterpret_cast<CFileSystem *>(files), true, true);
  UpdateCards();
  {
    CMainMenuScreen *menu = dynamic_cast<CMainMenuScreen *>(parent);
    menu->Refresh();
  }
  systems->events->Send(new CMonkeyMoneyUpdated(systems->profile->money));
  systems->events->Send(new SSpecialityBuildingPurchasedEvent(card->info->id, level + 1));
  PlaySound(15);
}

void CSpecialtiesScreen::UpdateCardStates() {
  if (!fronts->GetItem(fronts->middle)) return;
  for (int i = 0; i < fronts->GetCount(); i++) {
    static_cast<CCard *>(fronts->GetItem(i))->vf49();
    if (i != fronts->before) static_cast<CCard *>(fronts->GetItem(i))->DisableButtons(true);
  }
}

void CSpecialtiesScreen::UpdateLocks() {
  bool land = systems->profile->HasSpecialty("SpecialtyLand.json");
  for (unsigned i = 0; i < fronts->GetCount(); i++) {
    CSpecialtyCard *card = static_cast<CSpecialtyCard *>(fronts->GetItem(i));
    if (!card) continue;
    if (land)
      card->picture->SetAlpha((unsigned char)0xff, 4);
    else
      card->picture->SetAlpha((unsigned char)(card->IsLand() ? 0xff : 0x80), 4);
  }
}

void CSpecialtiesScreen::ToggleUpgrade() {
  CSpecialtyCard *card = static_cast<CSpecialtyCard *>(fronts->GetItem(fronts->middle));
  if (!card) return;
  if (systems->profile->GetSpecialtyLevel(card->building)) {
    bool on = systems->profile->HasSpecialtyUpgrade(card->building);
    systems->profile->ClearSpecialtyUpgrades();
    systems->profile->SetSpecialtyUpgrade(card->building, !on);
    dynamic_cast<CMainMenuScreen *>(parent)->Refresh();
  }
}

void CSpecialtiesScreen::OnBack() {
  CBaseScreen::OnBack();
  if (popupState == 2 && !wantsToClose && !closing && children.empty()) {
    SButtonEvent event;
    OnButton(closeButton, event);
  }
}

void CSpecialtiesScreen::Draw() {
  isDirty = false;
  CPopupScreenBase::Draw();
  if (money) money->Draw(true);
  popup25();
  if (description) description->Draw(true);
  if (icon) icon->Draw(true);
}

void CSpecialtiesScreen::LoadAssets() {
  StartUsingAsset(CAssetBag::TEXTURE, "speciality_popup");
  StartUsingAsset(CAssetBag::TEXTURE, "speciality_buildings_images");
  StartUsingAsset(CAssetBag::FONT, "oetztype_44");
  StartUsingAsset(CAssetBag::FONT, "oetztype_24_black_stroke");
  StartUsingAsset(CAssetBag::FONT, "oetztype_36");
}

inline void CSpecialtiesScreen::AddMoney(bool canBuy, std::string currency) {
  money = AddMoneyButton(this, canBuy, currency, true);
}

void CSpecialtiesScreen::CreateItems() {
  float height =
      CCompoundSprite(Vec2(0, 0),
                      textures->GetCompoundSprite("Assets/JSON/UILayout/", "wooden_card_w_large_parch.json", true), 0)
          .GetScaledHeight();
  fronts = new CDeck(this, Vec2(0, 0), Vec2(CScreen::Instance()->unknown44[0], (int)height));
  AddOnTop(fronts, 0, true, 1);
  fronts->AddArrows(this);

  unsigned selected = 0;
  try {
    CJSONWrapper json(files);
    json_spirit::mObject all = json.ReadObject("Assets/JSON/ScreenDefinitions/MainMenu/SpecialtyShop.json");
    JSON_PropertyReader reader;
    reader.SetObject(all);
    json_spirit::mArray items;
    reader.Read(items, "SpecialtyItems");

    for (unsigned count = 0, i = 0; i < items.size(); i++) {
      reader.SetArray(items);
      json_spirit::mObject item;
      reader.ReadElement(item, i);
      reader.SetObject(item);
      std::string type;
      reader.Read(type, "Type");
      if (type == "SpecialtyLand.json" && systems->profile->HasSpecialty(type)) continue;
      std::vector<double> offset;
      reader.TryRead(offset, "Offset");
      SSpecialtyInfo *info = reinterpret_cast<CSpecialtyInfoFactory *>(systems->buildings)->GetInfo(type);
      if (info->id) {
        STowerInfo *tower = systems->towerFactory->GetInfoByType(info->id);
        if (tower && tower->needsUnlock && !systems->profile->IsTowerUnlocked(info->id)) continue;
      }
      CCompoundSprite *background = new CCompoundSprite(
          Vec2(0, 0), textures->GetCompoundSprite("Assets/JSON/UILayout/", "wooden_card_w_large_parch.json", true), 0);
      CSprite *art = new CSprite(0, -5, textures->GetSpriteInfoPtr("speciality_buildings_images", info->picture), false);
      art->SetAnchors(0, 4);
      CSpecialtyBuildingItem *building =
          new CSpecialtyBuildingItem(art, 0, type, info, priceFont, background, systems, this);
      fronts->Add(building);
      if (!systems->profile->GetSpecialtyList().empty() && systems->profile->GetSpecialtyList()[0] == type)
        selected = count;
      count++;
    }
  } catch (std::exception &e) {
    NKAssertReporter::Instance().Report("Game/Screens/Generic/Menu/SpecialtiesScreen.cpp", __PRETTY_FUNCTION__, 497,
                                        e.what());
  }

  fronts->AddDelegate(this);
  fronts->ScrollTo(-(float)selected);
  fronts->GoTo(fronts->middle);
  fronts->before = fronts->middle;
  OnMiddle(fronts, fronts->middle);

  backs = new CDeck(this, Vec2(0, 0), Vec2(CScreen::Instance()->unknown44[0], (int)height));
  backs->SetParent(cards);
  backs->AddArrows(this);
  for (int i = 0; i < 4; i++) {
    CCompoundSprite *background = new CCompoundSprite(
        Vec2(0, 0), textures->GetCompoundSprite("Assets/JSON/UILayout/", "wooden_card_w_large_parch.json", true), 0);
    CSpecialtyBuildingUpgradeItem *upgrade =
        new CSpecialtyBuildingUpgradeItem(background, systems, textFont, itemFont, priceFont, this);
    backs->Add(upgrade);
  }
  backs->AddDelegate(this);
  backs->ScrollTo(0);
  backs->GoTo(backs->middle);
  backs->before = backs->middle;
  backs->visible = false;
}

void CSpecialtiesScreen::Init(IScreenData *data) {
  CPopupScreenBase::Init(data);
  itemFont = fonts->GetFont("oetztype_20");
  priceFont = fonts->GetFont("oetztype_24_black_stroke");
  textFont = fonts->GetFont("oetztype_36");
  unknown1fc = true;
  unknown1fd = true;
  CObserver<CMonkeyMoneyUpdated>::Observe(systems->events);
  if (!systems->profile->HasViewedScreenHelp(name)) waitsForHelp = true;
  AddCornerBehind("newshared", "newshared_vines", 0, 1, 1, 0);
  AddCornerBehind("speciality_popup", "corner_dirt", 2, 1, 1, 0);
  AddCornerBehind("speciality_popup", "corner_dirt", 3, 1, 1, 1);
  cards = new CBasePositionableObject;
  cards->MoveTo(Vec2(0, 0));
  AddOnTop(cards, 0, true, 1);
  SetTitle(281);
  AddCloseButton(0, "");
  bool canBuy = reinterpret_cast<const bool *>(systems->store)[0x2c];
  AddMoney(canBuy, "MonkeyMoney");
  CreateItems();
  description = new CTextObject(Vec2(0, fronts->halfSize.y + 20), priceFont, "NegativeText");
  description->SetWrapping(CScreen::Instance()->width / 2.5, true);
  description->SetParent(content);
  description->SetColour(kColourRed, 0);
  description->visible = false;
  icon = new CSprite(Vec2(0, 0), textures->GetSpriteInfoPtr("newshared", "warning_icon"), false);
  icon->MoveTo(Vec2(-(CScreen::Instance()->width / 4), fronts->halfSize.y + 20));
  icon->SetParent(content);
  icon->visible = false;
  helpButton = AddHelpButton(this, "Help");
}

void CSpecialtiesScreen::UpdateInput(const float &dt) {
  if (fronts && fronts->IsBusy()) return;
  if (backs && backs->IsBusy()) return;
  if (popupState == 2 && !wantsToClose && !closing) {
    CPopupScreenBase::UpdateInput(dt);
    if (money) money->UpdateTouches(dt);
  }
}

void CSpecialtiesScreen::Update(const float &dt) {
  CPopupScreenBase::Update(dt);
  if (popupState == 2 && wantsToClose) {
    ClosePopup();
    static_cast<CMainMenuScreen *>(screens->FindFromSelf("MainMenuScreen"))->Resume();
  }
  if (popupState == 6 && !systems->profile->HasSeenHelp(name)) {
    systems->profile->SetSeenHelp(name, true);
    systems->profile->Save(files, true, true);
    ShowHelp();
  }
  if (money) money->Update(dt);
  if (description) description->Update(dt);
  if (backs) backs->Update(dt);
}

void CSpecialtiesScreen::Show() {
  CPopupScreenBase::Show();
  static_cast<CMainMenuScreen *>(screens->FindFromSelf("MainMenuScreen"))->Pause();
}

void CSpecialtiesScreen::ShowHelp() {
  if (money) money->ShowPlus(false);
  CSprite *sprite = new CSprite(0, 0, textures->GetSpriteInfoPtr("speciality_popup", "specialty_pop_up_icon"), false);
  sprite->MoveTo(Vec2(-5, 125));
  sprite->SetAnchors(0, 4);
  SInfoBoxPopUpData data;
  data.title = 0x5a;
  data.text = 0x5b;
  data.icon = sprite;
  Add(CreateScreen("InfoBoxPopUp", CScreen::Instance()->device, systems), &data, -1, SAddFlags(0));
}

void CSpecialtiesScreen::Uninit() {
  if (money) {
    delete money;
    money = 0;
  }
  CPopupScreenBase::Uninit();
}

void CSpecialtiesScreen::OnTouch(CDynamicScroller *scroller, int item) {
  if (scroller->animating) unknown481 = true;
}

void CSpecialtiesScreen::OnMiddle(CDynamicScroller *scroller, int item) {
  if (item >= 0 && fronts) {
    static_cast<CDeck *>(scroller)->DisableButtons(true);
    if (scroller->visible) static_cast<CCard *>(scroller->GetItem(item))->vf49();
  }
}

void CSpecialtiesScreen::OnTap(CDynamicScroller *scroller, int item) {
  if (!scroller->visible) return;
  if (static_cast<CDeck *>(scroller)->before != item) return;
  if (unknown481) {
    unknown481 = false;
    return;
  }
  if (scroller == fronts) {
    scroller->StopAnimation();
    CSpecialtyCard *card = static_cast<CSpecialtyCard *>(fronts->GetItem(item));
    if (card->IsLand() || card->IsBusy()) return;
    fronts->animates = false;
    card->SetParent(cards);
    card->Hide(false, true);
    fronts->RaiseOut();
    backs->Reset();
    backs->ScrollTo(0);
    backs->GoTo(backs->middle);
    backs->before = backs->middle;
    for (int i = 0; i < 4; i++)
      static_cast<CSpecialtyCard *>(backs->GetItem(i))->SetTier(card->building, card->info, i);
    CSpecialtyCard *first = static_cast<CSpecialtyCard *>(backs->GetItem(0));
    first->SetParent(cards);
    first->Show(false, true);
    backs->WaitThenSpread();
    description->SetText(systems->loc->GetText(*card->info->tiers.back(), 0));
    description->visible = true;
    icon->visible = true;
  } else if (scroller == backs) {
    CSpecialtyCard *card = static_cast<CSpecialtyCard *>(backs->GetItem(item));
    if (card->IsBusy()) return;
    card->SetParent(cards);
    card->Hide(true, true);
    backs->DisableButtons(true);
    backs->Gather();
    CSpecialtyCard *front = static_cast<CSpecialtyCard *>(fronts->GetItem(fronts->before));
    front->SetParent(cards);
    front->Show(true, true);
    fronts->WaitThenDrop();
    description->visible = false;
    icon->visible = false;
    fronts->animates = true;
  }
}

void CSpecialtiesScreen::On(CMonkeyMoneyUpdated *event, bool *stop) { UpdateCards(); }

void CSpecialtiesScreen::UpdateCards() {
  if (boost::shared_ptr<CFont>(font) && money)
    money->SetText("$" + FormatNumber(systems->profile->money, loc->GetText(2, 0)));
}

void CSpecialtiesScreen::OnChildScreen(const std::string &name, bool opens) {
  ShowAllButtons();
  if (money) money->ShowPlus(true);
}

void CSpecialtiesScreen::SetState(int state) {
  CPopupScreenBase::SetState(state);
  switch (state) {
  case 3:
  case 4:
  case 5:
    description->visible = false;
    icon->visible = false;
  }
}

void CSpecialtiesScreen::OnRefresh() {
  fronts->Refresh();
  backs->Refresh();
  if (money) money->PlaceInCorner();
  CPopupScreenBase::OnRefresh();
}
