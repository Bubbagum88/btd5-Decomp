// CShopPopUp: the shop that sells Monkey Money and tokens.
// MATCH 0x6b57ac _GLOBAL__sub_I_ShopPopUp.cpp
// MATCH 0x6b6334 _ZN16CShopPopUpButtonC2EP6CInputP15IButtonDelegateRKNSt6__ndk112basic_stringIcNS4_11char_traitsIcEENS4_9allocatorIcEEEEP11SSpriteInfoSE_RKN11CMainButton6SStyleESC_SC_SC_SC_SC_SC_SC_b
// MATCH 0x6b66c8 _ZN10CShopPopUpC2EP19CGameSystemPointers
// MATCH 0x6b6734 _ZN10CShopPopUpD2Ev
// MATCH 0x6b68f0 _ZThn392_N10CShopPopUpD1Ev
// MATCH 0x6b68f8 _ZThn1048_N10CShopPopUpD1Ev
// MATCH 0x6b6900 _ZThn1056_N10CShopPopUpD1Ev
// MATCH 0x6b6908 _ZThn1064_N10CShopPopUpD1Ev
// MATCH 0x6b6910 _ZN10CShopPopUpD0Ev
// MATCH 0x6b6928 _ZThn392_N10CShopPopUpD0Ev
// MATCH 0x6b6944 _ZThn1048_N10CShopPopUpD0Ev
// MATCH 0x6b6960 _ZThn1056_N10CShopPopUpD0Ev
// MATCH 0x6b697c _ZThn1064_N10CShopPopUpD0Ev
// MATCH 0x6b6998 _ZN10CShopPopUp10LoadAssetsEv
// MATCH 0x6b6bbc _ZN10CShopPopUp4InitEP11IScreenData
// MATCH 0x6be21c _ZN10CShopPopUp4DrawEv
// MATCH 0x6be324 _ZN10CShopPopUp11UpdateInputERKf
// MATCH 0x6be328 _ZN10CShopPopUp6UpdateERKf
// MATCH 0x6be3e8 _ZN10CShopPopUp6UninitEv
// MATCH 0x6bf3ac _ZN10CShopPopUp15PurchaseStartedEv
// MATCH 0x6bf47c _ZThn1056_N10CShopPopUp15PurchaseStartedEv
// MATCH 0x6bf484 _ZN10CShopPopUp13PurchaseEndedEv
// MATCH 0x6bf490 _ZThn1056_N10CShopPopUp13PurchaseEndedEv
// MATCH 0x6bf49c _ZN10CShopPopUp14PurchaseFailedERK12SProductInfo
// MATCH 0x6bf4a8 _ZThn1056_N10CShopPopUp14PurchaseFailedERK12SProductInfo
// MATCH 0x6bf4b4 _ZN10CShopPopUp16ProductPurchasedENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x6bf7a8 _ZThn1056_N10CShopPopUp16ProductPurchasedENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x6bf7b0 _ZN10CShopPopUp12RestoreEndedEv
// MATCH 0x6bf7bc _ZThn1056_N10CShopPopUp12RestoreEndedEv
// MATCH 0x6bf7c8 _ZN10CShopPopUp13RestoreFailedEv
// MATCH 0x6bf7d4 _ZThn1056_N10CShopPopUp13RestoreFailedEv
// MATCH 0x6bf7e0 _ZN10CShopPopUp17PurchaseCancelledENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x6bf7ec _ZThn1056_N10CShopPopUp17PurchaseCancelledENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x6bfa28 _ZThn1064_N10CShopPopUp2OnEP19CMonkeyMoneyUpdated
// NEAR  0x6bf7f8 _ZN10CShopPopUp2OnEP19CMonkeyMoneyUpdated
// MATCH 0x6bfa30 _ZN10CShopPopUp7IsReadyEv
// MATCH 0x6bfa38 _ZThn1048_N10CShopPopUp7IsReadyEv
// MATCH 0x6bfa40 _ZN10CShopPopUp3vf6Ev
// MATCH 0x6bfa44 _ZThn1048_N10CShopPopUp3vf6Ev
// MATCH 0x6bfa48 _ZN10CShopPopUp13OnChildScreenERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEb
// MATCH 0x6bfc7c _ZN10CShopPopUp9OnRefreshEv
// MATCH 0x6bfc9c _ZN23CStoreInterfaceDelegate17PurchasesRestoredEv
// MATCH 0x6bfca0 _ZN16CShopPopUpButtonD2Ev
// MATCH 0x6bfd8c _ZN16CShopPopUpButtonD0Ev
// MATCH 0x6bfda4 _ZThn264_N16CShopPopUpButtonD1Ev
// MATCH 0x6bfdac _ZThn264_N16CShopPopUpButtonD0Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../constants/sound_names.h"
#include "../bloon/json_reader.h"
#include "../hud/assert_reporter.h"
#include "../hud/font.h"
#include "../hud/info_box_pop_up.h"
#include "../hud/screen.h"
#include "../hud/systems.h"
#include "shop_pop_up.h"

template <> bool JSON_PropertyReader::TryReadValue(json_spirit::mArray &out, const std::string &name);  // 0x36a1a4

// nk_sku_settings.h has the whole class.
class NKSKUSettings {
public:
  static NKSKUSettings *Get();                     // 0x80b760
  json_spirit::mValue GetValue(const std::string &name, bool useCache);  // 0x80b774
};

extern const CColour kColourPlayer;                // 0xb851f4, the name is a guess
void PlaySound(int id);                            // 0x433794
std::string FormatNumber(int number, const std::string &separator);  // 0x83d148

// Only the flag that pauses the game is used here.
struct SCorner {                                   // what CPopupScreenBase draws in its corners, the class isn't traced
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
  virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
  virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
  virtual void Draw(bool withChildren);            // slot 16
};
struct SPausedScreen {
  char pad0[0x7dc];
  bool isPaused;                                   // +0x7dc
};

CShopPopUpButton::CShopPopUpButton(CInput *input, IButtonDelegate *delegate, const std::string &name, SSpriteInfo *info,
                                   SSpriteInfo *icon_, const CMainButton::SStyle &style, const std::string &currency_,
                                   const std::string &product_, const std::string &text_, const std::string &textKey_,
                                   const std::string &s348, const std::string &item_, const std::string &s378, bool b3b0)
    : CMainButton(input, delegate, name, text_, info, icon_, style), icon(icon_), product(product_), currency(currency_),
      textKey(textKey_), text(text_), unknown348(s348), item(item_), unknown378(s378), unknown3b0(b3b0) {}

CShopPopUp::CShopPopUp(CGameSystemPointers *systems)
    : CInfoBoxPopUp(systems), isPurchaseDone(false), closes(false), selected(0), unknown448(true), unknown449(false),
      unknown450(0), unknown458(0), moneyButton(0) {}

CShopPopUp::~CShopPopUp() { systems->store->RemoveDelegate(this); }

void CShopPopUp::Uninit() {
  CInfoBoxPopUp::Uninit();
  CBaseScreen *game = screens->Find("GameScreen");
  if (game && unknown448) reinterpret_cast<SPausedScreen *>(game)->isPaused = false;
}

void CShopPopUp::OnRefresh() {
  if (moneyButton) moneyButton->PlaceInCorner();
  CInfoBoxPopUp::OnRefresh();
}

void CShopPopUp::Draw() {
  if (screens->Find("AlertScreen")) {
    for (int i = 0; i < 4; i++) static_cast<SCorner *>(unknown230[i])->Draw(true);
  } else {
    if (moneyButton) moneyButton->Draw(true);
    CInfoBoxPopUp::Draw();
  }
}

void CShopPopUp::UpdateInput(const float &dt) { CInfoBoxPopUp::UpdateInput(dt); }

void CShopPopUp::Update(const float &dt) {
  CInfoBoxPopUp::Update(dt);
  if (unknown450 && unknown458) unknown458->visible = unknown450->visible;
  if (closes && !Find("LoadingScreen")) CloseAndReset();
}

void CShopPopUp::PurchaseStarted() {
  isPurchaseDone = false;
  STransitionScreenData data;
  data.unknown2c = true;
  data.loader = this;
  data.unknown30 = 25;
  Add(CreateScreen("TransitionScreen", CScreen::Instance()->device, systems), &data, -2, 0);
}

void CShopPopUp::PurchaseEnded() { isPurchaseDone = true; }

void CShopPopUp::PurchaseFailed(const SProductInfo &product) { isPurchaseDone = true; }

void CShopPopUp::PurchaseCancelled(std::string id) { isPurchaseDone = true; }

void CShopPopUp::RestoreEnded() { isPurchaseDone = true; }

void CShopPopUp::RestoreFailed() { isPurchaseDone = true; }

void CShopPopUp::ProductPurchased(std::string id) {
  if (id == "btd5monkeymoney" || id == "btd5stashomonkeymoney" || id == "btd5bundleomonkeymoney" || id == "btd5pileomonkeymoney" ||
      id == "btd5pileomonkeymoney_sale" || id == "btd5vaultomonkeymoney" || id == "btd5vaultomonkeymoney_sale" ||
      id == "btd5mountainomonkeymoney") {
    systems->events->Send(new CMonkeyMoneyUpdated(systems->profile->money));
    PlaySound(15);
  } else if (id == "btd5handfulotokens" || id == "btd5stashotokens" || id == "btd5bundleotokens" || id == "btd5pileotokens" ||
             id == "btd5vaultotokens") {
    systems->events->Send(new CTokensUpdated(systems->profile->tokens));
    PlaySound(15);
  } else {
    NKAssertReporter::Instance().Report("Game/Screens/Generic/Menu/ShopPopUp.cpp",
                                        "virtual void CShopPopUp::ProductPurchased(std::string)", 1306,
                                        "Product %s purchased without corrosponding ID in app.", id.c_str());
  }
  closes = true;
  isPurchaseDone = true;
}

void CShopPopUp::On(CMonkeyMoneyUpdated *event) {
  if (GetFont() && moneyButton)
    moneyButton->SetText("$" + FormatNumber(systems->profile->money, loc->GetText(2, 0)));
}

bool CShopPopUp::IsReady() { return isPurchaseDone; }

void CShopPopUp::OnChildScreen(const std::string &name, bool opens) {
  if ((name == "InfoBoxPopUp" || name == "ConfirmationScreen") && !opens) {
    CPopupScreenBase *popup = dynamic_cast<CPopupScreenBase *>(Find("BuyPopup"));
    if (popup)
      popup->ClosePopup();
    else
      ShowAllButtons();
  }
  if (name == "BuyPopup" && !opens && popupState == 2 && closing) {
    CPopupScreenBase *popup = dynamic_cast<CPopupScreenBase *>(FindFromSelf("BuyPopup"));
    if (popup) popup->ClosePopup();
    ShowAllButtons();
  }
}

void CShopPopUp::LoadAssets() {
  CInfoBoxPopUp::LoadAssets();
  StartUsingAsset(CAssetBag::FONT, "oetztype_30");
  StartUsingAsset(CAssetBag::FONT, "oetztype_30_black_stroke");
  StartUsingAsset(CAssetBag::FONT, "oetztype_36");
  StartUsingAsset(CAssetBag::TEXTURE, "pile_of_cash");
  StartUsingAsset(CAssetBag::TEXTURE, "pile_of_tokens");
  StartUsingAsset(CAssetBag::TEXTURE, "premium_store_building");
}

void CShopPopUp::Init(IScreenData *d) {
  unknown468 = fonts->GetFont("oetztype_30");
  unknown478 = fonts->GetFont("oetztype_30_black_stroke");
  SShopPopUpData *data = static_cast<SShopPopUpData *>(d);
  unknown448 = data->unknown114;
  data->closeButton = "ShopPopupClose";
  switch (data->kind) {
  case 0:
    data->title = 197;
    store->AddDelegate(this);
    break;
  case 1:
    data->title = 199;
    store->AddDelegate(this);
    break;
  case 2:
    data->title = 201;
    data->colour = kColourPlayer;
    break;
  }
  CInfoBoxPopUp::Init(data);
  unknown488.clear();
  unknown449 = false;
  json_spirit::mArray disabled;
  try {
    json_spirit::mValue settings = NKSKUSettings::Get()->GetValue("settings", true);
    if (settings.type() == json_spirit::obj_type) {
      JSON_PropertyReader reader;
      reader.SetObject(settings.get_obj());
      if (reader.TryRead(disabled, "disabledStoreProducts")) {
        unknown449 = true;
        reader.SetArray(disabled);
        for (unsigned i = 0; i < disabled.size(); ++i) {
          std::string product;
          reader.ReadElement(product, i);
          unknown488.push_back(product.c_str());
        }
      }
    }
  } catch (std::exception &e) {
    NKAssertReporter::Instance().Report("Game/Screens/Generic/Menu/ShopPopUp.cpp", "virtual void CShopPopUp::Init(IScreenData *)",
                                        174, "%s", e.what());
  }
  CBaseScreen *game = screens->Find("GameScreen");
  if (game) reinterpret_cast<SPausedScreen *>(game)->isPaused = true;
  switch (data->kind) {
  case 2:
    CreateCashDisplay();
    break;
  case 1:
    CreateTokenDisplay();
    break;
  case 0:
    CreateMonkeyMoneyDisplay();
    break;
  }
  Layout();
}
